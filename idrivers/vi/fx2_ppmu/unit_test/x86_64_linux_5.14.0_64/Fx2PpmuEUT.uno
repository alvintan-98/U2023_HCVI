Unison:U1.0:S4.3;

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
__Type = DigitalPin;
    __Mux = __False;
}
__AdapterBoard my_simple_lb {
	__Pin { __Name = Pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_0; }
	}
	__Pin { __Name = Pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_1; }
	}
	__Pin { __Name = Pin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_2; }
	}
	__Pin { __Name = Pin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_3; }
	}
	__Pin { __Name = Pin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_4; }
	}
	__Pin { __Name = Pin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_5; }
	}
	__Pin { __Name = Pin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_6; }
	}
	__Pin { __Name = Pin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_7; }
	}
	__Pin { __Name = RefPin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_8; }
	}
	__Pin { __Name = RefPin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_9; }
	}
	__Pin { __Name = RefPin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_10; }
	}
	__Pin { __Name = RefPin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_11; }
	}
	__Pin { __Name = RefPin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_12; }
	}
	__Pin { __Name = RefPin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_13; }
	}
	__Pin { __Name = RefPin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_14; }
	}
	__Pin { __Name = RefPin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_15; }
	}
	__MaxSite = 1;
	__SyncToConfig = __True;
}
__AdapterBoard my_lb {
	__Pin { __Name = Pin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_10; __SlotChannel[2] = @Slot2.DP_4; __SlotChannel[3] = @Slot1.DP_26; __SlotChannel[4] = @Slot0.DP_16; }
	}
	__Pin { __Name = Pin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_11; __SlotChannel[2] = @Slot2.DP_5; __SlotChannel[3] = @Slot1.DP_27; __SlotChannel[4] = @Slot1.DP_22; }
	}
	__Pin { __Name = Pin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_12; __SlotChannel[2] = @Slot2.DP_6; __SlotChannel[3] = @Slot0.DP_0; __SlotChannel[4] = @Slot1.DP_23; }
	}
	__Pin { __Name = Pin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_13; __SlotChannel[2] = @Slot2.DP_7; __SlotChannel[3] = @Slot0.DP_1; __SlotChannel[4] = @Slot1.DP_20; }
	}
	__Pin { __Name = Pin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_14; __SlotChannel[2] = @Slot2.DP_8; __SlotChannel[3] = @Slot0.DP_2; __SlotChannel[4] = @Slot0.DP_19; }
	}
	__Pin { __Name = Pin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_15; __SlotChannel[2] = @Slot2.DP_9; __SlotChannel[3] = @Slot0.DP_4; __SlotChannel[4] = @Slot0.DP_22; }
	}
	__Pin { __Name = Pin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_16; __SlotChannel[2] = @Slot2.DP_10; __SlotChannel[3] = @Slot0.DP_5; __SlotChannel[4] = @Slot0.DP_23; }
	}
	__Pin { __Name = Pin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_17; __SlotChannel[2] = @Slot2.DP_11; __SlotChannel[3] = @Slot0.DP_7; __SlotChannel[4] = @Slot1.DP_21; }
	}
	__Pin { __Name = RefPin1; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_2; __SlotChannel[2] = @Slot2.DP_12; __SlotChannel[3] = @Slot1.DP_18; __SlotChannel[4] = @Slot0.DP_24; }
	}
	__Pin { __Name = RefPin2; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_3; __SlotChannel[2] = @Slot2.DP_13; __SlotChannel[3] = @Slot1.DP_19; __SlotChannel[4] = @Slot1.DP_30; }
	}
	__Pin { __Name = RefPin3; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_4; __SlotChannel[2] = @Slot2.DP_14; __SlotChannel[3] = @Slot0.DP_8; __SlotChannel[4] = @Slot1.DP_31; }
	}
	__Pin { __Name = RefPin4; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_5; __SlotChannel[2] = @Slot2.DP_15; __SlotChannel[3] = @Slot0.DP_9; __SlotChannel[4] = @Slot1.DP_28; }
	}
	__Pin { __Name = RefPin5; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_6; __SlotChannel[2] = @Slot2.DP_0; __SlotChannel[3] = @Slot0.DP_10; __SlotChannel[4] = @Slot0.DP_27; }
	}
	__Pin { __Name = RefPin6; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_7; __SlotChannel[2] = @Slot2.DP_1; __SlotChannel[3] = @Slot0.DP_12; __SlotChannel[4] = @Slot0.DP_30; }
	}
	__Pin { __Name = RefPin7; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_24; __SlotChannel[2] = @Slot2.DP_2; __SlotChannel[3] = @Slot0.DP_13; __SlotChannel[4] = @Slot0.DP_31; }
	}
	__Pin { __Name = RefPin8; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; 
		__Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_25; __SlotChannel[2] = @Slot2.DP_3; __SlotChannel[3] = @Slot0.DP_15; __SlotChannel[4] = @Slot1.DP_29; }
	}
	__MaxSite = 4;
	__SyncToConfig = __True;
}
__AdapterBoard max_fx2_one_site_lb {
	__Pin { __Name = Src1   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_0; }}
	__Pin { __Name = Snk1   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_8; }}
	__Pin { __Name = Src2   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_1; }}
	__Pin { __Name = Snk2   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_9; }}
	__Pin { __Name = Src3   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_2; }}
	__Pin { __Name = Snk3   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_10; }}
	__Pin { __Name = Src4   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_3; }}
	__Pin { __Name = Snk4   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_11; }}
	__Pin { __Name = Src5   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_4; }}
	__Pin { __Name = Snk5   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_12; }}
	__Pin { __Name = Src6   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_5; }}
	__Pin { __Name = Snk6   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_13; }}
	__Pin { __Name = Src7   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_6; }}
	__Pin { __Name = Snk7   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_14; }}
	__Pin { __Name = Src8   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_7; }}
	__Pin { __Name = Snk8   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_15; }}
	__Pin { __Name = Src9   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_16; }}
	__Pin { __Name = Snk9   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_24; }}
	__Pin { __Name = Src10  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_17; }}
	__Pin { __Name = Snk10  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_25; }}
	__Pin { __Name = Src11  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_18; }}
	__Pin { __Name = Snk11  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_26; }}
	__Pin { __Name = Src12  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_19; }}
	__Pin { __Name = Snk12  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_27; }}
	__Pin { __Name = Src13  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_20; }}
	__Pin { __Name = Snk13  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_28; }}
	__Pin { __Name = Src14  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_21; }}
	__Pin { __Name = Snk14  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_29; }}
	__Pin { __Name = Src15  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_22; }}
	__Pin { __Name = Snk15  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_30; }}
	__Pin { __Name = Src16  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_23; }}
	__Pin { __Name = Snk16  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_31; }}
	__Pin { __Name = Src17  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_0; }}
	__Pin { __Name = Snk17  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_8; }}
	__Pin { __Name = Src18  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_1; }}
	__Pin { __Name = Snk18  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_9; }}
	__Pin { __Name = Src19  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_2; }}
	__Pin { __Name = Snk19  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_10; }}
	__Pin { __Name = Src20  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_3; }}
	__Pin { __Name = Snk20  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_11; }}
	__Pin { __Name = Src21  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_4; }}
	__Pin { __Name = Snk21  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_12; }}
	__Pin { __Name = Src22  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_5; }}
	__Pin { __Name = Snk22  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_13; }}
	__Pin { __Name = Src23  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_6; }}
	__Pin { __Name = Snk23  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_14; }}
	__Pin { __Name = Src24  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_7; }}
	__Pin { __Name = Snk24  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_15; }}
	__Pin { __Name = Src25  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_16; }}
	__Pin { __Name = Snk25  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_24; }}
	__Pin { __Name = Src26  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_17; }}
	__Pin { __Name = Snk26  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_25; }}
	__Pin { __Name = Src27  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_18; }}
	__Pin { __Name = Snk27  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_26; }}
	__Pin { __Name = Src28  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_19; }}
	__Pin { __Name = Snk28  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_27; }}
	__Pin { __Name = Src29  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_20; }}
	__Pin { __Name = Snk29  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_28; }}
	__Pin { __Name = Src30  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_21; }}
	__Pin { __Name = Snk30  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_29; }}
	__Pin { __Name = Src31  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_22; }}
	__Pin { __Name = Snk31  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_30; }}
	__Pin { __Name = Src32  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_23; }}
	__Pin { __Name = Snk32  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot4.DP_31; }}
	__Pin { __Name = Src33  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_0; }}
	__Pin { __Name = Snk33  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_8; }}
	__Pin { __Name = Src34  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_1; }}
	__Pin { __Name = Snk34  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_9; }}
	__Pin { __Name = Src35  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_2; }}
	__Pin { __Name = Snk35  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_10; }}
	__Pin { __Name = Src36  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_3; }}
	__Pin { __Name = Snk36  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_11; }}
	__Pin { __Name = Src37  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_4; }}
	__Pin { __Name = Snk37  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_12; }}
	__Pin { __Name = Src38  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_5; }}
	__Pin { __Name = Snk38  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_13; }}
	__Pin { __Name = Src39  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_6; }}
	__Pin { __Name = Snk39  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_14; }}
	__Pin { __Name = Src40  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_7; }}
	__Pin { __Name = Snk40  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_15; }}
	__Pin { __Name = Src41  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_16; }}
	__Pin { __Name = Snk41  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_24; }}
	__Pin { __Name = Src42  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_17; }}
	__Pin { __Name = Snk42  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_25; }}
	__Pin { __Name = Src43  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_18; }}
	__Pin { __Name = Snk43  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_26; }}
	__Pin { __Name = Src44  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_19; }}
	__Pin { __Name = Snk44  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_27; }}
	__Pin { __Name = Src45  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_20; }}
	__Pin { __Name = Snk45  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_28; }}
	__Pin { __Name = Src46  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_21; }}
	__Pin { __Name = Snk46  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_29; }}
	__Pin { __Name = Src47  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_22; }}
	__Pin { __Name = Snk47  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_30; }}
	__Pin { __Name = Src48  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_23; }}
	__Pin { __Name = Snk48  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot2.DP_31; }}
	__Pin { __Name = Src49  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_0; }}
	__Pin { __Name = Snk49  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_8; }}
	__Pin { __Name = Src50  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_1; }}
	__Pin { __Name = Snk50  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_9; }}
	__Pin { __Name = Src51  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_2; }}
	__Pin { __Name = Snk51  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_10; }}
	__Pin { __Name = Src52  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_3; }}
	__Pin { __Name = Snk52  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_11; }}
	__Pin { __Name = Src53  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_4; }}
	__Pin { __Name = Snk53  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_12; }}
	__Pin { __Name = Src54  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_5; }}
	__Pin { __Name = Snk54  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_13; }}
	__Pin { __Name = Src55  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_6; }}
	__Pin { __Name = Snk55  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_14; }}
	__Pin { __Name = Src56  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_7; }}
	__Pin { __Name = Snk56  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_15; }}
	__Pin { __Name = Src57  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_16; }}
	__Pin { __Name = Snk57  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_24; }}
	__Pin { __Name = Src58  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_17; }}
	__Pin { __Name = Snk58  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_25; }}
	__Pin { __Name = Src59  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_18; }}
	__Pin { __Name = Snk59  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_26; }}
	__Pin { __Name = Src60  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_19; }}
	__Pin { __Name = Snk60  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_27; }}
	__Pin { __Name = Src61  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_20; }}
	__Pin { __Name = Snk61  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_28; }}
	__Pin { __Name = Src62  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_21; }}
	__Pin { __Name = Snk62  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_29; }}
	__Pin { __Name = Src63  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_22; }}
	__Pin { __Name = Snk63  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_30; }}
	__Pin { __Name = Src64  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_23; }}
	__Pin { __Name = Snk64  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot5.DP_31; }}
	__Pin { __Name = Src65  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_0; }}
	__Pin { __Name = Snk65  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_8; }}
	__Pin { __Name = Src66  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_1; }}
	__Pin { __Name = Snk66  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_9; }}
	__Pin { __Name = Src67  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_2; }}
	__Pin { __Name = Snk67  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_10; }}
	__Pin { __Name = Src68  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_3; }}
	__Pin { __Name = Snk68  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_11; }}
	__Pin { __Name = Src69  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_4; }}
	__Pin { __Name = Snk69  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_12; }}
	__Pin { __Name = Src70  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_5; }}
	__Pin { __Name = Snk70  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_13; }}
	__Pin { __Name = Src71  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_6; }}
	__Pin { __Name = Snk71  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_14; }}
	__Pin { __Name = Src72  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_7; }}
	__Pin { __Name = Snk72  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_15; }}
	__Pin { __Name = Src73  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_16; }}
	__Pin { __Name = Snk73  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_24; }}
	__Pin { __Name = Src74  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_17; }}
	__Pin { __Name = Snk74  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_25; }}
	__Pin { __Name = Src75  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_18; }}
	__Pin { __Name = Snk75  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_26; }}
	__Pin { __Name = Src76  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_19; }}
	__Pin { __Name = Snk76  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_27; }}
	__Pin { __Name = Src77  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_20; }}
	__Pin { __Name = Snk77  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_28; }}
	__Pin { __Name = Src78  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_21; }}
	__Pin { __Name = Snk78  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_29; }}
	__Pin { __Name = Src79  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_22; }}
	__Pin { __Name = Snk79  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_30; }}
	__Pin { __Name = Src80  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_23; }}
	__Pin { __Name = Snk80  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot1.DP_31; }}
	__Pin { __Name = Src81  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_0; }}
	__Pin { __Name = Snk81  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_8; }}
	__Pin { __Name = Src82  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_1; }}
	__Pin { __Name = Snk82  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_9; }}
	__Pin { __Name = Src83  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_2; }}
	__Pin { __Name = Snk83  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_10; }}
	__Pin { __Name = Src84  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_3; }}
	__Pin { __Name = Snk84  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_11; }}
	__Pin { __Name = Src85  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_4; }}
	__Pin { __Name = Snk85  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_12; }}
	__Pin { __Name = Src86  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_5; }}
	__Pin { __Name = Snk86  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_13; }}
	__Pin { __Name = Src87  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_6; }}
	__Pin { __Name = Snk87  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_14; }}
	__Pin { __Name = Src88  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_7; }}
	__Pin { __Name = Snk88  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_15; }}
	__Pin { __Name = Src89  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_16; }}
	__Pin { __Name = Snk89  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_24; }}
	__Pin { __Name = Src90  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_17; }}
	__Pin { __Name = Snk90  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_25; }}
	__Pin { __Name = Src91  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_18; }}
	__Pin { __Name = Snk91  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_26; }}
	__Pin { __Name = Src92  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_19; }}
	__Pin { __Name = Snk92  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_27; }}
	__Pin { __Name = Src93  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_20; }}
	__Pin { __Name = Snk93  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_28; }}
	__Pin { __Name = Src94  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_21; }}
	__Pin { __Name = Snk94  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_29; }}
	__Pin { __Name = Src95  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_22; }}
	__Pin { __Name = Snk95  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_30; }}
	__Pin { __Name = Src96  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_23; }}
	__Pin { __Name = Snk96  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot6.DP_31; }}
	__Pin { __Name = Src97  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_0; }}
	__Pin { __Name = Snk97  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_8; }}
	__Pin { __Name = Src98  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_1; }}
	__Pin { __Name = Snk98  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_9; }}
	__Pin { __Name = Src99  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_2; }}
	__Pin { __Name = Snk99  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_10; }}
	__Pin { __Name = Src100 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_3; }}
	__Pin { __Name = Snk100 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_11; }}
	__Pin { __Name = Src101 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_4; }}
	__Pin { __Name = Snk101 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_12; }}
	__Pin { __Name = Src102 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_5; }}
	__Pin { __Name = Snk102 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_13; }}
	__Pin { __Name = Src103 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_6; }}
	__Pin { __Name = Snk103 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_14; }}
	__Pin { __Name = Src104 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_7; }}
	__Pin { __Name = Snk104 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_15; }}
	__Pin { __Name = Src105 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_16; }}
	__Pin { __Name = Snk105 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_24; }}
	__Pin { __Name = Src106 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_17; }}
	__Pin { __Name = Snk106 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_25; }}
	__Pin { __Name = Src107 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_18; }}
	__Pin { __Name = Snk107 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_26; }}
	__Pin { __Name = Src108 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_19; }}
	__Pin { __Name = Snk108 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_27; }}
	__Pin { __Name = Src109 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_20; }}
	__Pin { __Name = Snk109 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_28; }}
	__Pin { __Name = Src110 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_21; }}
	__Pin { __Name = Snk110 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_29; }}
	__Pin { __Name = Src111 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_22; }}
	__Pin { __Name = Snk111 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_30; }}
	__Pin { __Name = Src112 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_23; }}
	__Pin { __Name = Snk112 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot0.DP_31; }}
	__Pin { __Name = Src113 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_0; }}
	__Pin { __Name = Snk113 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_8; }}
	__Pin { __Name = Src114 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_1; }}
	__Pin { __Name = Snk114 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_9; }}
	__Pin { __Name = Src115 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_2; }}
	__Pin { __Name = Snk115 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_10; }}
	__Pin { __Name = Src116 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_3; }}
	__Pin { __Name = Snk116 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_11; }}
	__Pin { __Name = Src117 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_4; }}
	__Pin { __Name = Snk117 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_12; }}
	__Pin { __Name = Src118 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_5; }}
	__Pin { __Name = Snk118 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_13; }}
	__Pin { __Name = Src119 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_6; }}
	__Pin { __Name = Snk119 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_14; }}
	__Pin { __Name = Src120 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_7; }}
	__Pin { __Name = Snk120 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_15; }}
	__Pin { __Name = Src121 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_16; }}
	__Pin { __Name = Snk121 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_24; }}
	__Pin { __Name = Src122 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_17; }}
	__Pin { __Name = Snk122 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_25; }}
	__Pin { __Name = Src123 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_18; }}
	__Pin { __Name = Snk123 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_26; }}
	__Pin { __Name = Src124 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_19; }}
	__Pin { __Name = Snk124 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_27; }}
	__Pin { __Name = Src125 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_20; }}
	__Pin { __Name = Snk125 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_28; }}
	__Pin { __Name = Src126 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_21; }}
	__Pin { __Name = Snk126 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_29; }}
	__Pin { __Name = Src127 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_22; }}
	__Pin { __Name = Snk127 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_30; }}
	__Pin { __Name = Src128 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_23; }}
	__Pin { __Name = Snk128 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot7.DP_31; }}
	__Pin { __Name = Src129 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_0; }}
	__Pin { __Name = Snk129 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_8; }}
	__Pin { __Name = Src130 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_1; }}
	__Pin { __Name = Snk130 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_9; }}
	__Pin { __Name = Src131 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_2; }}
	__Pin { __Name = Snk131 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_10; }}
	__Pin { __Name = Src132 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_3; }}
	__Pin { __Name = Snk132 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_11; }}
	__Pin { __Name = Src133 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_4; }}
	__Pin { __Name = Snk133 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_12; }}
	__Pin { __Name = Src134 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_5; }}
	__Pin { __Name = Snk134 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_13; }}
	__Pin { __Name = Src135 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_6; }}
	__Pin { __Name = Snk135 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_14; }}
	__Pin { __Name = Src136 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_7; }}
	__Pin { __Name = Snk136 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_15; }}
	__Pin { __Name = Src137 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_16; }}
	__Pin { __Name = Snk137 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_24; }}
	__Pin { __Name = Src138 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_17; }}
	__Pin { __Name = Snk138 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_25; }}
	__Pin { __Name = Src139 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_18; }}
	__Pin { __Name = Snk139 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_26; }}
	__Pin { __Name = Src140 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_19; }}
	__Pin { __Name = Snk140 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_27; }}
	__Pin { __Name = Src141 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_20; }}
	__Pin { __Name = Snk141 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_28; }}
	__Pin { __Name = Src142 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_21; }}
	__Pin { __Name = Snk142 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_29; }}
	__Pin { __Name = Src143 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_22; }}
	__Pin { __Name = Snk143 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_30; }}
	__Pin { __Name = Src144 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_23; }}
	__Pin { __Name = Snk144 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot11.DP_31; }}
	__Pin { __Name = Src145 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_0; }}
	__Pin { __Name = Snk145 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_8; }}
	__Pin { __Name = Src146 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_1; }}
	__Pin { __Name = Snk146 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_9; }}
	__Pin { __Name = Src147 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_2; }}
	__Pin { __Name = Snk147 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_10; }}
	__Pin { __Name = Src148 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_3; }}
	__Pin { __Name = Snk148 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_11; }}
	__Pin { __Name = Src149 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_4; }}
	__Pin { __Name = Snk149 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_12; }}
	__Pin { __Name = Src150 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_5; }}
	__Pin { __Name = Snk150 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_13; }}
	__Pin { __Name = Src151 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_6; }}
	__Pin { __Name = Snk151 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_14; }}
	__Pin { __Name = Src152 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_7; }}
	__Pin { __Name = Snk152 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_15; }}
	__Pin { __Name = Src153 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_16; }}
	__Pin { __Name = Snk153 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_24; }}
	__Pin { __Name = Src154 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_17; }}
	__Pin { __Name = Snk154 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_25; }}
	__Pin { __Name = Src155 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_18; }}
	__Pin { __Name = Snk155 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_26; }}
	__Pin { __Name = Src156 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_19; }}
	__Pin { __Name = Snk156 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_27; }}
	__Pin { __Name = Src157 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_20; }}
	__Pin { __Name = Snk157 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_28; }}
	__Pin { __Name = Src158 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_21; }}
	__Pin { __Name = Snk158 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_29; }}
	__Pin { __Name = Src159 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_22; }}
	__Pin { __Name = Snk159 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_30; }}
	__Pin { __Name = Src160 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_23; }}
	__Pin { __Name = Snk160 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot12.DP_31; }}
	__Pin { __Name = Src161 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_0; }}
	__Pin { __Name = Snk161 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_8; }}
	__Pin { __Name = Src162 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_1; }}
	__Pin { __Name = Snk162 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_9; }}
	__Pin { __Name = Src163 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_2; }}
	__Pin { __Name = Snk163 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_10; }}
	__Pin { __Name = Src164 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_3; }}
	__Pin { __Name = Snk164 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_11; }}
	__Pin { __Name = Src165 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_4; }}
	__Pin { __Name = Snk165 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_12; }}
	__Pin { __Name = Src166 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_5; }}
	__Pin { __Name = Snk166 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_13; }}
	__Pin { __Name = Src167 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_6; }}
	__Pin { __Name = Snk167 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_14; }}
	__Pin { __Name = Src168 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_7; }}
	__Pin { __Name = Snk168 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_15; }}
	__Pin { __Name = Src169 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_16; }}
	__Pin { __Name = Snk169 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_24; }}
	__Pin { __Name = Src170 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_17; }}
	__Pin { __Name = Snk170 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_25; }}
	__Pin { __Name = Src171 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_18; }}
	__Pin { __Name = Snk171 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_26; }}
	__Pin { __Name = Src172 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_19; }}
	__Pin { __Name = Snk172 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_27; }}
	__Pin { __Name = Src173 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_20; }}
	__Pin { __Name = Snk173 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_28; }}
	__Pin { __Name = Src174 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_21; }}
	__Pin { __Name = Snk174 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_29; }}
	__Pin { __Name = Src175 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_22; }}
	__Pin { __Name = Snk175 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_30; }}
	__Pin { __Name = Src176 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_23; }}
	__Pin { __Name = Snk176 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot10.DP_31; }}
	__Pin { __Name = Src177 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_0; }}
	__Pin { __Name = Snk177 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_8; }}
	__Pin { __Name = Src178 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_1; }}
	__Pin { __Name = Snk178 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_9; }}
	__Pin { __Name = Src179 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_2; }}
	__Pin { __Name = Snk179 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_10; }}
	__Pin { __Name = Src180 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_3; }}
	__Pin { __Name = Snk180 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_11; }}
	__Pin { __Name = Src181 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_4; }}
	__Pin { __Name = Snk181 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_12; }}
	__Pin { __Name = Src182 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_5; }}
	__Pin { __Name = Snk182 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_13; }}
	__Pin { __Name = Src183 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_6; }}
	__Pin { __Name = Snk183 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_14; }}
	__Pin { __Name = Src184 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_7; }}
	__Pin { __Name = Snk184 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_15; }}
	__Pin { __Name = Src185 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_16; }}
	__Pin { __Name = Snk185 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_24; }}
	__Pin { __Name = Src186 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_17; }}
	__Pin { __Name = Snk186 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_25; }}
	__Pin { __Name = Src187 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_18; }}
	__Pin { __Name = Snk187 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_26; }}
	__Pin { __Name = Src188 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_19; }}
	__Pin { __Name = Snk188 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_27; }}
	__Pin { __Name = Src189 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_20; }}
	__Pin { __Name = Snk189 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_28; }}
	__Pin { __Name = Src190 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_21; }}
	__Pin { __Name = Snk190 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_29; }}
	__Pin { __Name = Src191 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_22; }}
	__Pin { __Name = Snk191 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_30; }}
	__Pin { __Name = Src192 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_23; }}
	__Pin { __Name = Snk192 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot13.DP_31; }}
	__Pin { __Name = Src193 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_0; }}
	__Pin { __Name = Snk193 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_8; }}
	__Pin { __Name = Src194 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_1; }}
	__Pin { __Name = Snk194 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_9; }}
	__Pin { __Name = Src195 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_2; }}
	__Pin { __Name = Snk195 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_10; }}
	__Pin { __Name = Src196 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_3; }}
	__Pin { __Name = Snk196 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_11; }}
	__Pin { __Name = Src197 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_4; }}
	__Pin { __Name = Snk197 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_12; }}
	__Pin { __Name = Src198 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_5; }}
	__Pin { __Name = Snk198 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_13; }}
	__Pin { __Name = Src199 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_6; }}
	__Pin { __Name = Snk199 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_14; }}
	__Pin { __Name = Src200 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_7; }}
	__Pin { __Name = Snk200 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_15; }}
	__Pin { __Name = Src201 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_16; }}
	__Pin { __Name = Snk201 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_24; }}
	__Pin { __Name = Src202 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_17; }}
	__Pin { __Name = Snk202 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_25; }}
	__Pin { __Name = Src203 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_18; }}
	__Pin { __Name = Snk203 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_26; }}
	__Pin { __Name = Src204 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_19; }}
	__Pin { __Name = Snk204 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_27; }}
	__Pin { __Name = Src205 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_20; }}
	__Pin { __Name = Snk205 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_28; }}
	__Pin { __Name = Src206 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_21; }}
	__Pin { __Name = Snk206 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_29; }}
	__Pin { __Name = Src207 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_22; }}
	__Pin { __Name = Snk207 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_30; }}
	__Pin { __Name = Src208 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_23; }}
	__Pin { __Name = Snk208 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot9.DP_31; }}
	__Pin { __Name = Src209 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_0; }}
	__Pin { __Name = Snk209 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_8; }}
	__Pin { __Name = Src210 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_1; }}
	__Pin { __Name = Snk210 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_9; }}
	__Pin { __Name = Src211 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_2; }}
	__Pin { __Name = Snk211 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_10; }}
	__Pin { __Name = Src212 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_3; }}
	__Pin { __Name = Snk212 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_11; }}
	__Pin { __Name = Src213 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_4; }}
	__Pin { __Name = Snk213 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_12; }}
	__Pin { __Name = Src214 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_5; }}
	__Pin { __Name = Snk214 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_13; }}
	__Pin { __Name = Src215 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_6; }}
	__Pin { __Name = Snk215 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_14; }}
	__Pin { __Name = Src216 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_7; }}
	__Pin { __Name = Snk216 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_15; }}
	__Pin { __Name = Src217 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_16; }}
	__Pin { __Name = Snk217 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_24; }}
	__Pin { __Name = Src218 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_17; }}
	__Pin { __Name = Snk218 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_25; }}
	__Pin { __Name = Src219 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_18; }}
	__Pin { __Name = Snk219 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_26; }}
	__Pin { __Name = Src220 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_19; }}
	__Pin { __Name = Snk220 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_27; }}
	__Pin { __Name = Src221 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_20; }}
	__Pin { __Name = Snk221 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_28; }}
	__Pin { __Name = Src222 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_21; }}
	__Pin { __Name = Snk222 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_29; }}
	__Pin { __Name = Src223 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_22; }}
	__Pin { __Name = Snk223 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_30; }}
	__Pin { __Name = Src224 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_23; }}
	__Pin { __Name = Snk224 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot14.DP_31; }}
	__Pin { __Name = Src225 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_0; }}
	__Pin { __Name = Snk225 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_8; }}
	__Pin { __Name = Src226 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_1; }}
	__Pin { __Name = Snk226 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_9; }}
	__Pin { __Name = Src227 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_2; }}
	__Pin { __Name = Snk227 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_10; }}
	__Pin { __Name = Src228 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_3; }}
	__Pin { __Name = Snk228 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_11; }}
	__Pin { __Name = Src229 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_4; }}
	__Pin { __Name = Snk229 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_12; }}
	__Pin { __Name = Src230 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_5; }}
	__Pin { __Name = Snk230 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_13; }}
	__Pin { __Name = Src231 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_6; }}
	__Pin { __Name = Snk231 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_14; }}
	__Pin { __Name = Src232 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_7; }}
	__Pin { __Name = Snk232 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_15; }}
	__Pin { __Name = Src233 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_16; }}
	__Pin { __Name = Snk233 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_24; }}
	__Pin { __Name = Src234 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_17; }}
	__Pin { __Name = Snk234 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_25; }}
	__Pin { __Name = Src235 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_18; }}
	__Pin { __Name = Snk235 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_26; }}
	__Pin { __Name = Src236 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_19; }}
	__Pin { __Name = Snk236 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_27; }}
	__Pin { __Name = Src237 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_20; }}
	__Pin { __Name = Snk237 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_28; }}
	__Pin { __Name = Src238 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_21; }}
	__Pin { __Name = Snk238 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_29; }}
	__Pin { __Name = Src239 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_22; }}
	__Pin { __Name = Snk239 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_30; }}
	__Pin { __Name = Src240 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_23; }}
	__Pin { __Name = Snk240 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot8.DP_31; }}
	__Pin { __Name = Src241 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_0; }}
	__Pin { __Name = Snk241 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_8; }}
	__Pin { __Name = Src242 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_1; }}
	__Pin { __Name = Snk242 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_9; }}
	__Pin { __Name = Src243 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_2; }}
	__Pin { __Name = Snk243 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_10; }}
	__Pin { __Name = Src244 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_3; }}
	__Pin { __Name = Snk244 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_11; }}
	__Pin { __Name = Src245 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_4; }}
	__Pin { __Name = Snk245 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_12; }}
	__Pin { __Name = Src246 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_5; }}
	__Pin { __Name = Snk246 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_13; }}
	__Pin { __Name = Src247 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_6; }}
	__Pin { __Name = Snk247 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_14; }}
	__Pin { __Name = Src248 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_7; }}
	__Pin { __Name = Snk248 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_15; }}
	__Pin { __Name = Src249 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_16; }}
	__Pin { __Name = Snk249 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_24; }}
	__Pin { __Name = Src250 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_17; }}
	__Pin { __Name = Snk250 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_25; }}
	__Pin { __Name = Src251 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_18; }}
	__Pin { __Name = Snk251 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_26; }}
	__Pin { __Name = Src252 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_19; }}
	__Pin { __Name = Snk252 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_27; }}
	__Pin { __Name = Src253 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_20; }}
	__Pin { __Name = Snk253 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_28; }}
	__Pin { __Name = Src254 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_21; }}
	__Pin { __Name = Snk254 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_29; }}
	__Pin { __Name = Src255 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_22; }}
	__Pin { __Name = Snk255 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_30; }}
	__Pin { __Name = Src256 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_23; }}
	__Pin { __Name = Snk256 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot15.DP_31; }}
	__Pin { __Name = Src257 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_0; }}
	__Pin { __Name = Snk257 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_8; }}
	__Pin { __Name = Src258 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_1; }}
	__Pin { __Name = Snk258 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_9; }}
	__Pin { __Name = Src259 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_2; }}
	__Pin { __Name = Snk259 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_10; }}
	__Pin { __Name = Src260 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_3; }}
	__Pin { __Name = Snk260 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_11; }}
	__Pin { __Name = Src261 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_4; }}
	__Pin { __Name = Snk261 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_12; }}
	__Pin { __Name = Src262 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_5; }}
	__Pin { __Name = Snk262 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_13; }}
	__Pin { __Name = Src263 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_6; }}
	__Pin { __Name = Snk263 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_14; }}
	__Pin { __Name = Src264 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_7; }}
	__Pin { __Name = Snk264 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_15; }}
	__Pin { __Name = Src265 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_16; }}
	__Pin { __Name = Snk265 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_24; }}
	__Pin { __Name = Src266 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_17; }}
	__Pin { __Name = Snk266 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_25; }}
	__Pin { __Name = Src267 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_18; }}
	__Pin { __Name = Snk267 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_26; }}
	__Pin { __Name = Src268 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_19; }}
	__Pin { __Name = Snk268 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_27; }}
	__Pin { __Name = Src269 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_20; }}
	__Pin { __Name = Snk269 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_28; }}
	__Pin { __Name = Src270 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_21; }}
	__Pin { __Name = Snk270 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_29; }}
	__Pin { __Name = Src271 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_22; }}
	__Pin { __Name = Snk271 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_30; }}
	__Pin { __Name = Src272 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_23; }}
	__Pin { __Name = Snk272 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot19.DP_31; }}
	__Pin { __Name = Src273 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_0; }}
	__Pin { __Name = Snk273 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_8; }}
	__Pin { __Name = Src274 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_1; }}
	__Pin { __Name = Snk274 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_9; }}
	__Pin { __Name = Src275 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_2; }}
	__Pin { __Name = Snk275 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_10; }}
	__Pin { __Name = Src276 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_3; }}
	__Pin { __Name = Snk276 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_11; }}
	__Pin { __Name = Src277 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_4; }}
	__Pin { __Name = Snk277 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_12; }}
	__Pin { __Name = Src278 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_5; }}
	__Pin { __Name = Snk278 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_13; }}
	__Pin { __Name = Src279 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_6; }}
	__Pin { __Name = Snk279 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_14; }}
	__Pin { __Name = Src280 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_7; }}
	__Pin { __Name = Snk280 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_15; }}
	__Pin { __Name = Src281 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_16; }}
	__Pin { __Name = Snk281 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_24; }}
	__Pin { __Name = Src282 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_17; }}
	__Pin { __Name = Snk282 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_25; }}
	__Pin { __Name = Src283 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_18; }}
	__Pin { __Name = Snk283 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_26; }}
	__Pin { __Name = Src284 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_19; }}
	__Pin { __Name = Snk284 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_27; }}
	__Pin { __Name = Src285 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_20; }}
	__Pin { __Name = Snk285 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_28; }}
	__Pin { __Name = Src286 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_21; }}
	__Pin { __Name = Snk286 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_29; }}
	__Pin { __Name = Src287 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_22; }}
	__Pin { __Name = Snk287 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_30; }}
	__Pin { __Name = Src288 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_23; }}
	__Pin { __Name = Snk288 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot20.DP_31; }}
	__Pin { __Name = Src289 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_0; }}
	__Pin { __Name = Snk289 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_8; }}
	__Pin { __Name = Src290 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_1; }}
	__Pin { __Name = Snk290 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_9; }}
	__Pin { __Name = Src291 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_2; }}
	__Pin { __Name = Snk291 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_10; }}
	__Pin { __Name = Src292 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_3; }}
	__Pin { __Name = Snk292 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_11; }}
	__Pin { __Name = Src293 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_4; }}
	__Pin { __Name = Snk293 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_12; }}
	__Pin { __Name = Src294 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_5; }}
	__Pin { __Name = Snk294 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_13; }}
	__Pin { __Name = Src295 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_6; }}
	__Pin { __Name = Snk295 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_14; }}
	__Pin { __Name = Src296 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_7; }}
	__Pin { __Name = Snk296 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_15; }}
	__Pin { __Name = Src297 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_16; }}
	__Pin { __Name = Snk297 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_24; }}
	__Pin { __Name = Src298 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_17; }}
	__Pin { __Name = Snk298 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_25; }}
	__Pin { __Name = Src299 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_18; }}
	__Pin { __Name = Snk299 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_26; }}
	__Pin { __Name = Src300 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_19; }}
	__Pin { __Name = Snk300 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_27; }}
	__Pin { __Name = Src301 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_20; }}
	__Pin { __Name = Snk301 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_28; }}
	__Pin { __Name = Src302 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_21; }}
	__Pin { __Name = Snk302 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_29; }}
	__Pin { __Name = Src303 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_22; }}
	__Pin { __Name = Snk303 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_30; }}
	__Pin { __Name = Src304 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_23; }}
	__Pin { __Name = Snk304 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot18.DP_31; }}
	__Pin { __Name = Src305 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_0; }}
	__Pin { __Name = Snk305 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_8; }}
	__Pin { __Name = Src306 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_1; }}
	__Pin { __Name = Snk306 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_9; }}
	__Pin { __Name = Src307 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_2; }}
	__Pin { __Name = Snk307 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_10; }}
	__Pin { __Name = Src308 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_3; }}
	__Pin { __Name = Snk308 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_11; }}
	__Pin { __Name = Src309 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_4; }}
	__Pin { __Name = Snk309 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_12; }}
	__Pin { __Name = Src310 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_5; }}
	__Pin { __Name = Snk310 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_13; }}
	__Pin { __Name = Src311 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_6; }}
	__Pin { __Name = Snk311 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_14; }}
	__Pin { __Name = Src312 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_7; }}
	__Pin { __Name = Snk312 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_15; }}
	__Pin { __Name = Src313 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_16; }}
	__Pin { __Name = Snk313 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_24; }}
	__Pin { __Name = Src314 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_17; }}
	__Pin { __Name = Snk314 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_25; }}
	__Pin { __Name = Src315 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_18; }}
	__Pin { __Name = Snk315 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_26; }}
	__Pin { __Name = Src316 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_19; }}
	__Pin { __Name = Snk316 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_27; }}
	__Pin { __Name = Src317 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_20; }}
	__Pin { __Name = Snk317 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_28; }}
	__Pin { __Name = Src318 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_21; }}
	__Pin { __Name = Snk318 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_29; }}
	__Pin { __Name = Src319 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_22; }}
	__Pin { __Name = Snk319 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_30; }}
	__Pin { __Name = Src320 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_23; }}
	__Pin { __Name = Snk320 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot21.DP_31; }}
	__Pin { __Name = Src321 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_0; }}
	__Pin { __Name = Snk321 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_8; }}
	__Pin { __Name = Src322 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_1; }}
	__Pin { __Name = Snk322 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_9; }}
	__Pin { __Name = Src323 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_2; }}
	__Pin { __Name = Snk323 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_10; }}
	__Pin { __Name = Src324 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_3; }}
	__Pin { __Name = Snk324 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_11; }}
	__Pin { __Name = Src325 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_4; }}
	__Pin { __Name = Snk325 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_12; }}
	__Pin { __Name = Src326 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_5; }}
	__Pin { __Name = Snk326 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_13; }}
	__Pin { __Name = Src327 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_6; }}
	__Pin { __Name = Snk327 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_14; }}
	__Pin { __Name = Src328 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_7; }}
	__Pin { __Name = Snk328 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_15; }}
	__Pin { __Name = Src329 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_16; }}
	__Pin { __Name = Snk329 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_24; }}
	__Pin { __Name = Src330 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_17; }}
	__Pin { __Name = Snk330 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_25; }}
	__Pin { __Name = Src331 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_18; }}
	__Pin { __Name = Snk331 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_26; }}
	__Pin { __Name = Src332 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_19; }}
	__Pin { __Name = Snk332 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_27; }}
	__Pin { __Name = Src333 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_20; }}
	__Pin { __Name = Snk333 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_28; }}
	__Pin { __Name = Src334 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_21; }}
	__Pin { __Name = Snk334 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_29; }}
	__Pin { __Name = Src335 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_22; }}
	__Pin { __Name = Snk335 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_30; }}
	__Pin { __Name = Src336 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_23; }}
	__Pin { __Name = Snk336 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot17.DP_31; }}
	__Pin { __Name = Src337 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_0; }}
	__Pin { __Name = Snk337 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_8; }}
	__Pin { __Name = Src338 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_1; }}
	__Pin { __Name = Snk338 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_9; }}
	__Pin { __Name = Src339 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_2; }}
	__Pin { __Name = Snk339 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_10; }}
	__Pin { __Name = Src340 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_3; }}
	__Pin { __Name = Snk340 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_11; }}
	__Pin { __Name = Src341 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_4; }}
	__Pin { __Name = Snk341 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_12; }}
	__Pin { __Name = Src342 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_5; }}
	__Pin { __Name = Snk342 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_13; }}
	__Pin { __Name = Src343 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_6; }}
	__Pin { __Name = Snk343 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_14; }}
	__Pin { __Name = Src344 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_7; }}
	__Pin { __Name = Snk344 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_15; }}
	__Pin { __Name = Src345 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_16; }}
	__Pin { __Name = Snk345 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_24; }}
	__Pin { __Name = Src346 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_17; }}
	__Pin { __Name = Snk346 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_25; }}
	__Pin { __Name = Src347 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_18; }}
	__Pin { __Name = Snk347 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_26; }}
	__Pin { __Name = Src348 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_19; }}
	__Pin { __Name = Snk348 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_27; }}
	__Pin { __Name = Src349 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_20; }}
	__Pin { __Name = Snk349 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_28; }}
	__Pin { __Name = Src350 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_21; }}
	__Pin { __Name = Snk350 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_29; }}
	__Pin { __Name = Src351 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_22; }}
	__Pin { __Name = Snk351 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_30; }}
	__Pin { __Name = Src352 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_23; }}
	__Pin { __Name = Snk352 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot22.DP_31; }}
	__Pin { __Name = Src353 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_0; }}
	__Pin { __Name = Snk353 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_8; }}
	__Pin { __Name = Src354 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_1; }}
	__Pin { __Name = Snk354 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_9; }}
	__Pin { __Name = Src355 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_2; }}
	__Pin { __Name = Snk355 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_10; }}
	__Pin { __Name = Src356 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_3; }}
	__Pin { __Name = Snk356 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_11; }}
	__Pin { __Name = Src357 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_4; }}
	__Pin { __Name = Snk357 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_12; }}
	__Pin { __Name = Src358 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_5; }}
	__Pin { __Name = Snk358 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_13; }}
	__Pin { __Name = Src359 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_6; }}
	__Pin { __Name = Snk359 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_14; }}
	__Pin { __Name = Src360 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_7; }}
	__Pin { __Name = Snk360 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_15; }}
	__Pin { __Name = Src361 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_16; }}
	__Pin { __Name = Snk361 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_24; }}
	__Pin { __Name = Src362 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_17; }}
	__Pin { __Name = Snk362 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_25; }}
	__Pin { __Name = Src363 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_18; }}
	__Pin { __Name = Snk363 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_26; }}
	__Pin { __Name = Src364 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_19; }}
	__Pin { __Name = Snk364 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_27; }}
	__Pin { __Name = Src365 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_20; }}
	__Pin { __Name = Snk365 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_28; }}
	__Pin { __Name = Src366 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_21; }}
	__Pin { __Name = Snk366 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_29; }}
	__Pin { __Name = Src367 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_22; }}
	__Pin { __Name = Snk367 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_30; }}
	__Pin { __Name = Src368 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_23; }}
	__Pin { __Name = Snk368 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot16.DP_31; }}
	__Pin { __Name = Src369 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_0; }}
	__Pin { __Name = Snk369 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_8; }}
	__Pin { __Name = Src370 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_1; }}
	__Pin { __Name = Snk370 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_9; }}
	__Pin { __Name = Src371 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_2; }}
	__Pin { __Name = Snk371 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_10; }}
	__Pin { __Name = Src372 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_3; }}
	__Pin { __Name = Snk372 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_11; }}
	__Pin { __Name = Src373 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_4; }}
	__Pin { __Name = Snk373 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_12; }}
	__Pin { __Name = Src374 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_5; }}
	__Pin { __Name = Snk374 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_13; }}
	__Pin { __Name = Src375 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_6; }}
	__Pin { __Name = Snk375 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_14; }}
	__Pin { __Name = Src376 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_7; }}
	__Pin { __Name = Snk376 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_15; }}
	__Pin { __Name = Src377 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_16; }}
	__Pin { __Name = Snk377 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_24; }}
	__Pin { __Name = Src378 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_17; }}
	__Pin { __Name = Snk378 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_25; }}
	__Pin { __Name = Src379 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_18; }}
	__Pin { __Name = Snk379 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_26; }}
	__Pin { __Name = Src380 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_19; }}
	__Pin { __Name = Snk380 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_27; }}
	__Pin { __Name = Src381 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_20; }}
	__Pin { __Name = Snk381 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_28; }}
	__Pin { __Name = Src382 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_21; }}
	__Pin { __Name = Snk382 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_29; }}
	__Pin { __Name = Src383 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_22; }}
	__Pin { __Name = Snk383 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_30; }}
	__Pin { __Name = Src384 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_23; }}
	__Pin { __Name = Snk384 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot23.DP_31; }}
	__Pin { __Name = Src385 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_0; }}
	__Pin { __Name = Snk385 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_8; }}
	__Pin { __Name = Src386 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_1; }}
	__Pin { __Name = Snk386 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_9; }}
	__Pin { __Name = Src387 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_2; }}
	__Pin { __Name = Snk387 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_10; }}
	__Pin { __Name = Src388 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_3; }}
	__Pin { __Name = Snk388 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_11; }}
	__Pin { __Name = Src389 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_4; }}
	__Pin { __Name = Snk389 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_12; }}
	__Pin { __Name = Src390 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_5; }}
	__Pin { __Name = Snk390 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_13; }}
	__Pin { __Name = Src391 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_6; }}
	__Pin { __Name = Snk391 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_14; }}
	__Pin { __Name = Src392 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_7; }}
	__Pin { __Name = Snk392 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_15; }}
	__Pin { __Name = Src393 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_16; }}
	__Pin { __Name = Snk393 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_24; }}
	__Pin { __Name = Src394 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_17; }}
	__Pin { __Name = Snk394 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_25; }}
	__Pin { __Name = Src395 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_18; }}
	__Pin { __Name = Snk395 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_26; }}
	__Pin { __Name = Src396 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_19; }}
	__Pin { __Name = Snk396 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_27; }}
	__Pin { __Name = Src397 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_20; }}
	__Pin { __Name = Snk397 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_28; }}
	__Pin { __Name = Src398 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_21; }}
	__Pin { __Name = Snk398 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_29; }}
	__Pin { __Name = Src399 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_22; }}
	__Pin { __Name = Snk399 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_30; }}
	__Pin { __Name = Src400 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_23; }}
	__Pin { __Name = Snk400 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot27.DP_31; }}
	__Pin { __Name = Src401 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_0; }}
	__Pin { __Name = Snk401 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_8; }}
	__Pin { __Name = Src402 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_1; }}
	__Pin { __Name = Snk402 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_9; }}
	__Pin { __Name = Src403 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_2; }}
	__Pin { __Name = Snk403 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_10; }}
	__Pin { __Name = Src404 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_3; }}
	__Pin { __Name = Snk404 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_11; }}
	__Pin { __Name = Src405 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_4; }}
	__Pin { __Name = Snk405 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_12; }}
	__Pin { __Name = Src406 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_5; }}
	__Pin { __Name = Snk406 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_13; }}
	__Pin { __Name = Src407 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_6; }}
	__Pin { __Name = Snk407 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_14; }}
	__Pin { __Name = Src408 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_7; }}
	__Pin { __Name = Snk408 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_15; }}
	__Pin { __Name = Src409 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_16; }}
	__Pin { __Name = Snk409 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_24; }}
	__Pin { __Name = Src410 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_17; }}
	__Pin { __Name = Snk410 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_25; }}
	__Pin { __Name = Src411 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_18; }}
	__Pin { __Name = Snk411 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_26; }}
	__Pin { __Name = Src412 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_19; }}
	__Pin { __Name = Snk412 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_27; }}
	__Pin { __Name = Src413 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_20; }}
	__Pin { __Name = Snk413 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_28; }}
	__Pin { __Name = Src414 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_21; }}
	__Pin { __Name = Snk414 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_29; }}
	__Pin { __Name = Src415 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_22; }}
	__Pin { __Name = Snk415 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_30; }}
	__Pin { __Name = Src416 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_23; }}
	__Pin { __Name = Snk416 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot28.DP_31; }}
	__Pin { __Name = Src417 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_0; }}
	__Pin { __Name = Snk417 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_8; }}
	__Pin { __Name = Src418 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_1; }}
	__Pin { __Name = Snk418 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_9; }}
	__Pin { __Name = Src419 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_2; }}
	__Pin { __Name = Snk419 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_10; }}
	__Pin { __Name = Src420 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_3; }}
	__Pin { __Name = Snk420 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_11; }}
	__Pin { __Name = Src421 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_4; }}
	__Pin { __Name = Snk421 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_12; }}
	__Pin { __Name = Src422 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_5; }}
	__Pin { __Name = Snk422 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_13; }}
	__Pin { __Name = Src423 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_6; }}
	__Pin { __Name = Snk423 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_14; }}
	__Pin { __Name = Src424 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_7; }}
	__Pin { __Name = Snk424 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_15; }}
	__Pin { __Name = Src425 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_16; }}
	__Pin { __Name = Snk425 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_24; }}
	__Pin { __Name = Src426 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_17; }}
	__Pin { __Name = Snk426 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_25; }}
	__Pin { __Name = Src427 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_18; }}
	__Pin { __Name = Snk427 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_26; }}
	__Pin { __Name = Src428 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_19; }}
	__Pin { __Name = Snk428 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_27; }}
	__Pin { __Name = Src429 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_20; }}
	__Pin { __Name = Snk429 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_28; }}
	__Pin { __Name = Src430 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_21; }}
	__Pin { __Name = Snk430 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_29; }}
	__Pin { __Name = Src431 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_22; }}
	__Pin { __Name = Snk431 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_30; }}
	__Pin { __Name = Src432 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_23; }}
	__Pin { __Name = Snk432 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot26.DP_31; }}
	__Pin { __Name = Src433 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_0; }}
	__Pin { __Name = Snk433 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_8; }}
	__Pin { __Name = Src434 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_1; }}
	__Pin { __Name = Snk434 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_9; }}
	__Pin { __Name = Src435 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_2; }}
	__Pin { __Name = Snk435 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_10; }}
	__Pin { __Name = Src436 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_3; }}
	__Pin { __Name = Snk436 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_11; }}
	__Pin { __Name = Src437 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_4; }}
	__Pin { __Name = Snk437 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_12; }}
	__Pin { __Name = Src438 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_5; }}
	__Pin { __Name = Snk438 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_13; }}
	__Pin { __Name = Src439 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_6; }}
	__Pin { __Name = Snk439 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_14; }}
	__Pin { __Name = Src440 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_7; }}
	__Pin { __Name = Snk440 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_15; }}
	__Pin { __Name = Src441 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_16; }}
	__Pin { __Name = Snk441 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_24; }}
	__Pin { __Name = Src442 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_17; }}
	__Pin { __Name = Snk442 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_25; }}
	__Pin { __Name = Src443 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_18; }}
	__Pin { __Name = Snk443 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_26; }}
	__Pin { __Name = Src444 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_19; }}
	__Pin { __Name = Snk444 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_27; }}
	__Pin { __Name = Src445 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_20; }}
	__Pin { __Name = Snk445 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_28; }}
	__Pin { __Name = Src446 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_21; }}
	__Pin { __Name = Snk446 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_29; }}
	__Pin { __Name = Src447 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_22; }}
	__Pin { __Name = Snk447 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_30; }}
	__Pin { __Name = Src448 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_23; }}
	__Pin { __Name = Snk448 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot29.DP_31; }}
	__Pin { __Name = Src449 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_0; }}
	__Pin { __Name = Snk449 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_8; }}
	__Pin { __Name = Src450 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_1; }}
	__Pin { __Name = Snk450 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_9; }}
	__Pin { __Name = Src451 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_2; }}
	__Pin { __Name = Snk451 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_10; }}
	__Pin { __Name = Src452 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_3; }}
	__Pin { __Name = Snk452 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_11; }}
	__Pin { __Name = Src453 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_4; }}
	__Pin { __Name = Snk453 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_12; }}
	__Pin { __Name = Src454 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_5; }}
	__Pin { __Name = Snk454 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_13; }}
	__Pin { __Name = Src455 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_6; }}
	__Pin { __Name = Snk455 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_14; }}
	__Pin { __Name = Src456 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_7; }}
	__Pin { __Name = Snk456 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_15; }}
	__Pin { __Name = Src457 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_16; }}
	__Pin { __Name = Snk457 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_24; }}
	__Pin { __Name = Src458 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_17; }}
	__Pin { __Name = Snk458 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_25; }}
	__Pin { __Name = Src459 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_18; }}
	__Pin { __Name = Snk459 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_26; }}
	__Pin { __Name = Src460 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_19; }}
	__Pin { __Name = Snk460 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_27; }}
	__Pin { __Name = Src461 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_20; }}
	__Pin { __Name = Snk461 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_28; }}
	__Pin { __Name = Src462 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_21; }}
	__Pin { __Name = Snk462 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_29; }}
	__Pin { __Name = Src463 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_22; }}
	__Pin { __Name = Snk463 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_30; }}
	__Pin { __Name = Src464 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_23; }}
	__Pin { __Name = Snk464 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot25.DP_31; }}
	__Pin { __Name = Src465 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_0; }}
	__Pin { __Name = Snk465 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_8; }}
	__Pin { __Name = Src466 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_1; }}
	__Pin { __Name = Snk466 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_9; }}
	__Pin { __Name = Src467 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_2; }}
	__Pin { __Name = Snk467 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_10; }}
	__Pin { __Name = Src468 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_3; }}
	__Pin { __Name = Snk468 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_11; }}
	__Pin { __Name = Src469 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_4; }}
	__Pin { __Name = Snk469 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_12; }}
	__Pin { __Name = Src470 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_5; }}
	__Pin { __Name = Snk470 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_13; }}
	__Pin { __Name = Src471 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_6; }}
	__Pin { __Name = Snk471 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_14; }}
	__Pin { __Name = Src472 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_7; }}
	__Pin { __Name = Snk472 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_15; }}
	__Pin { __Name = Src473 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_16; }}
	__Pin { __Name = Snk473 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_24; }}
	__Pin { __Name = Src474 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_17; }}
	__Pin { __Name = Snk474 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_25; }}
	__Pin { __Name = Src475 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_18; }}
	__Pin { __Name = Snk475 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_26; }}
	__Pin { __Name = Src476 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_19; }}
	__Pin { __Name = Snk476 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_27; }}
	__Pin { __Name = Src477 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_20; }}
	__Pin { __Name = Snk477 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_28; }}
	__Pin { __Name = Src478 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_21; }}
	__Pin { __Name = Snk478 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_29; }}
	__Pin { __Name = Src479 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_22; }}
	__Pin { __Name = Snk479 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_30; }}
	__Pin { __Name = Src480 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_23; }}
	__Pin { __Name = Snk480 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot30.DP_31; }}
	__Pin { __Name = Src481 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_0; }}
	__Pin { __Name = Snk481 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_8; }}
	__Pin { __Name = Src482 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_1; }}
	__Pin { __Name = Snk482 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_9; }}
	__Pin { __Name = Src483 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_2; }}
	__Pin { __Name = Snk483 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_10; }}
	__Pin { __Name = Src484 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_3; }}
	__Pin { __Name = Snk484 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_11; }}
	__Pin { __Name = Src485 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_4; }}
	__Pin { __Name = Snk485 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_12; }}
	__Pin { __Name = Src486 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_5; }}
	__Pin { __Name = Snk486 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_13; }}
	__Pin { __Name = Src487 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_6; }}
	__Pin { __Name = Snk487 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_14; }}
	__Pin { __Name = Src488 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_7; }}
	__Pin { __Name = Snk488 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_15; }}
	__Pin { __Name = Src489 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_16; }}
	__Pin { __Name = Snk489 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_24; }}
	__Pin { __Name = Src490 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_17; }}
	__Pin { __Name = Snk490 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_25; }}
	__Pin { __Name = Src491 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_18; }}
	__Pin { __Name = Snk491 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_26; }}
	__Pin { __Name = Src492 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_19; }}
	__Pin { __Name = Snk492 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_27; }}
	__Pin { __Name = Src493 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_20; }}
	__Pin { __Name = Snk493 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_28; }}
	__Pin { __Name = Src494 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_21; }}
	__Pin { __Name = Snk494 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_29; }}
	__Pin { __Name = Src495 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_22; }}
	__Pin { __Name = Snk495 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_30; }}
	__Pin { __Name = Src496 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_23; }}
	__Pin { __Name = Snk496 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot24.DP_31; }}
	__Pin { __Name = Src497 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_0; }}
	__Pin { __Name = Snk497 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_8; }}
	__Pin { __Name = Src498 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_1; }}
	__Pin { __Name = Snk498 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_9; }}
	__Pin { __Name = Src499 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_2; }}
	__Pin { __Name = Snk499 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_10; }}
	__Pin { __Name = Src500 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_3; }}
	__Pin { __Name = Snk500 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_11; }}
	__Pin { __Name = Src501 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_4; }}
	__Pin { __Name = Snk501 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_12; }}
	__Pin { __Name = Src502 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_5; }}
	__Pin { __Name = Snk502 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_13; }}
	__Pin { __Name = Src503 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_6; }}
	__Pin { __Name = Snk503 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_14; }}
	__Pin { __Name = Src504 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_7; }}
	__Pin { __Name = Snk504 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_15; }}
	__Pin { __Name = Src505 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_16; }}
	__Pin { __Name = Snk505 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_24; }}
	__Pin { __Name = Src506 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_17; }}
	__Pin { __Name = Snk506 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_25; }}
	__Pin { __Name = Src507 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_18; }}
	__Pin { __Name = Snk507 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_26; }}
	__Pin { __Name = Src508 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_19; }}
	__Pin { __Name = Snk508 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_27; }}
	__Pin { __Name = Src509 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_20; }}
	__Pin { __Name = Snk509 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_28; }}
	__Pin { __Name = Src510 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_21; }}
	__Pin { __Name = Snk510 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_29; }}
	__Pin { __Name = Src511 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_22; }}
	__Pin { __Name = Snk511 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_30; }}
	__Pin { __Name = Src512 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_23; }}
	__Pin { __Name = Snk512 ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot31.DP_31; }}
	__MaxSite = 1;
	__SyncToConfig = __True;
}
__PinGroup PG_OneSite_1Pin {
  __Group = __Expression { __String = "Src1"; }
}
__PinGroup PG_OneSite_1Pin_Plus {
  __Group = __Expression { __String = "Src1+Snk1"; }
}
__PinGroup PG_OneSite_2Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2"; }
}
__PinGroup PG_OneSite_4Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4"; }
}
__PinGroup PG_OneSite_8Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4+Src5+Snk5+Src6+Snk6+Src7+Snk7+Src8+Snk8"; }
}
__PinGroup PG_OneSite_16Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4+Src5+Snk5+Src6+Snk6+Src7+Snk7+Src8+Snk8+Src9+Snk9+Src10+Snk10+Src11+Snk11+Src12+Snk12+Src13+Snk13+Src14+Snk14+Src15+Snk15+Src16+Snk16"; }
}
__PinGroup PG_OneSite_32Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4+Src5+Snk5+Src6+Snk6+Src7+Snk7+Src8+Snk8+Src9+Snk9+Src10+Snk10+Src11+Snk11+Src12+Snk12+Src13+Snk13+Src14+Snk14+Src15+Snk15+Src16+Snk16+Src17+Snk17+Src18+Snk18+Src19+Snk19+Src20+Snk20+Src21+Snk21+Src22+Snk22+Src23+Snk23+Src24+Snk24+Src25+Snk25+Src26+Snk26+Src27+Snk27+Src28+Snk28+Src29+Snk29+Src30+Snk30+Src31+Snk31+Src32+Snk32"; }
}
__PinGroup PG_OneSite_64Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4+Src5+Snk5+Src6+Snk6+Src7+Snk7+Src8+Snk8+Src9+Snk9+Src10+Snk10+Src11+Snk11+Src12+Snk12+Src13+Snk13+Src14+Snk14+Src15+Snk15+Src16+Snk16+Src17+Snk17+Src18+Snk18+Src19+Snk19+Src20+Snk20+Src21+Snk21+Src22+Snk22+Src23+Snk23+Src24+Snk24+Src25+Snk25+Src26+Snk26+Src27+Snk27+Src28+Snk28+Src29+Snk29+Src30+Snk30+Src31+Snk31+Src32+Snk32+Src33+Snk33+Src34+Snk34+Src35+Snk35+Src36+Snk36+Src37+Snk37+Src38+Snk38+Src39+Snk39+Src40+Snk40+Src41+Snk41+Src42+Snk42+Src43+Snk43+Src44+Snk44+Src45+Snk45+Src46+Snk46+Src47+Snk47+Src48+Snk48+Src49+Snk49+Src50+Snk50+Src51+Snk51+Src52+Snk52+Src53+Snk53+Src54+Snk54+Src55+Snk55+Src56+Snk56+Src57+Snk57+Src58+Snk58+Src59+Snk59+Src60+Snk60+Src61+Snk61+Src62+Snk62+Src63+Snk63+Src64+Snk64"; }
}
__PinGroup PG_OneSite_128Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4+Src5+Snk5+Src6+Snk6+Src7+Snk7+Src8+Snk8+Src9+Snk9+Src10+Snk10+Src11+Snk11+Src12+Snk12+Src13+Snk13+Src14+Snk14+Src15+Snk15+Src16+Snk16+Src17+Snk17+Src18+Snk18+Src19+Snk19+Src20+Snk20+Src21+Snk21+Src22+Snk22+Src23+Snk23+Src24+Snk24+Src25+Snk25+Src26+Snk26+Src27+Snk27+Src28+Snk28+Src29+Snk29+Src30+Snk30+Src31+Snk31+Src32+Snk32+Src33+Snk33+Src34+Snk34+Src35+Snk35+Src36+Snk36+Src37+Snk37+Src38+Snk38+Src39+Snk39+Src40+Snk40+Src41+Snk41+Src42+Snk42+Src43+Snk43+Src44+Snk44+Src45+Snk45+Src46+Snk46+Src47+Snk47+Src48+Snk48+Src49+Snk49+Src50+Snk50+Src51+Snk51+Src52+Snk52+Src53+Snk53+Src54+Snk54+Src55+Snk55+Src56+Snk56+Src57+Snk57+Src58+Snk58+Src59+Snk59+Src60+Snk60+Src61+Snk61+Src62+Snk62+Src63+Snk63+Src64+Snk64+Src65+Snk65+Src66+Snk66+Src67+Snk67+Src68+Snk68+Src69+Snk69+Src70+Snk70+Src71+Snk71+Src72+Snk72+Src73+Snk73+Src74+Snk74+Src75+Snk75+Src76+Snk76+Src77+Snk77+Src78+Snk78+Src79+Snk79+Src80+Snk80+Src81+Snk81+Src82+Snk82+Src83+Snk83+Src84+Snk84+Src85+Snk85+Src86+Snk86+Src87+Snk87+Src88+Snk88+Src89+Snk89+Src90+Snk90+Src91+Snk91+Src92+Snk92+Src93+Snk93+Src94+Snk94+Src95+Snk95+Src96+Snk96+Src97+Snk97+Src98+Snk98+Src99+Snk99+Src100+Snk100+Src101+Snk101+Src102+Snk102+Src103+Snk103+Src104+Snk104+Src105+Snk105+Src106+Snk106+Src107+Snk107+Src108+Snk108+Src109+Snk109+Src110+Snk110+Src111+Snk111+Src112+Snk112+Src113+Snk113+Src114+Snk114+Src115+Snk115+Src116+Snk116+Src117+Snk117+Src118+Snk118+Src119+Snk119+Src120+Snk120+Src121+Snk121+Src122+Snk122+Src123+Snk123+Src124+Snk124+Src125+Snk125+Src126+Snk126+Src127+Snk127+Src128+Snk128"; }
}
__PinGroup PG_OneSite_256Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4+Src5+Snk5+Src6+Snk6+Src7+Snk7+Src8+Snk8+Src9+Snk9+Src10+Snk10+Src11+Snk11+Src12+Snk12+Src13+Snk13+Src14+Snk14+Src15+Snk15+Src16+Snk16+Src17+Snk17+Src18+Snk18+Src19+Snk19+Src20+Snk20+Src21+Snk21+Src22+Snk22+Src23+Snk23+Src24+Snk24+Src25+Snk25+Src26+Snk26+Src27+Snk27+Src28+Snk28+Src29+Snk29+Src30+Snk30+Src31+Snk31+Src32+Snk32+Src33+Snk33+Src34+Snk34+Src35+Snk35+Src36+Snk36+Src37+Snk37+Src38+Snk38+Src39+Snk39+Src40+Snk40+Src41+Snk41+Src42+Snk42+Src43+Snk43+Src44+Snk44+Src45+Snk45+Src46+Snk46+Src47+Snk47+Src48+Snk48+Src49+Snk49+Src50+Snk50+Src51+Snk51+Src52+Snk52+Src53+Snk53+Src54+Snk54+Src55+Snk55+Src56+Snk56+Src57+Snk57+Src58+Snk58+Src59+Snk59+Src60+Snk60+Src61+Snk61+Src62+Snk62+Src63+Snk63+Src64+Snk64+Src65+Snk65+Src66+Snk66+Src67+Snk67+Src68+Snk68+Src69+Snk69+Src70+Snk70+Src71+Snk71+Src72+Snk72+Src73+Snk73+Src74+Snk74+Src75+Snk75+Src76+Snk76+Src77+Snk77+Src78+Snk78+Src79+Snk79+Src80+Snk80+Src81+Snk81+Src82+Snk82+Src83+Snk83+Src84+Snk84+Src85+Snk85+Src86+Snk86+Src87+Snk87+Src88+Snk88+Src89+Snk89+Src90+Snk90+Src91+Snk91+Src92+Snk92+Src93+Snk93+Src94+Snk94+Src95+Snk95+Src96+Snk96+Src97+Snk97+Src98+Snk98+Src99+Snk99+Src100+Snk100+Src101+Snk101+Src102+Snk102+Src103+Snk103+Src104+Snk104+Src105+Snk105+Src106+Snk106+Src107+Snk107+Src108+Snk108+Src109+Snk109+Src110+Snk110+Src111+Snk111+Src112+Snk112+Src113+Snk113+Src114+Snk114+Src115+Snk115+Src116+Snk116+Src117+Snk117+Src118+Snk118+Src119+Snk119+Src120+Snk120+Src121+Snk121+Src122+Snk122+Src123+Snk123+Src124+Snk124+Src125+Snk125+Src126+Snk126+Src127+Snk127+Src128+Snk128+Src129+Snk129+Src130+Snk130+Src131+Snk131+Src132+Snk132+Src133+Snk133+Src134+Snk134+Src135+Snk135+Src136+Snk136+Src137+Snk137+Src138+Snk138+Src139+Snk139+Src140+Snk140+Src141+Snk141+Src142+Snk142+Src143+Snk143+Src144+Snk144+Src145+Snk145+Src146+Snk146+Src147+Snk147+Src148+Snk148+Src149+Snk149+Src150+Snk150+Src151+Snk151+Src152+Snk152+Src153+Snk153+Src154+Snk154+Src155+Snk155+Src156+Snk156+Src157+Snk157+Src158+Snk158+Src159+Snk159+Src160+Snk160+Src161+Snk161+Src162+Snk162+Src163+Snk163+Src164+Snk164+Src165+Snk165+Src166+Snk166+Src167+Snk167+Src168+Snk168+Src169+Snk169+Src170+Snk170+Src171+Snk171+Src172+Snk172+Src173+Snk173+Src174+Snk174+Src175+Snk175+Src176+Snk176+Src177+Snk177+Src178+Snk178+Src179+Snk179+Src180+Snk180+Src181+Snk181+Src182+Snk182+Src183+Snk183+Src184+Snk184+Src185+Snk185+Src186+Snk186+Src187+Snk187+Src188+Snk188+Src189+Snk189+Src190+Snk190+Src191+Snk191+Src192+Snk192+Src193+Snk193+Src194+Snk194+Src195+Snk195+Src196+Snk196+Src197+Snk197+Src198+Snk198+Src199+Snk199+Src200+Snk200+Src201+Snk201+Src202+Snk202+Src203+Snk203+Src204+Snk204+Src205+Snk205+Src206+Snk206+Src207+Snk207+Src208+Snk208+Src209+Snk209+Src210+Snk210+Src211+Snk211+Src212+Snk212+Src213+Snk213+Src214+Snk214+Src215+Snk215+Src216+Snk216+Src217+Snk217+Src218+Snk218+Src219+Snk219+Src220+Snk220+Src221+Snk221+Src222+Snk222+Src223+Snk223+Src224+Snk224+Src225+Snk225+Src226+Snk226+Src227+Snk227+Src228+Snk228+Src229+Snk229+Src230+Snk230+Src231+Snk231+Src232+Snk232+Src233+Snk233+Src234+Snk234+Src235+Snk235+Src236+Snk236+Src237+Snk237+Src238+Snk238+Src239+Snk239+Src240+Snk240+Src241+Snk241+Src242+Snk242+Src243+Snk243+Src244+Snk244+Src245+Snk245+Src246+Snk246+Src247+Snk247+Src248+Snk248+Src249+Snk249+Src250+Snk250+Src251+Snk251+Src252+Snk252+Src253+Snk253+Src254+Snk254+Src255+Snk255+Src256+Snk256"; }
}
__PinGroup PG_OneSite_512Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4+Src5+Snk5+Src6+Snk6+Src7+Snk7+Src8+Snk8+Src9+Snk9+Src10+Snk10+Src11+Snk11+Src12+Snk12+Src13+Snk13+Src14+Snk14+Src15+Snk15+Src16+Snk16+Src17+Snk17+Src18+Snk18+Src19+Snk19+Src20+Snk20+Src21+Snk21+Src22+Snk22+Src23+Snk23+Src24+Snk24+Src25+Snk25+Src26+Snk26+Src27+Snk27+Src28+Snk28+Src29+Snk29+Src30+Snk30+Src31+Snk31+Src32+Snk32+Src33+Snk33+Src34+Snk34+Src35+Snk35+Src36+Snk36+Src37+Snk37+Src38+Snk38+Src39+Snk39+Src40+Snk40+Src41+Snk41+Src42+Snk42+Src43+Snk43+Src44+Snk44+Src45+Snk45+Src46+Snk46+Src47+Snk47+Src48+Snk48+Src49+Snk49+Src50+Snk50+Src51+Snk51+Src52+Snk52+Src53+Snk53+Src54+Snk54+Src55+Snk55+Src56+Snk56+Src57+Snk57+Src58+Snk58+Src59+Snk59+Src60+Snk60+Src61+Snk61+Src62+Snk62+Src63+Snk63+Src64+Snk64+Src65+Snk65+Src66+Snk66+Src67+Snk67+Src68+Snk68+Src69+Snk69+Src70+Snk70+Src71+Snk71+Src72+Snk72+Src73+Snk73+Src74+Snk74+Src75+Snk75+Src76+Snk76+Src77+Snk77+Src78+Snk78+Src79+Snk79+Src80+Snk80+Src81+Snk81+Src82+Snk82+Src83+Snk83+Src84+Snk84+Src85+Snk85+Src86+Snk86+Src87+Snk87+Src88+Snk88+Src89+Snk89+Src90+Snk90+Src91+Snk91+Src92+Snk92+Src93+Snk93+Src94+Snk94+Src95+Snk95+Src96+Snk96+Src97+Snk97+Src98+Snk98+Src99+Snk99+Src100+Snk100+Src101+Snk101+Src102+Snk102+Src103+Snk103+Src104+Snk104+Src105+Snk105+Src106+Snk106+Src107+Snk107+Src108+Snk108+Src109+Snk109+Src110+Snk110+Src111+Snk111+Src112+Snk112+Src113+Snk113+Src114+Snk114+Src115+Snk115+Src116+Snk116+Src117+Snk117+Src118+Snk118+Src119+Snk119+Src120+Snk120+Src121+Snk121+Src122+Snk122+Src123+Snk123+Src124+Snk124+Src125+Snk125+Src126+Snk126+Src127+Snk127+Src128+Snk128+Src129+Snk129+Src130+Snk130+Src131+Snk131+Src132+Snk132+Src133+Snk133+Src134+Snk134+Src135+Snk135+Src136+Snk136+Src137+Snk137+Src138+Snk138+Src139+Snk139+Src140+Snk140+Src141+Snk141+Src142+Snk142+Src143+Snk143+Src144+Snk144+Src145+Snk145+Src146+Snk146+Src147+Snk147+Src148+Snk148+Src149+Snk149+Src150+Snk150+Src151+Snk151+Src152+Snk152+Src153+Snk153+Src154+Snk154+Src155+Snk155+Src156+Snk156+Src157+Snk157+Src158+Snk158+Src159+Snk159+Src160+Snk160+Src161+Snk161+Src162+Snk162+Src163+Snk163+Src164+Snk164+Src165+Snk165+Src166+Snk166+Src167+Snk167+Src168+Snk168+Src169+Snk169+Src170+Snk170+Src171+Snk171+Src172+Snk172+Src173+Snk173+Src174+Snk174+Src175+Snk175+Src176+Snk176+Src177+Snk177+Src178+Snk178+Src179+Snk179+Src180+Snk180+Src181+Snk181+Src182+Snk182+Src183+Snk183+Src184+Snk184+Src185+Snk185+Src186+Snk186+Src187+Snk187+Src188+Snk188+Src189+Snk189+Src190+Snk190+Src191+Snk191+Src192+Snk192+Src193+Snk193+Src194+Snk194+Src195+Snk195+Src196+Snk196+Src197+Snk197+Src198+Snk198+Src199+Snk199+Src200+Snk200+Src201+Snk201+Src202+Snk202+Src203+Snk203+Src204+Snk204+Src205+Snk205+Src206+Snk206+Src207+Snk207+Src208+Snk208+Src209+Snk209+Src210+Snk210+Src211+Snk211+Src212+Snk212+Src213+Snk213+Src214+Snk214+Src215+Snk215+Src216+Snk216+Src217+Snk217+Src218+Snk218+Src219+Snk219+Src220+Snk220+Src221+Snk221+Src222+Snk222+Src223+Snk223+Src224+Snk224+Src225+Snk225+Src226+Snk226+Src227+Snk227+Src228+Snk228+Src229+Snk229+Src230+Snk230+Src231+Snk231+Src232+Snk232+Src233+Snk233+Src234+Snk234+Src235+Snk235+Src236+Snk236+Src237+Snk237+Src238+Snk238+Src239+Snk239+Src240+Snk240+Src241+Snk241+Src242+Snk242+Src243+Snk243+Src244+Snk244+Src245+Snk245+Src246+Snk246+Src247+Snk247+Src248+Snk248+Src249+Snk249+Src250+Snk250+Src251+Snk251+Src252+Snk252+Src253+Snk253+Src254+Snk254+Src255+Snk255+Src256+Snk256+Src257+Snk257+Src258+Snk258+Src259+Snk259+Src260+Snk260+Src261+Snk261+Src262+Snk262+Src263+Snk263+Src264+Snk264+Src265+Snk265+Src266+Snk266+Src267+Snk267+Src268+Snk268+Src269+Snk269+Src270+Snk270+Src271+Snk271+Src272+Snk272+Src273+Snk273+Src274+Snk274+Src275+Snk275+Src276+Snk276+Src277+Snk277+Src278+Snk278+Src279+Snk279+Src280+Snk280+Src281+Snk281+Src282+Snk282+Src283+Snk283+Src284+Snk284+Src285+Snk285+Src286+Snk286+Src287+Snk287+Src288+Snk288+Src289+Snk289+Src290+Snk290+Src291+Snk291+Src292+Snk292+Src293+Snk293+Src294+Snk294+Src295+Snk295+Src296+Snk296+Src297+Snk297+Src298+Snk298+Src299+Snk299+Src300+Snk300+Src301+Snk301+Src302+Snk302+Src303+Snk303+Src304+Snk304+Src305+Snk305+Src306+Snk306+Src307+Snk307+Src308+Snk308+Src309+Snk309+Src310+Snk310+Src311+Snk311+Src312+Snk312+Src313+Snk313+Src314+Snk314+Src315+Snk315+Src316+Snk316+Src317+Snk317+Src318+Snk318+Src319+Snk319+Src320+Snk320+Src321+Snk321+Src322+Snk322+Src323+Snk323+Src324+Snk324+Src325+Snk325+Src326+Snk326+Src327+Snk327+Src328+Snk328+Src329+Snk329+Src330+Snk330+Src331+Snk331+Src332+Snk332+Src333+Snk333+Src334+Snk334+Src335+Snk335+Src336+Snk336+Src337+Snk337+Src338+Snk338+Src339+Snk339+Src340+Snk340+Src341+Snk341+Src342+Snk342+Src343+Snk343+Src344+Snk344+Src345+Snk345+Src346+Snk346+Src347+Snk347+Src348+Snk348+Src349+Snk349+Src350+Snk350+Src351+Snk351+Src352+Snk352+Src353+Snk353+Src354+Snk354+Src355+Snk355+Src356+Snk356+Src357+Snk357+Src358+Snk358+Src359+Snk359+Src360+Snk360+Src361+Snk361+Src362+Snk362+Src363+Snk363+Src364+Snk364+Src365+Snk365+Src366+Snk366+Src367+Snk367+Src368+Snk368+Src369+Snk369+Src370+Snk370+Src371+Snk371+Src372+Snk372+Src373+Snk373+Src374+Snk374+Src375+Snk375+Src376+Snk376+Src377+Snk377+Src378+Snk378+Src379+Snk379+Src380+Snk380+Src381+Snk381+Src382+Snk382+Src383+Snk383+Src384+Snk384+Src385+Snk385+Src386+Snk386+Src387+Snk387+Src388+Snk388+Src389+Snk389+Src390+Snk390+Src391+Snk391+Src392+Snk392+Src393+Snk393+Src394+Snk394+Src395+Snk395+Src396+Snk396+Src397+Snk397+Src398+Snk398+Src399+Snk399+Src400+Snk400+Src401+Snk401+Src402+Snk402+Src403+Snk403+Src404+Snk404+Src405+Snk405+Src406+Snk406+Src407+Snk407+Src408+Snk408+Src409+Snk409+Src410+Snk410+Src411+Snk411+Src412+Snk412+Src413+Snk413+Src414+Snk414+Src415+Snk415+Src416+Snk416+Src417+Snk417+Src418+Snk418+Src419+Snk419+Src420+Snk420+Src421+Snk421+Src422+Snk422+Src423+Snk423+Src424+Snk424+Src425+Snk425+Src426+Snk426+Src427+Snk427+Src428+Snk428+Src429+Snk429+Src430+Snk430+Src431+Snk431+Src432+Snk432+Src433+Snk433+Src434+Snk434+Src435+Snk435+Src436+Snk436+Src437+Snk437+Src438+Snk438+Src439+Snk439+Src440+Snk440+Src441+Snk441+Src442+Snk442+Src443+Snk443+Src444+Snk444+Src445+Snk445+Src446+Snk446+Src447+Snk447+Src448+Snk448+Src449+Snk449+Src450+Snk450+Src451+Snk451+Src452+Snk452+Src453+Snk453+Src454+Snk454+Src455+Snk455+Src456+Snk456+Src457+Snk457+Src458+Snk458+Src459+Snk459+Src460+Snk460+Src461+Snk461+Src462+Snk462+Src463+Snk463+Src464+Snk464+Src465+Snk465+Src466+Snk466+Src467+Snk467+Src468+Snk468+Src469+Snk469+Src470+Snk470+Src471+Snk471+Src472+Snk472+Src473+Snk473+Src474+Snk474+Src475+Snk475+Src476+Snk476+Src477+Snk477+Src478+Snk478+Src479+Snk479+Src480+Snk480+Src481+Snk481+Src482+Snk482+Src483+Snk483+Src484+Snk484+Src485+Snk485+Src486+Snk486+Src487+Snk487+Src488+Snk488+Src489+Snk489+Src490+Snk490+Src491+Snk491+Src492+Snk492+Src493+Snk493+Src494+Snk494+Src495+Snk495+Src496+Snk496+Src497+Snk497+Src498+Snk498+Src499+Snk499+Src500+Snk500+Src501+Snk501+Src502+Snk502+Src503+Snk503+Src504+Snk504+Src505+Snk505+Src506+Snk506+Src507+Snk507+Src508+Snk508+Src509+Snk509+Src510+Snk510+Src511+Snk511+Src512+Snk512"; }

}

__PinGroup PG_1Pin {
	__Group = __Expression { __String = "Pin1"; }
}
__PinGroup PG_2Pins {
	__Group = __Expression { __String = "Pin2+Pin3"; }
}
__PinGroup PG_4Pins {
	__Group = __Expression { __String = "Pin5+Pin7+Pin4+Pin8"; }
}
__PinGroup PG_8Pins {
	__Group = __Expression { __String = "Pin5+Pin7+Pin6+Pin8+Pin4+Pin2+Pin3+Pin1"; }
}
__PinGroup PG_Ref_8Pins {
	__Group = __Expression { __String = "RefPin5+RefPin7+RefPin6+RefPin8+RefPin4+RefPin2+RefPin3+RefPin1"; }
}

__AdapterBoard max_fx2_sites_lb {
	__Pin { __Name = Src1   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_0; __SlotChannel[2] = @Slot4.DP_0; __SlotChannel[3] = @Slot2.DP_0; __SlotChannel[4] = @Slot5.DP_0; __SlotChannel[5] = @Slot1.DP_0; __SlotChannel[6] = @Slot6.DP_0; __SlotChannel[7] = @Slot0.DP_0; __SlotChannel[8] = @Slot7.DP_0; __SlotChannel[9] = @Slot11.DP_0; __SlotChannel[10] = @Slot12.DP_0; __SlotChannel[11] = @Slot10.DP_0; __SlotChannel[12] = @Slot13.DP_0; __SlotChannel[13] = @Slot9.DP_0; __SlotChannel[14] = @Slot14.DP_0; __SlotChannel[15] = @Slot8.DP_0; __SlotChannel[16] = @Slot15.DP_0; __SlotChannel[17] = @Slot19.DP_0; __SlotChannel[18] = @Slot20.DP_0; __SlotChannel[19] = @Slot18.DP_0; __SlotChannel[20] = @Slot21.DP_0; __SlotChannel[21] = @Slot17.DP_0; __SlotChannel[22] = @Slot22.DP_0; __SlotChannel[23] = @Slot16.DP_0; __SlotChannel[24] = @Slot23.DP_0; __SlotChannel[25] = @Slot27.DP_0; __SlotChannel[26] = @Slot28.DP_0; __SlotChannel[27] = @Slot26.DP_0; __SlotChannel[28] = @Slot29.DP_0; __SlotChannel[29] = @Slot25.DP_0; __SlotChannel[30] = @Slot30.DP_0; __SlotChannel[31] = @Slot24.DP_0; __SlotChannel[32] = @Slot31.DP_0; }}
	__Pin { __Name = Src2   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_1; __SlotChannel[2] = @Slot4.DP_1; __SlotChannel[3] = @Slot2.DP_1; __SlotChannel[4] = @Slot5.DP_1; __SlotChannel[5] = @Slot1.DP_1; __SlotChannel[6] = @Slot6.DP_1; __SlotChannel[7] = @Slot0.DP_1; __SlotChannel[8] = @Slot7.DP_1; __SlotChannel[9] = @Slot11.DP_1; __SlotChannel[10] = @Slot12.DP_1; __SlotChannel[11] = @Slot10.DP_1; __SlotChannel[12] = @Slot13.DP_1; __SlotChannel[13] = @Slot9.DP_1; __SlotChannel[14] = @Slot14.DP_1; __SlotChannel[15] = @Slot8.DP_1; __SlotChannel[16] = @Slot15.DP_1; __SlotChannel[17] = @Slot19.DP_1; __SlotChannel[18] = @Slot20.DP_1; __SlotChannel[19] = @Slot18.DP_1; __SlotChannel[20] = @Slot21.DP_1; __SlotChannel[21] = @Slot17.DP_1; __SlotChannel[22] = @Slot22.DP_1; __SlotChannel[23] = @Slot16.DP_1; __SlotChannel[24] = @Slot23.DP_1; __SlotChannel[25] = @Slot27.DP_1; __SlotChannel[26] = @Slot28.DP_1; __SlotChannel[27] = @Slot26.DP_1; __SlotChannel[28] = @Slot29.DP_1; __SlotChannel[29] = @Slot25.DP_1; __SlotChannel[30] = @Slot30.DP_1; __SlotChannel[31] = @Slot24.DP_1; __SlotChannel[32] = @Slot31.DP_1; }}
	__Pin { __Name = Src3   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_2; __SlotChannel[2] = @Slot4.DP_2; __SlotChannel[3] = @Slot2.DP_2; __SlotChannel[4] = @Slot5.DP_2; __SlotChannel[5] = @Slot1.DP_2; __SlotChannel[6] = @Slot6.DP_2; __SlotChannel[7] = @Slot0.DP_2; __SlotChannel[8] = @Slot7.DP_2; __SlotChannel[9] = @Slot11.DP_2; __SlotChannel[10] = @Slot12.DP_2; __SlotChannel[11] = @Slot10.DP_2; __SlotChannel[12] = @Slot13.DP_2; __SlotChannel[13] = @Slot9.DP_2; __SlotChannel[14] = @Slot14.DP_2; __SlotChannel[15] = @Slot8.DP_2; __SlotChannel[16] = @Slot15.DP_2; __SlotChannel[17] = @Slot19.DP_2; __SlotChannel[18] = @Slot20.DP_2; __SlotChannel[19] = @Slot18.DP_2; __SlotChannel[20] = @Slot21.DP_2; __SlotChannel[21] = @Slot17.DP_2; __SlotChannel[22] = @Slot22.DP_2; __SlotChannel[23] = @Slot16.DP_2; __SlotChannel[24] = @Slot23.DP_2; __SlotChannel[25] = @Slot27.DP_2; __SlotChannel[26] = @Slot28.DP_2; __SlotChannel[27] = @Slot26.DP_2; __SlotChannel[28] = @Slot29.DP_2; __SlotChannel[29] = @Slot25.DP_2; __SlotChannel[30] = @Slot30.DP_2; __SlotChannel[31] = @Slot24.DP_2; __SlotChannel[32] = @Slot31.DP_2; }}
	__Pin { __Name = Src4   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_3; __SlotChannel[2] = @Slot4.DP_3; __SlotChannel[3] = @Slot2.DP_3; __SlotChannel[4] = @Slot5.DP_3; __SlotChannel[5] = @Slot1.DP_3; __SlotChannel[6] = @Slot6.DP_3; __SlotChannel[7] = @Slot0.DP_3; __SlotChannel[8] = @Slot7.DP_3; __SlotChannel[9] = @Slot11.DP_3; __SlotChannel[10] = @Slot12.DP_3; __SlotChannel[11] = @Slot10.DP_3; __SlotChannel[12] = @Slot13.DP_3; __SlotChannel[13] = @Slot9.DP_3; __SlotChannel[14] = @Slot14.DP_3; __SlotChannel[15] = @Slot8.DP_3; __SlotChannel[16] = @Slot15.DP_3; __SlotChannel[17] = @Slot19.DP_3; __SlotChannel[18] = @Slot20.DP_3; __SlotChannel[19] = @Slot18.DP_3; __SlotChannel[20] = @Slot21.DP_3; __SlotChannel[21] = @Slot17.DP_3; __SlotChannel[22] = @Slot22.DP_3; __SlotChannel[23] = @Slot16.DP_3; __SlotChannel[24] = @Slot23.DP_3; __SlotChannel[25] = @Slot27.DP_3; __SlotChannel[26] = @Slot28.DP_3; __SlotChannel[27] = @Slot26.DP_3; __SlotChannel[28] = @Slot29.DP_3; __SlotChannel[29] = @Slot25.DP_3; __SlotChannel[30] = @Slot30.DP_3; __SlotChannel[31] = @Slot24.DP_3; __SlotChannel[32] = @Slot31.DP_3; }}
	__Pin { __Name = Src5   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_4; __SlotChannel[2] = @Slot4.DP_4; __SlotChannel[3] = @Slot2.DP_4; __SlotChannel[4] = @Slot5.DP_4; __SlotChannel[5] = @Slot1.DP_4; __SlotChannel[6] = @Slot6.DP_4; __SlotChannel[7] = @Slot0.DP_4; __SlotChannel[8] = @Slot7.DP_4; __SlotChannel[9] = @Slot11.DP_4; __SlotChannel[10] = @Slot12.DP_4; __SlotChannel[11] = @Slot10.DP_4; __SlotChannel[12] = @Slot13.DP_4; __SlotChannel[13] = @Slot9.DP_4; __SlotChannel[14] = @Slot14.DP_4; __SlotChannel[15] = @Slot8.DP_4; __SlotChannel[16] = @Slot15.DP_4; __SlotChannel[17] = @Slot19.DP_4; __SlotChannel[18] = @Slot20.DP_4; __SlotChannel[19] = @Slot18.DP_4; __SlotChannel[20] = @Slot21.DP_4; __SlotChannel[21] = @Slot17.DP_4; __SlotChannel[22] = @Slot22.DP_4; __SlotChannel[23] = @Slot16.DP_4; __SlotChannel[24] = @Slot23.DP_4; __SlotChannel[25] = @Slot27.DP_4; __SlotChannel[26] = @Slot28.DP_4; __SlotChannel[27] = @Slot26.DP_4; __SlotChannel[28] = @Slot29.DP_4; __SlotChannel[29] = @Slot25.DP_4; __SlotChannel[30] = @Slot30.DP_4; __SlotChannel[31] = @Slot24.DP_4; __SlotChannel[32] = @Slot31.DP_4; }}
	__Pin { __Name = Src6   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_5; __SlotChannel[2] = @Slot4.DP_5; __SlotChannel[3] = @Slot2.DP_5; __SlotChannel[4] = @Slot5.DP_5; __SlotChannel[5] = @Slot1.DP_5; __SlotChannel[6] = @Slot6.DP_5; __SlotChannel[7] = @Slot0.DP_5; __SlotChannel[8] = @Slot7.DP_5; __SlotChannel[9] = @Slot11.DP_5; __SlotChannel[10] = @Slot12.DP_5; __SlotChannel[11] = @Slot10.DP_5; __SlotChannel[12] = @Slot13.DP_5; __SlotChannel[13] = @Slot9.DP_5; __SlotChannel[14] = @Slot14.DP_5; __SlotChannel[15] = @Slot8.DP_5; __SlotChannel[16] = @Slot15.DP_5; __SlotChannel[17] = @Slot19.DP_5; __SlotChannel[18] = @Slot20.DP_5; __SlotChannel[19] = @Slot18.DP_5; __SlotChannel[20] = @Slot21.DP_5; __SlotChannel[21] = @Slot17.DP_5; __SlotChannel[22] = @Slot22.DP_5; __SlotChannel[23] = @Slot16.DP_5; __SlotChannel[24] = @Slot23.DP_5; __SlotChannel[25] = @Slot27.DP_5; __SlotChannel[26] = @Slot28.DP_5; __SlotChannel[27] = @Slot26.DP_5; __SlotChannel[28] = @Slot29.DP_5; __SlotChannel[29] = @Slot25.DP_5; __SlotChannel[30] = @Slot30.DP_5; __SlotChannel[31] = @Slot24.DP_5; __SlotChannel[32] = @Slot31.DP_5; }}
	__Pin { __Name = Src7   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_6; __SlotChannel[2] = @Slot4.DP_6; __SlotChannel[3] = @Slot2.DP_6; __SlotChannel[4] = @Slot5.DP_6; __SlotChannel[5] = @Slot1.DP_6; __SlotChannel[6] = @Slot6.DP_6; __SlotChannel[7] = @Slot0.DP_6; __SlotChannel[8] = @Slot7.DP_6; __SlotChannel[9] = @Slot11.DP_6; __SlotChannel[10] = @Slot12.DP_6; __SlotChannel[11] = @Slot10.DP_6; __SlotChannel[12] = @Slot13.DP_6; __SlotChannel[13] = @Slot9.DP_6; __SlotChannel[14] = @Slot14.DP_6; __SlotChannel[15] = @Slot8.DP_6; __SlotChannel[16] = @Slot15.DP_6; __SlotChannel[17] = @Slot19.DP_6; __SlotChannel[18] = @Slot20.DP_6; __SlotChannel[19] = @Slot18.DP_6; __SlotChannel[20] = @Slot21.DP_6; __SlotChannel[21] = @Slot17.DP_6; __SlotChannel[22] = @Slot22.DP_6; __SlotChannel[23] = @Slot16.DP_6; __SlotChannel[24] = @Slot23.DP_6; __SlotChannel[25] = @Slot27.DP_6; __SlotChannel[26] = @Slot28.DP_6; __SlotChannel[27] = @Slot26.DP_6; __SlotChannel[28] = @Slot29.DP_6; __SlotChannel[29] = @Slot25.DP_6; __SlotChannel[30] = @Slot30.DP_6; __SlotChannel[31] = @Slot24.DP_6; __SlotChannel[32] = @Slot31.DP_6; }}
	__Pin { __Name = Src8   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_7; __SlotChannel[2] = @Slot4.DP_7; __SlotChannel[3] = @Slot2.DP_7; __SlotChannel[4] = @Slot5.DP_7; __SlotChannel[5] = @Slot1.DP_7; __SlotChannel[6] = @Slot6.DP_7; __SlotChannel[7] = @Slot0.DP_7; __SlotChannel[8] = @Slot7.DP_7; __SlotChannel[9] = @Slot11.DP_7; __SlotChannel[10] = @Slot12.DP_7; __SlotChannel[11] = @Slot10.DP_7; __SlotChannel[12] = @Slot13.DP_7; __SlotChannel[13] = @Slot9.DP_7; __SlotChannel[14] = @Slot14.DP_7; __SlotChannel[15] = @Slot8.DP_7; __SlotChannel[16] = @Slot15.DP_7; __SlotChannel[17] = @Slot19.DP_7; __SlotChannel[18] = @Slot20.DP_7; __SlotChannel[19] = @Slot18.DP_7; __SlotChannel[20] = @Slot21.DP_7; __SlotChannel[21] = @Slot17.DP_7; __SlotChannel[22] = @Slot22.DP_7; __SlotChannel[23] = @Slot16.DP_7; __SlotChannel[24] = @Slot23.DP_7; __SlotChannel[25] = @Slot27.DP_7; __SlotChannel[26] = @Slot28.DP_7; __SlotChannel[27] = @Slot26.DP_7; __SlotChannel[28] = @Slot29.DP_7; __SlotChannel[29] = @Slot25.DP_7; __SlotChannel[30] = @Slot30.DP_7; __SlotChannel[31] = @Slot24.DP_7; __SlotChannel[32] = @Slot31.DP_7; }}
	__Pin { __Name = Src9   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_16; __SlotChannel[2] = @Slot4.DP_16; __SlotChannel[3] = @Slot2.DP_16; __SlotChannel[4] = @Slot5.DP_16; __SlotChannel[5] = @Slot1.DP_16; __SlotChannel[6] = @Slot6.DP_16; __SlotChannel[7] = @Slot0.DP_16; __SlotChannel[8] = @Slot7.DP_16; __SlotChannel[9] = @Slot11.DP_16; __SlotChannel[10] = @Slot12.DP_16; __SlotChannel[11] = @Slot10.DP_16; __SlotChannel[12] = @Slot13.DP_16; __SlotChannel[13] = @Slot9.DP_16; __SlotChannel[14] = @Slot14.DP_16; __SlotChannel[15] = @Slot8.DP_16; __SlotChannel[16] = @Slot15.DP_16; __SlotChannel[17] = @Slot19.DP_16; __SlotChannel[18] = @Slot20.DP_16; __SlotChannel[19] = @Slot18.DP_16; __SlotChannel[20] = @Slot21.DP_16; __SlotChannel[21] = @Slot17.DP_16; __SlotChannel[22] = @Slot22.DP_16; __SlotChannel[23] = @Slot16.DP_16; __SlotChannel[24] = @Slot23.DP_16; __SlotChannel[25] = @Slot27.DP_16; __SlotChannel[26] = @Slot28.DP_16; __SlotChannel[27] = @Slot26.DP_16; __SlotChannel[28] = @Slot29.DP_16; __SlotChannel[29] = @Slot25.DP_16; __SlotChannel[30] = @Slot30.DP_16; __SlotChannel[31] = @Slot24.DP_16; __SlotChannel[32] = @Slot31.DP_16; }}
	__Pin { __Name = Src10  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_17; __SlotChannel[2] = @Slot4.DP_17; __SlotChannel[3] = @Slot2.DP_17; __SlotChannel[4] = @Slot5.DP_17; __SlotChannel[5] = @Slot1.DP_17; __SlotChannel[6] = @Slot6.DP_17; __SlotChannel[7] = @Slot0.DP_17; __SlotChannel[8] = @Slot7.DP_17; __SlotChannel[9] = @Slot11.DP_17; __SlotChannel[10] = @Slot12.DP_17; __SlotChannel[11] = @Slot10.DP_17; __SlotChannel[12] = @Slot13.DP_17; __SlotChannel[13] = @Slot9.DP_17; __SlotChannel[14] = @Slot14.DP_17; __SlotChannel[15] = @Slot8.DP_17; __SlotChannel[16] = @Slot15.DP_17; __SlotChannel[17] = @Slot19.DP_17; __SlotChannel[18] = @Slot20.DP_17; __SlotChannel[19] = @Slot18.DP_17; __SlotChannel[20] = @Slot21.DP_17; __SlotChannel[21] = @Slot17.DP_17; __SlotChannel[22] = @Slot22.DP_17; __SlotChannel[23] = @Slot16.DP_17; __SlotChannel[24] = @Slot23.DP_17; __SlotChannel[25] = @Slot27.DP_17; __SlotChannel[26] = @Slot28.DP_17; __SlotChannel[27] = @Slot26.DP_17; __SlotChannel[28] = @Slot29.DP_17; __SlotChannel[29] = @Slot25.DP_17; __SlotChannel[30] = @Slot30.DP_17; __SlotChannel[31] = @Slot24.DP_17; __SlotChannel[32] = @Slot31.DP_17; }}
	__Pin { __Name = Src11  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_18; __SlotChannel[2] = @Slot4.DP_18; __SlotChannel[3] = @Slot2.DP_18; __SlotChannel[4] = @Slot5.DP_18; __SlotChannel[5] = @Slot1.DP_18; __SlotChannel[6] = @Slot6.DP_18; __SlotChannel[7] = @Slot0.DP_18; __SlotChannel[8] = @Slot7.DP_18; __SlotChannel[9] = @Slot11.DP_18; __SlotChannel[10] = @Slot12.DP_18; __SlotChannel[11] = @Slot10.DP_18; __SlotChannel[12] = @Slot13.DP_18; __SlotChannel[13] = @Slot9.DP_18; __SlotChannel[14] = @Slot14.DP_18; __SlotChannel[15] = @Slot8.DP_18; __SlotChannel[16] = @Slot15.DP_18; __SlotChannel[17] = @Slot19.DP_18; __SlotChannel[18] = @Slot20.DP_18; __SlotChannel[19] = @Slot18.DP_18; __SlotChannel[20] = @Slot21.DP_18; __SlotChannel[21] = @Slot17.DP_18; __SlotChannel[22] = @Slot22.DP_18; __SlotChannel[23] = @Slot16.DP_18; __SlotChannel[24] = @Slot23.DP_18; __SlotChannel[25] = @Slot27.DP_18; __SlotChannel[26] = @Slot28.DP_18; __SlotChannel[27] = @Slot26.DP_18; __SlotChannel[28] = @Slot29.DP_18; __SlotChannel[29] = @Slot25.DP_18; __SlotChannel[30] = @Slot30.DP_18; __SlotChannel[31] = @Slot24.DP_18; __SlotChannel[32] = @Slot31.DP_18; }}
	__Pin { __Name = Src12  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_19; __SlotChannel[2] = @Slot4.DP_19; __SlotChannel[3] = @Slot2.DP_19; __SlotChannel[4] = @Slot5.DP_19; __SlotChannel[5] = @Slot1.DP_19; __SlotChannel[6] = @Slot6.DP_19; __SlotChannel[7] = @Slot0.DP_19; __SlotChannel[8] = @Slot7.DP_19; __SlotChannel[9] = @Slot11.DP_19; __SlotChannel[10] = @Slot12.DP_19; __SlotChannel[11] = @Slot10.DP_19; __SlotChannel[12] = @Slot13.DP_19; __SlotChannel[13] = @Slot9.DP_19; __SlotChannel[14] = @Slot14.DP_19; __SlotChannel[15] = @Slot8.DP_19; __SlotChannel[16] = @Slot15.DP_19; __SlotChannel[17] = @Slot19.DP_19; __SlotChannel[18] = @Slot20.DP_19; __SlotChannel[19] = @Slot18.DP_19; __SlotChannel[20] = @Slot21.DP_19; __SlotChannel[21] = @Slot17.DP_19; __SlotChannel[22] = @Slot22.DP_19; __SlotChannel[23] = @Slot16.DP_19; __SlotChannel[24] = @Slot23.DP_19; __SlotChannel[25] = @Slot27.DP_19; __SlotChannel[26] = @Slot28.DP_19; __SlotChannel[27] = @Slot26.DP_19; __SlotChannel[28] = @Slot29.DP_19; __SlotChannel[29] = @Slot25.DP_19; __SlotChannel[30] = @Slot30.DP_19; __SlotChannel[31] = @Slot24.DP_19; __SlotChannel[32] = @Slot31.DP_19; }}
	__Pin { __Name = Src13  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_20; __SlotChannel[2] = @Slot4.DP_20; __SlotChannel[3] = @Slot2.DP_20; __SlotChannel[4] = @Slot5.DP_20; __SlotChannel[5] = @Slot1.DP_20; __SlotChannel[6] = @Slot6.DP_20; __SlotChannel[7] = @Slot0.DP_20; __SlotChannel[8] = @Slot7.DP_20; __SlotChannel[9] = @Slot11.DP_20; __SlotChannel[10] = @Slot12.DP_20; __SlotChannel[11] = @Slot10.DP_20; __SlotChannel[12] = @Slot13.DP_20; __SlotChannel[13] = @Slot9.DP_20; __SlotChannel[14] = @Slot14.DP_20; __SlotChannel[15] = @Slot8.DP_20; __SlotChannel[16] = @Slot15.DP_20; __SlotChannel[17] = @Slot19.DP_20; __SlotChannel[18] = @Slot20.DP_20; __SlotChannel[19] = @Slot18.DP_20; __SlotChannel[20] = @Slot21.DP_20; __SlotChannel[21] = @Slot17.DP_20; __SlotChannel[22] = @Slot22.DP_20; __SlotChannel[23] = @Slot16.DP_20; __SlotChannel[24] = @Slot23.DP_20; __SlotChannel[25] = @Slot27.DP_20; __SlotChannel[26] = @Slot28.DP_20; __SlotChannel[27] = @Slot26.DP_20; __SlotChannel[28] = @Slot29.DP_20; __SlotChannel[29] = @Slot25.DP_20; __SlotChannel[30] = @Slot30.DP_20; __SlotChannel[31] = @Slot24.DP_20; __SlotChannel[32] = @Slot31.DP_20; }}
	__Pin { __Name = Src14  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_21; __SlotChannel[2] = @Slot4.DP_21; __SlotChannel[3] = @Slot2.DP_21; __SlotChannel[4] = @Slot5.DP_21; __SlotChannel[5] = @Slot1.DP_21; __SlotChannel[6] = @Slot6.DP_21; __SlotChannel[7] = @Slot0.DP_21; __SlotChannel[8] = @Slot7.DP_21; __SlotChannel[9] = @Slot11.DP_21; __SlotChannel[10] = @Slot12.DP_21; __SlotChannel[11] = @Slot10.DP_21; __SlotChannel[12] = @Slot13.DP_21; __SlotChannel[13] = @Slot9.DP_21; __SlotChannel[14] = @Slot14.DP_21; __SlotChannel[15] = @Slot8.DP_21; __SlotChannel[16] = @Slot15.DP_21; __SlotChannel[17] = @Slot19.DP_21; __SlotChannel[18] = @Slot20.DP_21; __SlotChannel[19] = @Slot18.DP_21; __SlotChannel[20] = @Slot21.DP_21; __SlotChannel[21] = @Slot17.DP_21; __SlotChannel[22] = @Slot22.DP_21; __SlotChannel[23] = @Slot16.DP_21; __SlotChannel[24] = @Slot23.DP_21; __SlotChannel[25] = @Slot27.DP_21; __SlotChannel[26] = @Slot28.DP_21; __SlotChannel[27] = @Slot26.DP_21; __SlotChannel[28] = @Slot29.DP_21; __SlotChannel[29] = @Slot25.DP_21; __SlotChannel[30] = @Slot30.DP_21; __SlotChannel[31] = @Slot24.DP_21; __SlotChannel[32] = @Slot31.DP_21; }}
	__Pin { __Name = Src15  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_22; __SlotChannel[2] = @Slot4.DP_22; __SlotChannel[3] = @Slot2.DP_22; __SlotChannel[4] = @Slot5.DP_22; __SlotChannel[5] = @Slot1.DP_22; __SlotChannel[6] = @Slot6.DP_22; __SlotChannel[7] = @Slot0.DP_22; __SlotChannel[8] = @Slot7.DP_22; __SlotChannel[9] = @Slot11.DP_22; __SlotChannel[10] = @Slot12.DP_22; __SlotChannel[11] = @Slot10.DP_22; __SlotChannel[12] = @Slot13.DP_22; __SlotChannel[13] = @Slot9.DP_22; __SlotChannel[14] = @Slot14.DP_22; __SlotChannel[15] = @Slot8.DP_22; __SlotChannel[16] = @Slot15.DP_22; __SlotChannel[17] = @Slot19.DP_22; __SlotChannel[18] = @Slot20.DP_22; __SlotChannel[19] = @Slot18.DP_22; __SlotChannel[20] = @Slot21.DP_22; __SlotChannel[21] = @Slot17.DP_22; __SlotChannel[22] = @Slot22.DP_22; __SlotChannel[23] = @Slot16.DP_22; __SlotChannel[24] = @Slot23.DP_22; __SlotChannel[25] = @Slot27.DP_22; __SlotChannel[26] = @Slot28.DP_22; __SlotChannel[27] = @Slot26.DP_22; __SlotChannel[28] = @Slot29.DP_22; __SlotChannel[29] = @Slot25.DP_22; __SlotChannel[30] = @Slot30.DP_22; __SlotChannel[31] = @Slot24.DP_22; __SlotChannel[32] = @Slot31.DP_22; }}
	__Pin { __Name = Src16  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_23; __SlotChannel[2] = @Slot4.DP_23; __SlotChannel[3] = @Slot2.DP_23; __SlotChannel[4] = @Slot5.DP_23; __SlotChannel[5] = @Slot1.DP_23; __SlotChannel[6] = @Slot6.DP_23; __SlotChannel[7] = @Slot0.DP_23; __SlotChannel[8] = @Slot7.DP_23; __SlotChannel[9] = @Slot11.DP_23; __SlotChannel[10] = @Slot12.DP_23; __SlotChannel[11] = @Slot10.DP_23; __SlotChannel[12] = @Slot13.DP_23; __SlotChannel[13] = @Slot9.DP_23; __SlotChannel[14] = @Slot14.DP_23; __SlotChannel[15] = @Slot8.DP_23; __SlotChannel[16] = @Slot15.DP_23; __SlotChannel[17] = @Slot19.DP_23; __SlotChannel[18] = @Slot20.DP_23; __SlotChannel[19] = @Slot18.DP_23; __SlotChannel[20] = @Slot21.DP_23; __SlotChannel[21] = @Slot17.DP_23; __SlotChannel[22] = @Slot22.DP_23; __SlotChannel[23] = @Slot16.DP_23; __SlotChannel[24] = @Slot23.DP_23; __SlotChannel[25] = @Slot27.DP_23; __SlotChannel[26] = @Slot28.DP_23; __SlotChannel[27] = @Slot26.DP_23; __SlotChannel[28] = @Slot29.DP_23; __SlotChannel[29] = @Slot25.DP_23; __SlotChannel[30] = @Slot30.DP_23; __SlotChannel[31] = @Slot24.DP_23; __SlotChannel[32] = @Slot31.DP_23; }}
	__Pin { __Name = Snk1   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_8; __SlotChannel[2] = @Slot4.DP_8; __SlotChannel[3] = @Slot2.DP_8; __SlotChannel[4] = @Slot5.DP_8; __SlotChannel[5] = @Slot1.DP_8; __SlotChannel[6] = @Slot6.DP_8; __SlotChannel[7] = @Slot0.DP_8; __SlotChannel[8] = @Slot7.DP_8; __SlotChannel[9] = @Slot11.DP_8; __SlotChannel[10] = @Slot12.DP_8; __SlotChannel[11] = @Slot10.DP_8; __SlotChannel[12] = @Slot13.DP_8; __SlotChannel[13] = @Slot9.DP_8; __SlotChannel[14] = @Slot14.DP_8; __SlotChannel[15] = @Slot8.DP_8; __SlotChannel[16] = @Slot15.DP_8; __SlotChannel[17] = @Slot19.DP_8; __SlotChannel[18] = @Slot20.DP_8; __SlotChannel[19] = @Slot18.DP_8; __SlotChannel[20] = @Slot21.DP_8; __SlotChannel[21] = @Slot17.DP_8; __SlotChannel[22] = @Slot22.DP_8; __SlotChannel[23] = @Slot16.DP_8; __SlotChannel[24] = @Slot23.DP_8; __SlotChannel[25] = @Slot27.DP_8; __SlotChannel[26] = @Slot28.DP_8; __SlotChannel[27] = @Slot26.DP_8; __SlotChannel[28] = @Slot29.DP_8; __SlotChannel[29] = @Slot25.DP_8; __SlotChannel[30] = @Slot30.DP_8; __SlotChannel[31] = @Slot24.DP_8; __SlotChannel[32] = @Slot31.DP_8; }}
	__Pin { __Name = Snk2   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_9; __SlotChannel[2] = @Slot4.DP_9; __SlotChannel[3] = @Slot2.DP_9; __SlotChannel[4] = @Slot5.DP_9; __SlotChannel[5] = @Slot1.DP_9; __SlotChannel[6] = @Slot6.DP_9; __SlotChannel[7] = @Slot0.DP_9; __SlotChannel[8] = @Slot7.DP_9; __SlotChannel[9] = @Slot11.DP_9; __SlotChannel[10] = @Slot12.DP_9; __SlotChannel[11] = @Slot10.DP_9; __SlotChannel[12] = @Slot13.DP_9; __SlotChannel[13] = @Slot9.DP_9; __SlotChannel[14] = @Slot14.DP_9; __SlotChannel[15] = @Slot8.DP_9; __SlotChannel[16] = @Slot15.DP_9; __SlotChannel[17] = @Slot19.DP_9; __SlotChannel[18] = @Slot20.DP_9; __SlotChannel[19] = @Slot18.DP_9; __SlotChannel[20] = @Slot21.DP_9; __SlotChannel[21] = @Slot17.DP_9; __SlotChannel[22] = @Slot22.DP_9; __SlotChannel[23] = @Slot16.DP_9; __SlotChannel[24] = @Slot23.DP_9; __SlotChannel[25] = @Slot27.DP_9; __SlotChannel[26] = @Slot28.DP_9; __SlotChannel[27] = @Slot26.DP_9; __SlotChannel[28] = @Slot29.DP_9; __SlotChannel[29] = @Slot25.DP_9; __SlotChannel[30] = @Slot30.DP_9; __SlotChannel[31] = @Slot24.DP_9; __SlotChannel[32] = @Slot31.DP_9; }}
	__Pin { __Name = Snk3   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_10; __SlotChannel[2] = @Slot4.DP_10; __SlotChannel[3] = @Slot2.DP_10; __SlotChannel[4] = @Slot5.DP_10; __SlotChannel[5] = @Slot1.DP_10; __SlotChannel[6] = @Slot6.DP_10; __SlotChannel[7] = @Slot0.DP_10; __SlotChannel[8] = @Slot7.DP_10; __SlotChannel[9] = @Slot11.DP_10; __SlotChannel[10] = @Slot12.DP_10; __SlotChannel[11] = @Slot10.DP_10; __SlotChannel[12] = @Slot13.DP_10; __SlotChannel[13] = @Slot9.DP_10; __SlotChannel[14] = @Slot14.DP_10; __SlotChannel[15] = @Slot8.DP_10; __SlotChannel[16] = @Slot15.DP_10; __SlotChannel[17] = @Slot19.DP_10; __SlotChannel[18] = @Slot20.DP_10; __SlotChannel[19] = @Slot18.DP_10; __SlotChannel[20] = @Slot21.DP_10; __SlotChannel[21] = @Slot17.DP_10; __SlotChannel[22] = @Slot22.DP_10; __SlotChannel[23] = @Slot16.DP_10; __SlotChannel[24] = @Slot23.DP_10; __SlotChannel[25] = @Slot27.DP_10; __SlotChannel[26] = @Slot28.DP_10; __SlotChannel[27] = @Slot26.DP_10; __SlotChannel[28] = @Slot29.DP_10; __SlotChannel[29] = @Slot25.DP_10; __SlotChannel[30] = @Slot30.DP_10; __SlotChannel[31] = @Slot24.DP_10; __SlotChannel[32] = @Slot31.DP_10; }}
	__Pin { __Name = Snk4   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_11; __SlotChannel[2] = @Slot4.DP_11; __SlotChannel[3] = @Slot2.DP_11; __SlotChannel[4] = @Slot5.DP_11; __SlotChannel[5] = @Slot1.DP_11; __SlotChannel[6] = @Slot6.DP_11; __SlotChannel[7] = @Slot0.DP_11; __SlotChannel[8] = @Slot7.DP_11; __SlotChannel[9] = @Slot11.DP_11; __SlotChannel[10] = @Slot12.DP_11; __SlotChannel[11] = @Slot10.DP_11; __SlotChannel[12] = @Slot13.DP_11; __SlotChannel[13] = @Slot9.DP_11; __SlotChannel[14] = @Slot14.DP_11; __SlotChannel[15] = @Slot8.DP_11; __SlotChannel[16] = @Slot15.DP_11; __SlotChannel[17] = @Slot19.DP_11; __SlotChannel[18] = @Slot20.DP_11; __SlotChannel[19] = @Slot18.DP_11; __SlotChannel[20] = @Slot21.DP_11; __SlotChannel[21] = @Slot17.DP_11; __SlotChannel[22] = @Slot22.DP_11; __SlotChannel[23] = @Slot16.DP_11; __SlotChannel[24] = @Slot23.DP_11; __SlotChannel[25] = @Slot27.DP_11; __SlotChannel[26] = @Slot28.DP_11; __SlotChannel[27] = @Slot26.DP_11; __SlotChannel[28] = @Slot29.DP_11; __SlotChannel[29] = @Slot25.DP_11; __SlotChannel[30] = @Slot30.DP_11; __SlotChannel[31] = @Slot24.DP_11; __SlotChannel[32] = @Slot31.DP_11; }}
	__Pin { __Name = Snk5   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_12; __SlotChannel[2] = @Slot4.DP_12; __SlotChannel[3] = @Slot2.DP_12; __SlotChannel[4] = @Slot5.DP_12; __SlotChannel[5] = @Slot1.DP_12; __SlotChannel[6] = @Slot6.DP_12; __SlotChannel[7] = @Slot0.DP_12; __SlotChannel[8] = @Slot7.DP_12; __SlotChannel[9] = @Slot11.DP_12; __SlotChannel[10] = @Slot12.DP_12; __SlotChannel[11] = @Slot10.DP_12; __SlotChannel[12] = @Slot13.DP_12; __SlotChannel[13] = @Slot9.DP_12; __SlotChannel[14] = @Slot14.DP_12; __SlotChannel[15] = @Slot8.DP_12; __SlotChannel[16] = @Slot15.DP_12; __SlotChannel[17] = @Slot19.DP_12; __SlotChannel[18] = @Slot20.DP_12; __SlotChannel[19] = @Slot18.DP_12; __SlotChannel[20] = @Slot21.DP_12; __SlotChannel[21] = @Slot17.DP_12; __SlotChannel[22] = @Slot22.DP_12; __SlotChannel[23] = @Slot16.DP_12; __SlotChannel[24] = @Slot23.DP_12; __SlotChannel[25] = @Slot27.DP_12; __SlotChannel[26] = @Slot28.DP_12; __SlotChannel[27] = @Slot26.DP_12; __SlotChannel[28] = @Slot29.DP_12; __SlotChannel[29] = @Slot25.DP_12; __SlotChannel[30] = @Slot30.DP_12; __SlotChannel[31] = @Slot24.DP_12; __SlotChannel[32] = @Slot31.DP_12; }}
	__Pin { __Name = Snk6   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_13; __SlotChannel[2] = @Slot4.DP_13; __SlotChannel[3] = @Slot2.DP_13; __SlotChannel[4] = @Slot5.DP_13; __SlotChannel[5] = @Slot1.DP_13; __SlotChannel[6] = @Slot6.DP_13; __SlotChannel[7] = @Slot0.DP_13; __SlotChannel[8] = @Slot7.DP_13; __SlotChannel[9] = @Slot11.DP_13; __SlotChannel[10] = @Slot12.DP_13; __SlotChannel[11] = @Slot10.DP_13; __SlotChannel[12] = @Slot13.DP_13; __SlotChannel[13] = @Slot9.DP_13; __SlotChannel[14] = @Slot14.DP_13; __SlotChannel[15] = @Slot8.DP_13; __SlotChannel[16] = @Slot15.DP_13; __SlotChannel[17] = @Slot19.DP_13; __SlotChannel[18] = @Slot20.DP_13; __SlotChannel[19] = @Slot18.DP_13; __SlotChannel[20] = @Slot21.DP_13; __SlotChannel[21] = @Slot17.DP_13; __SlotChannel[22] = @Slot22.DP_13; __SlotChannel[23] = @Slot16.DP_13; __SlotChannel[24] = @Slot23.DP_13; __SlotChannel[25] = @Slot27.DP_13; __SlotChannel[26] = @Slot28.DP_13; __SlotChannel[27] = @Slot26.DP_13; __SlotChannel[28] = @Slot29.DP_13; __SlotChannel[29] = @Slot25.DP_13; __SlotChannel[30] = @Slot30.DP_13; __SlotChannel[31] = @Slot24.DP_13; __SlotChannel[32] = @Slot31.DP_13; }}
	__Pin { __Name = Snk7   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_14; __SlotChannel[2] = @Slot4.DP_14; __SlotChannel[3] = @Slot2.DP_14; __SlotChannel[4] = @Slot5.DP_14; __SlotChannel[5] = @Slot1.DP_14; __SlotChannel[6] = @Slot6.DP_14; __SlotChannel[7] = @Slot0.DP_14; __SlotChannel[8] = @Slot7.DP_14; __SlotChannel[9] = @Slot11.DP_14; __SlotChannel[10] = @Slot12.DP_14; __SlotChannel[11] = @Slot10.DP_14; __SlotChannel[12] = @Slot13.DP_14; __SlotChannel[13] = @Slot9.DP_14; __SlotChannel[14] = @Slot14.DP_14; __SlotChannel[15] = @Slot8.DP_14; __SlotChannel[16] = @Slot15.DP_14; __SlotChannel[17] = @Slot19.DP_14; __SlotChannel[18] = @Slot20.DP_14; __SlotChannel[19] = @Slot18.DP_14; __SlotChannel[20] = @Slot21.DP_14; __SlotChannel[21] = @Slot17.DP_14; __SlotChannel[22] = @Slot22.DP_14; __SlotChannel[23] = @Slot16.DP_14; __SlotChannel[24] = @Slot23.DP_14; __SlotChannel[25] = @Slot27.DP_14; __SlotChannel[26] = @Slot28.DP_14; __SlotChannel[27] = @Slot26.DP_14; __SlotChannel[28] = @Slot29.DP_14; __SlotChannel[29] = @Slot25.DP_14; __SlotChannel[30] = @Slot30.DP_14; __SlotChannel[31] = @Slot24.DP_14; __SlotChannel[32] = @Slot31.DP_14; }}
	__Pin { __Name = Snk8   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_15; __SlotChannel[2] = @Slot4.DP_15; __SlotChannel[3] = @Slot2.DP_15; __SlotChannel[4] = @Slot5.DP_15; __SlotChannel[5] = @Slot1.DP_15; __SlotChannel[6] = @Slot6.DP_15; __SlotChannel[7] = @Slot0.DP_15; __SlotChannel[8] = @Slot7.DP_15; __SlotChannel[9] = @Slot11.DP_15; __SlotChannel[10] = @Slot12.DP_15; __SlotChannel[11] = @Slot10.DP_15; __SlotChannel[12] = @Slot13.DP_15; __SlotChannel[13] = @Slot9.DP_15; __SlotChannel[14] = @Slot14.DP_15; __SlotChannel[15] = @Slot8.DP_15; __SlotChannel[16] = @Slot15.DP_15; __SlotChannel[17] = @Slot19.DP_15; __SlotChannel[18] = @Slot20.DP_15; __SlotChannel[19] = @Slot18.DP_15; __SlotChannel[20] = @Slot21.DP_15; __SlotChannel[21] = @Slot17.DP_15; __SlotChannel[22] = @Slot22.DP_15; __SlotChannel[23] = @Slot16.DP_15; __SlotChannel[24] = @Slot23.DP_15; __SlotChannel[25] = @Slot27.DP_15; __SlotChannel[26] = @Slot28.DP_15; __SlotChannel[27] = @Slot26.DP_15; __SlotChannel[28] = @Slot29.DP_15; __SlotChannel[29] = @Slot25.DP_15; __SlotChannel[30] = @Slot30.DP_15; __SlotChannel[31] = @Slot24.DP_15; __SlotChannel[32] = @Slot31.DP_15; }}
	__Pin { __Name = Snk9   ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_24; __SlotChannel[2] = @Slot4.DP_24; __SlotChannel[3] = @Slot2.DP_24; __SlotChannel[4] = @Slot5.DP_24; __SlotChannel[5] = @Slot1.DP_24; __SlotChannel[6] = @Slot6.DP_24; __SlotChannel[7] = @Slot0.DP_24; __SlotChannel[8] = @Slot7.DP_24; __SlotChannel[9] = @Slot11.DP_24; __SlotChannel[10] = @Slot12.DP_24; __SlotChannel[11] = @Slot10.DP_24; __SlotChannel[12] = @Slot13.DP_24; __SlotChannel[13] = @Slot9.DP_24; __SlotChannel[14] = @Slot14.DP_24; __SlotChannel[15] = @Slot8.DP_24; __SlotChannel[16] = @Slot15.DP_24; __SlotChannel[17] = @Slot19.DP_24; __SlotChannel[18] = @Slot20.DP_24; __SlotChannel[19] = @Slot18.DP_24; __SlotChannel[20] = @Slot21.DP_24; __SlotChannel[21] = @Slot17.DP_24; __SlotChannel[22] = @Slot22.DP_24; __SlotChannel[23] = @Slot16.DP_24; __SlotChannel[24] = @Slot23.DP_24; __SlotChannel[25] = @Slot27.DP_24; __SlotChannel[26] = @Slot28.DP_24; __SlotChannel[27] = @Slot26.DP_24; __SlotChannel[28] = @Slot29.DP_24; __SlotChannel[29] = @Slot25.DP_24; __SlotChannel[30] = @Slot30.DP_24; __SlotChannel[31] = @Slot24.DP_24; __SlotChannel[32] = @Slot31.DP_24; }}
	__Pin { __Name = Snk10  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_25; __SlotChannel[2] = @Slot4.DP_25; __SlotChannel[3] = @Slot2.DP_25; __SlotChannel[4] = @Slot5.DP_25; __SlotChannel[5] = @Slot1.DP_25; __SlotChannel[6] = @Slot6.DP_25; __SlotChannel[7] = @Slot0.DP_25; __SlotChannel[8] = @Slot7.DP_25; __SlotChannel[9] = @Slot11.DP_25; __SlotChannel[10] = @Slot12.DP_25; __SlotChannel[11] = @Slot10.DP_25; __SlotChannel[12] = @Slot13.DP_25; __SlotChannel[13] = @Slot9.DP_25; __SlotChannel[14] = @Slot14.DP_25; __SlotChannel[15] = @Slot8.DP_25; __SlotChannel[16] = @Slot15.DP_25; __SlotChannel[17] = @Slot19.DP_25; __SlotChannel[18] = @Slot20.DP_25; __SlotChannel[19] = @Slot18.DP_25; __SlotChannel[20] = @Slot21.DP_25; __SlotChannel[21] = @Slot17.DP_25; __SlotChannel[22] = @Slot22.DP_25; __SlotChannel[23] = @Slot16.DP_25; __SlotChannel[24] = @Slot23.DP_25; __SlotChannel[25] = @Slot27.DP_25; __SlotChannel[26] = @Slot28.DP_25; __SlotChannel[27] = @Slot26.DP_25; __SlotChannel[28] = @Slot29.DP_25; __SlotChannel[29] = @Slot25.DP_25; __SlotChannel[30] = @Slot30.DP_25; __SlotChannel[31] = @Slot24.DP_25; __SlotChannel[32] = @Slot31.DP_25; }}
	__Pin { __Name = Snk11  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_26; __SlotChannel[2] = @Slot4.DP_26; __SlotChannel[3] = @Slot2.DP_26; __SlotChannel[4] = @Slot5.DP_26; __SlotChannel[5] = @Slot1.DP_26; __SlotChannel[6] = @Slot6.DP_26; __SlotChannel[7] = @Slot0.DP_26; __SlotChannel[8] = @Slot7.DP_26; __SlotChannel[9] = @Slot11.DP_26; __SlotChannel[10] = @Slot12.DP_26; __SlotChannel[11] = @Slot10.DP_26; __SlotChannel[12] = @Slot13.DP_26; __SlotChannel[13] = @Slot9.DP_26; __SlotChannel[14] = @Slot14.DP_26; __SlotChannel[15] = @Slot8.DP_26; __SlotChannel[16] = @Slot15.DP_26; __SlotChannel[17] = @Slot19.DP_26; __SlotChannel[18] = @Slot20.DP_26; __SlotChannel[19] = @Slot18.DP_26; __SlotChannel[20] = @Slot21.DP_26; __SlotChannel[21] = @Slot17.DP_26; __SlotChannel[22] = @Slot22.DP_26; __SlotChannel[23] = @Slot16.DP_26; __SlotChannel[24] = @Slot23.DP_26; __SlotChannel[25] = @Slot27.DP_26; __SlotChannel[26] = @Slot28.DP_26; __SlotChannel[27] = @Slot26.DP_26; __SlotChannel[28] = @Slot29.DP_26; __SlotChannel[29] = @Slot25.DP_26; __SlotChannel[30] = @Slot30.DP_26; __SlotChannel[31] = @Slot24.DP_26; __SlotChannel[32] = @Slot31.DP_26; }}
	__Pin { __Name = Snk12  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_27; __SlotChannel[2] = @Slot4.DP_27; __SlotChannel[3] = @Slot2.DP_27; __SlotChannel[4] = @Slot5.DP_27; __SlotChannel[5] = @Slot1.DP_27; __SlotChannel[6] = @Slot6.DP_27; __SlotChannel[7] = @Slot0.DP_27; __SlotChannel[8] = @Slot7.DP_27; __SlotChannel[9] = @Slot11.DP_27; __SlotChannel[10] = @Slot12.DP_27; __SlotChannel[11] = @Slot10.DP_27; __SlotChannel[12] = @Slot13.DP_27; __SlotChannel[13] = @Slot9.DP_27; __SlotChannel[14] = @Slot14.DP_27; __SlotChannel[15] = @Slot8.DP_27; __SlotChannel[16] = @Slot15.DP_27; __SlotChannel[17] = @Slot19.DP_27; __SlotChannel[18] = @Slot20.DP_27; __SlotChannel[19] = @Slot18.DP_27; __SlotChannel[20] = @Slot21.DP_27; __SlotChannel[21] = @Slot17.DP_27; __SlotChannel[22] = @Slot22.DP_27; __SlotChannel[23] = @Slot16.DP_27; __SlotChannel[24] = @Slot23.DP_27; __SlotChannel[25] = @Slot27.DP_27; __SlotChannel[26] = @Slot28.DP_27; __SlotChannel[27] = @Slot26.DP_27; __SlotChannel[28] = @Slot29.DP_27; __SlotChannel[29] = @Slot25.DP_27; __SlotChannel[30] = @Slot30.DP_27; __SlotChannel[31] = @Slot24.DP_27; __SlotChannel[32] = @Slot31.DP_27; }}
	__Pin { __Name = Snk13  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_28; __SlotChannel[2] = @Slot4.DP_28; __SlotChannel[3] = @Slot2.DP_28; __SlotChannel[4] = @Slot5.DP_28; __SlotChannel[5] = @Slot1.DP_28; __SlotChannel[6] = @Slot6.DP_28; __SlotChannel[7] = @Slot0.DP_28; __SlotChannel[8] = @Slot7.DP_28; __SlotChannel[9] = @Slot11.DP_28; __SlotChannel[10] = @Slot12.DP_28; __SlotChannel[11] = @Slot10.DP_28; __SlotChannel[12] = @Slot13.DP_28; __SlotChannel[13] = @Slot9.DP_28; __SlotChannel[14] = @Slot14.DP_28; __SlotChannel[15] = @Slot8.DP_28; __SlotChannel[16] = @Slot15.DP_28; __SlotChannel[17] = @Slot19.DP_28; __SlotChannel[18] = @Slot20.DP_28; __SlotChannel[19] = @Slot18.DP_28; __SlotChannel[20] = @Slot21.DP_28; __SlotChannel[21] = @Slot17.DP_28; __SlotChannel[22] = @Slot22.DP_28; __SlotChannel[23] = @Slot16.DP_28; __SlotChannel[24] = @Slot23.DP_28; __SlotChannel[25] = @Slot27.DP_28; __SlotChannel[26] = @Slot28.DP_28; __SlotChannel[27] = @Slot26.DP_28; __SlotChannel[28] = @Slot29.DP_28; __SlotChannel[29] = @Slot25.DP_28; __SlotChannel[30] = @Slot30.DP_28; __SlotChannel[31] = @Slot24.DP_28; __SlotChannel[32] = @Slot31.DP_28; }}
	__Pin { __Name = Snk14  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_29; __SlotChannel[2] = @Slot4.DP_29; __SlotChannel[3] = @Slot2.DP_29; __SlotChannel[4] = @Slot5.DP_29; __SlotChannel[5] = @Slot1.DP_29; __SlotChannel[6] = @Slot6.DP_29; __SlotChannel[7] = @Slot0.DP_29; __SlotChannel[8] = @Slot7.DP_29; __SlotChannel[9] = @Slot11.DP_29; __SlotChannel[10] = @Slot12.DP_29; __SlotChannel[11] = @Slot10.DP_29; __SlotChannel[12] = @Slot13.DP_29; __SlotChannel[13] = @Slot9.DP_29; __SlotChannel[14] = @Slot14.DP_29; __SlotChannel[15] = @Slot8.DP_29; __SlotChannel[16] = @Slot15.DP_29; __SlotChannel[17] = @Slot19.DP_29; __SlotChannel[18] = @Slot20.DP_29; __SlotChannel[19] = @Slot18.DP_29; __SlotChannel[20] = @Slot21.DP_29; __SlotChannel[21] = @Slot17.DP_29; __SlotChannel[22] = @Slot22.DP_29; __SlotChannel[23] = @Slot16.DP_29; __SlotChannel[24] = @Slot23.DP_29; __SlotChannel[25] = @Slot27.DP_29; __SlotChannel[26] = @Slot28.DP_29; __SlotChannel[27] = @Slot26.DP_29; __SlotChannel[28] = @Slot29.DP_29; __SlotChannel[29] = @Slot25.DP_29; __SlotChannel[30] = @Slot30.DP_29; __SlotChannel[31] = @Slot24.DP_29; __SlotChannel[32] = @Slot31.DP_29; }}
	__Pin { __Name = Snk15  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_30; __SlotChannel[2] = @Slot4.DP_30; __SlotChannel[3] = @Slot2.DP_30; __SlotChannel[4] = @Slot5.DP_30; __SlotChannel[5] = @Slot1.DP_30; __SlotChannel[6] = @Slot6.DP_30; __SlotChannel[7] = @Slot0.DP_30; __SlotChannel[8] = @Slot7.DP_30; __SlotChannel[9] = @Slot11.DP_30; __SlotChannel[10] = @Slot12.DP_30; __SlotChannel[11] = @Slot10.DP_30; __SlotChannel[12] = @Slot13.DP_30; __SlotChannel[13] = @Slot9.DP_30; __SlotChannel[14] = @Slot14.DP_30; __SlotChannel[15] = @Slot8.DP_30; __SlotChannel[16] = @Slot15.DP_30; __SlotChannel[17] = @Slot19.DP_30; __SlotChannel[18] = @Slot20.DP_30; __SlotChannel[19] = @Slot18.DP_30; __SlotChannel[20] = @Slot21.DP_30; __SlotChannel[21] = @Slot17.DP_30; __SlotChannel[22] = @Slot22.DP_30; __SlotChannel[23] = @Slot16.DP_30; __SlotChannel[24] = @Slot23.DP_30; __SlotChannel[25] = @Slot27.DP_30; __SlotChannel[26] = @Slot28.DP_30; __SlotChannel[27] = @Slot26.DP_30; __SlotChannel[28] = @Slot29.DP_30; __SlotChannel[29] = @Slot25.DP_30; __SlotChannel[30] = @Slot30.DP_30; __SlotChannel[31] = @Slot24.DP_30; __SlotChannel[32] = @Slot31.DP_30; }}
	__Pin { __Name = Snk16  ; __XCoord = (480,0); __Shape = 16; __PinType = my_pt; __Connection[0] { __Instrument { "FX2" }; __SlotChannel[1] = @Slot3.DP_31; __SlotChannel[2] = @Slot4.DP_31; __SlotChannel[3] = @Slot2.DP_31; __SlotChannel[4] = @Slot5.DP_31; __SlotChannel[5] = @Slot1.DP_31; __SlotChannel[6] = @Slot6.DP_31; __SlotChannel[7] = @Slot0.DP_31; __SlotChannel[8] = @Slot7.DP_31; __SlotChannel[9] = @Slot11.DP_31; __SlotChannel[10] = @Slot12.DP_31; __SlotChannel[11] = @Slot10.DP_31; __SlotChannel[12] = @Slot13.DP_31; __SlotChannel[13] = @Slot9.DP_31; __SlotChannel[14] = @Slot14.DP_31; __SlotChannel[15] = @Slot8.DP_31; __SlotChannel[16] = @Slot15.DP_31; __SlotChannel[17] = @Slot19.DP_31; __SlotChannel[18] = @Slot20.DP_31; __SlotChannel[19] = @Slot18.DP_31; __SlotChannel[20] = @Slot21.DP_31; __SlotChannel[21] = @Slot17.DP_31; __SlotChannel[22] = @Slot22.DP_31; __SlotChannel[23] = @Slot16.DP_31; __SlotChannel[24] = @Slot23.DP_31; __SlotChannel[25] = @Slot27.DP_31; __SlotChannel[26] = @Slot28.DP_31; __SlotChannel[27] = @Slot26.DP_31; __SlotChannel[28] = @Slot29.DP_31; __SlotChannel[29] = @Slot25.DP_31; __SlotChannel[30] = @Slot30.DP_31; __SlotChannel[31] = @Slot24.DP_31; __SlotChannel[32] = @Slot31.DP_31; }}
	__MaxSite = 32;
	__SyncToConfig = __True;
}
__PinGroup PG_MaxSites_1Pin {
  __Group = __Expression { __String = "Src1"; }
}
__PinGroup PG_MaxSites_1Pin_Plus {
  __Group = __Expression { __String = "Src1+Snk1"; }
}
__PinGroup PG_MaxSites_2Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2"; }
}
__PinGroup PG_MaxSites_4Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4"; }
}
__PinGroup PG_MaxSites_8Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4+Src5+Snk5+Src6+Snk6+Src7+Snk7+Src8+Snk8"; }
}
__PinGroup PG_MaxSites_16Pins_Plus {
  __Group = __Expression { __String = "Src1+Snk1+Src2+Snk2+Src3+Snk3+Src4+Snk4+Src5+Snk5+Src6+Snk6+Src7+Snk7+Src8+Snk8+Src9+Snk9+Src10+Snk10+Src11+Snk11+Src12+Snk12+Src13+Snk13+Src14+Snk14+Src15+Snk15+Src16+Snk16"; }
}
__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
}


