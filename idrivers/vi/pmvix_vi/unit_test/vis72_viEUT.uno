Unison:SyntaxRevision1909.12;

__PinType my_pt {
    __Type = VIPin;
}

__PinType my_gang_by2_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "2A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_gang_by4_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "4A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_gang_by8_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "8A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_gang_by16_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "16A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}

__PinType my_pt_q1_inv_voltage {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "1A"; }
        PinVoltage = __Expression { __String = "21.0V"; }
    }
}
__PinType my_pt_q1_fv2_inv_current {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.401A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fv2_g16 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.400A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fv2_g8 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.200A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fv2_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.100A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fv2_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.050A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fv2_g1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.025A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fv2_g1_1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.025A"; }
        PinVoltage = __Expression { __String = "6.0V"; }
    }
}
__PinType my_pt_q1_fv2_g1_2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.025A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q1_fv1_inv_current {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "8.01A"; }
        PinVoltage = __Expression { __String = "6.0V"; }
    }
}
__PinType my_pt_q1_fv1_g16 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "8.0A"; }
        PinVoltage = __Expression { __String = "6.0V"; }
    }
}
__PinType my_pt_q1_fv1_g8 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "4.0A"; }
        PinVoltage = __Expression { __String = "6.0V"; }
    }
}
__PinType my_pt_q1_fv1_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "2.0A"; }
        PinVoltage = __Expression { __String = "6.0V"; }
    }
}
__PinType my_pt_q1_fv1_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "1.0A"; }
        PinVoltage = __Expression { __String = "6.0V"; }
    }
}
__PinType my_pt_q1_fv1_g1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.5A"; }
        PinVoltage = __Expression { __String = "6.0V"; }
    }
}
__PinType my_pt_q1_fv1_g1_1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "0.5A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q1_fv0_inv_current {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "16.01A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q1_fv0_g16 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "16.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q1_fv0_g8 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "8.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q1_fv0_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "4.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q1_fv0_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "2.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q1_fv0_g1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "1.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q1_fvx_g16 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "16.0A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fvx_g8 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "8.0A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fvx_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "4.0A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fvx_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "2.0A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q1_fvx_g1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "1.0A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}

__PinType my_pt_q2_inv_voltage {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-2.501V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.801A"; }
    }
}
__PinType my_pt_q2_inv_current {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.801A"; }
    }
}
__PinType my_pt_q2_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.800A"; }
    }
}
__PinType my_pt_q2_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.400A"; }
    }
}
__PinType my_pt_q2_g1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.200A"; }
    }
}


__PinType my_pt_q3_inv_voltage {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.601A"; }
        PinVoltage = __Expression { __String = "-2.501V"; }
    }
}
__PinType my_pt_q3_fv1_inv_current {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.601A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
}
__PinType my_pt_q3_fv1_g16 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.600A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
}
__PinType my_pt_q3_fv1_g8 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.800A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
}
__PinType my_pt_q3_fv1_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.400A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
}
__PinType my_pt_q3_fv1_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.200A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
}
__PinType my_pt_q3_fv1_g1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.100A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
}
__PinType my_pt_q13_fv0_g16 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.600A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q13_fv0_inv_current {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.601A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q13_fv0_inv_current1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-4.01A"; }
        PinVoltage = __Expression { __String = "-2.51V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "16.01A"; }
        PinVoltage = __Expression { __String = "20.01V"; }
    }
}
__PinType my_pt_q13_fv0_inv_current2 {
    __Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-1.01A"; }
        PinVoltage = __Expression { __String = "-2.51V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.01A"; }
        PinVoltage = __Expression { __String = "20.01V"; }
    }
}
__PinType my_pt_q13_fv0_inv_current3 {
    __Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-1.600A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q13_fv2_g16 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.400A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.025A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}
__PinType my_pt_q13_fv2_inv_current {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.401A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "0.025A"; }
        PinVoltage = __Expression { __String = "20.0V"; }
    }
}

__PinType my_pt_q4_inv_voltage {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.500A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.001V"; }
    }
}
__PinType my_pt_q4_fi0_inv_current {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-4.001A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q4_fi0_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-4.000A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q4_fi0_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-2.000A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q4_fi0_g1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.000A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q4_fix_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-4.000A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}
__PinType my_pt_q4_fix_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-2.000A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}
__PinType my_pt_q4_fix_g1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-1.000A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}

__PinType my_pt_q4_fi1_inv_current {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.801A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}
__PinType my_pt_q4_fi1_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.800A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}
__PinType my_pt_q4_fi1_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.400A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}
__PinType my_pt_q4_fi1_g1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.200A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "8.0V"; }
    }
}
__PinType my_pt_q4_fi1_g1_1 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.200A"; }
    }
    Max {
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_test_gang_by1_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "1A"; }
        PinVoltage = __Expression { __String = "20V"; }
    }
}
__PinType my_test_gang_by2_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "2A"; }
        PinVoltage = __Expression { __String = "20V"; }
    }
}
__PinType my_test_gang_by4_pt {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Max {
        PinCurrent = __Expression { __String = "4A"; }
        PinVoltage = __Expression { __String = "20V"; }
    }
}
__PinType my_pt_q13_fv0_g8 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.800A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q13_fv0_g4 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.400A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q13_fv0_g2 {
    __Type = VIPin;
    __ControlFlags EnableGanging = __True;
    Min {
        PinCurrent = __Expression { __String = "-0.200A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
    Max {
        PinCurrent = __Expression { __String = "1.0A"; }
        PinVoltage = __Expression { __String = "2.5V"; }
    }
}
__PinType my_pt_q13_fv0_g0 {
    __Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-0.026A"; }
    }
}
__PinType my_pt_q3_fv1_g0 {
    __Type = VIPin;
    Min {
        PinCurrent = __Expression { __String = "-0.080A"; }
        PinVoltage = __Expression { __String = "-2.5V"; }
    }
}
__PinType my_res_pt {
    __Type = ResourcePin;
}

__AdapterBoard my_lb {
    __Pin { __Name = pin1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_45; __SlotChannel[2] = Slot7.VI_51; }
    }
    __Pin { __Name = pin2; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_46; __SlotChannel[2] = Slot7.VI_52; }
    }
    __Pin { __Name = pin1share; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_45; __SlotChannel[2] = Slot1.VI_46; }
    }
    __Pin { __Name = pin2share; __XCoord = (100,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_51; __SlotChannel[2] = Slot1.VI_52; }
    }
    __Pin { __Name = pin3; __XCoord = (200,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_47; __SlotChannel[2] = Slot1.VI_53; }
    }
    __Pin { __Name = pin4; __XCoord = (300,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_48; __SlotChannel[2] = Slot1.VI_54; }
    }
    __Pin { __Name = pin5; __XCoord = (400,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_49; __SlotChannel[2] = Slot1.VI_55; }
    }
    __Pin { __Name = pin6; __XCoord = (500,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_50; __SlotChannel[2] = Slot1.VI_56; }
    }
    __Pin { __Name = pin7; __XCoord = (600,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_65; __SlotChannel[2] = Slot4.VI_66; }
    }
    __Pin { __Name = pin8; __XCoord = (700,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_69; __SlotChannel[2] = Slot4.VI_70; }
    }
    __Pin { __Name = pin9; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_41; __SlotChannel[2] = Slot7.VI_43; }
    }
    __Pin { __Name = pin10; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by2_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_43; __SlotChannel[2] = Slot4.VI_45; }
    }
//The next pin is not valid because this uses the slaves of pin9
//(because it is type my_test_gang_by1_pt it is requested after pin9)
    __Pin { __Name = pin9slaveShareInvalid; __XCoord = (0,0); __Shape = 16; __PinType = my_test_gang_by1_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_42; __SlotChannel[2] = Slot1.VI_44; }
    }
//The next pin is valid because this pin uses the masters of pin9
//(because it is type my_test_gang_by1_pt it is requested after pin9)
    __Pin { __Name = pin9masterShareValid; __XCoord = (0,0); __Shape = 16; __PinType = my_test_gang_by1_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_41; __SlotChannel[2] = Slot1.VI_43; }
    }
//The next pin is valid because this pin uses the masters of pin10
//(because it is type my_pt it is requested before pin10, and may not cause a failure when requesting pin10)
    __Pin { __Name = pin10masterShareValid; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_43; __SlotChannel[2] = Slot4.VI_45; }
    }
    __Pin { __Name = pin11; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by4_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_17; __SlotChannel[2] = Slot7.VI_21; }
    }
    __Pin { __Name = pin12; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by4_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_17; __SlotChannel[2] = Slot4.VI_21; }
    }
    __Pin { __Name = pin13; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by8_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_57; __SlotChannel[2] = Slot7.VI_65; }
    }
    __Pin { __Name = pin14; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by16_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_1; __SlotChannel[2] = Slot1.VI_25; }
    }
    __Pin { __Name = pin13dupe; __XCoord = (0,0); __Shape = 16; __PinType = my_gang_by8_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot1.VI_57; __SlotChannel[2] = Slot1.VI_65; }
    }
    __Pin { __Name = pin_q1_fv2_g16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv2_g16; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_1; }
    }
    __Pin { __Name = pin_q1_fv2_g8; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv2_g8; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_17; }
    }
    __Pin { __Name = pin_q1_fv2_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv2_g4; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_25; }
    }
    __Pin { __Name = pin_q1_fv2_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv2_g2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_29; }
    }
    __Pin { __Name = pin_q1_fv2_g1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv2_g1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_31; }
    }
    __Pin { __Name = pin_q1_fv2_g1_1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv2_g1_1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_61; }
    }
    __Pin { __Name = pin_q1_fv2_g1_2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv2_g1_2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_62; }
    }
    __Pin { __Name = pin_q1_fv2_inv_current; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv2_inv_current; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_32; }
    }
    __Pin { __Name = pin_q1_inv_voltage; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_inv_voltage; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_53; }
    }
    __Pin { __Name = pin_q1_fv1_g16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv1_g16; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_49; }
    }
    __Pin { __Name = pin_q1_fv1_g8; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv1_g8; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_33; }
    }
    __Pin { __Name = pin_q1_fv1_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv1_g4; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_41; }
    }
    __Pin { __Name = pin_q1_fv1_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv1_g2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_45; }
    }
    __Pin { __Name = pin_q1_fv1_g1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv1_g1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_47; }
    }
    __Pin { __Name = pin_q1_fv1_g1_1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv1_g1_1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_63; }
    }
    __Pin { __Name = pin_q1_fv1_inv_current; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv1_inv_current; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot5.VI_25; }
    }
    __Pin { __Name = pin_q1_fv0_g16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv0_g16; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_1; __SlotChannel[2] = Slot5.VI_1; }
    }
    __Pin { __Name = pin_q1_fv0_g8; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv0_g8; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_17; }
    }
    __Pin { __Name = pin_q1_fv0_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv0_g4; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_65; }
    }
    __Pin { __Name = pin_q1_fv0_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv0_g2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_69; }
    }
    __Pin { __Name = pin_q1_fv0_g1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv0_g1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_71; }
    }
    __Pin { __Name = pin_q1_fvx_g16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fvx_g16; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot8.VI_1; }
    }
    __Pin { __Name = pin_q1_fvx_g8; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fvx_g8; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot7.VI_57; }
    }
    __Pin { __Name = pin_q1_fvx_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fvx_g4; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot7.VI_17; }
    }
    __Pin { __Name = pin_q1_fvx_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fvx_g2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot7.VI_41; }
    }
    __Pin { __Name = pin_q1_fvx_g1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fvx_g1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot7.VI_47; }
    }
    __Pin { __Name = pin_q1_fv0_inv_current; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q1_fv0_inv_current; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot2.VI_72; }
    }
    __Pin { __Name = pin_q2_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q2_g4; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_49; __SlotChannel[2] = Slot5.VI_49; }
    }
    __Pin { __Name = pin_q2_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q2_g2; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_59; __SlotChannel[2] = Slot5.VI_59; }
    }
    __Pin { __Name = pin_q2_g1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q2_g1; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_51; __SlotChannel[2] = Slot4.VI_67; }
    }
    __Pin { __Name = pin_q2_inv_current; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q2_inv_current; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_52; }
    }
    __Pin { __Name = pin_q2_inv_voltage; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q2_inv_voltage; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_54; }
    }
    __Pin { __Name = pin_q3_fv1_g16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q3_fv1_g16; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_25; }
    }
    __Pin { __Name = pin_q3_fv1_g8; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q3_fv1_g8; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_41; }
    }
    __Pin { __Name = pin_q3_fv1_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q3_fv1_g4; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_65; }
    }
    __Pin { __Name = pin_q3_fv1_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q3_fv1_g2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_69; }
    }
    __Pin { __Name = pin_q3_fv1_g1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q3_fv1_g1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_71; }
    }
    __Pin { __Name = pin_q3_fv1_inv_current; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q3_fv1_inv_current; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_72; }
    }
    __Pin { __Name = pin_q3_inv_voltage; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q3_inv_voltage; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_55; }
    }
    __Pin { __Name = pin_q13_fv2_g16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv2_g16; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_25; }
    }
    __Pin { __Name = pin_q13_fv2_inv_current; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv2_inv_current; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_41; }
    }
    __Pin { __Name = pin_q13_fv0_g16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_g16; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_49; }
    }
    __Pin { __Name = pin_q13_fv0_inv_current; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_inv_current; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_42; }
    }
    __Pin { __Name = pin_q13_fv0_inv_current1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_inv_current1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_42; }
    }
    __Pin { __Name = pin_q13_fv0_inv_current2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_inv_current2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_42; }
    }
    __Pin { __Name = pin_q13_fv0_inv_current3; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_inv_current3; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_42; }
    }
    __Pin { __Name = pin_q4_fi0_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fi0_g4; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_1; __SlotChannel[2] = Slot5.VI_53; }
    }
    __Pin { __Name = pin_q4_fi0_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fi0_g2; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_11; __SlotChannel[2] = Slot5.VI_51; }
    }
    __Pin { __Name = pin_q4_fi0_g1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fi0_g1; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_3; __SlotChannel[2] = Slot4.VI_71; }
    }
    __Pin { __Name = pin_q4_fix_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fix_g4; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot8.VI_25; }
    }
    __Pin { __Name = pin_q4_fix_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fix_g2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot8.VI_17; }
    }
    __Pin { __Name = pin_q4_fix_g1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fix_g1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot8.VI_41; }
    }
    __Pin { __Name = pin_q4_fi0_inv_current; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fi0_inv_current; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_4; }
    }
    __Pin { __Name = pin_q4_fi1_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fi1_g4; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_5; __SlotChannel[2] = Slot5.VI_55; }
    }
    __Pin { __Name = pin_q4_fi1_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fi1_g2; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_15; __SlotChannel[2] = Slot4.VI_47; }
    }
    __Pin { __Name = pin_q4_fi1_g1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fi1_g1; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_7; __SlotChannel[2] = Slot4.VI_72; }
    }
    __Pin { __Name = pin_q4_fi1_g1_1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fi1_g1_1; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_64; }
    }
    __Pin { __Name = pin_q4_fi1_inv_current; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_fi1_inv_current; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot4.VI_8; }
    }
    __Pin { __Name = pin_q4_inv_voltage; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q4_inv_voltage; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot3.VI_56; }
    }
    __Pin { __Name = channel_VI_1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_1; }
    }
    __Pin { __Name = channel_VI_2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_2; }
    }
    __Pin { __Name = channel_VI_3; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_3; }
    }
    __Pin { __Name = channel_VI_4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_4; }
    }
    __Pin { __Name = channel_VI_5; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_5; }
    }
    __Pin { __Name = channel_VI_6; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_6; }
    }
    __Pin { __Name = channel_VI_7; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_7; }
    }
    __Pin { __Name = channel_VI_8; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_8; }
    }
    __Pin { __Name = channel_VI_9; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_9; }
    }
    __Pin { __Name = channel_VI_10; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_10; }
    }
    __Pin { __Name = channel_VI_11; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_11; }
    }
    __Pin { __Name = channel_VI_12; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_12; }
    }
    __Pin { __Name = channel_VI_13; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_13; }
    }
    __Pin { __Name = channel_VI_14; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_14; }
    }
    __Pin { __Name = channel_VI_15; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_15; }
    }
    __Pin { __Name = channel_VI_16; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_16; }
    }
    __Pin { __Name = channel_VI_17; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_17; }
    }
    __Pin { __Name = channel_VI_18; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_18; }
    }
    __Pin { __Name = channel_VI_19; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_19; }
    }
    __Pin { __Name = channel_VI_20; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_20; }
    }
    __Pin { __Name = channel_VI_21; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_21; }
    }
    __Pin { __Name = channel_VI_22; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_22; }
    }
    __Pin { __Name = channel_VI_23; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_23; }
    }
    __Pin { __Name = channel_VI_24; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_24; }
    }
    __Pin { __Name = channel_VI_25; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_25; }
    }
    __Pin { __Name = channel_VI_26; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_26; }
    }
    __Pin { __Name = channel_VI_27; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_27; }
    }
    __Pin { __Name = channel_VI_28; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_28; }
    }
    __Pin { __Name = channel_VI_29; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_29; }
    }
    __Pin { __Name = channel_VI_30; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_30; }
    }
    __Pin { __Name = channel_VI_31; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_31; }
    }
    __Pin { __Name = channel_VI_32; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_32; }
    }
    __Pin { __Name = channel_VI_33; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_33; }
    }
    __Pin { __Name = channel_VI_34; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_34; }
    }
    __Pin { __Name = channel_VI_35; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_35; }
    }
    __Pin { __Name = channel_VI_36; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_36; }
    }
    __Pin { __Name = channel_VI_37; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_37; }
    }
    __Pin { __Name = channel_VI_38; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_38; }
    }
    __Pin { __Name = channel_VI_39; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_39; }
    }
    __Pin { __Name = channel_VI_40; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_40; }
    }
    __Pin { __Name = channel_VI_41; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_41; }
    }
    __Pin { __Name = channel_VI_42; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_42; }
    }
    __Pin { __Name = channel_VI_43; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_43; }
    }
    __Pin { __Name = channel_VI_44; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_44; }
    }
    __Pin { __Name = channel_VI_45; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_45; }
    }
    __Pin { __Name = channel_VI_46; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_46; }
    }
    __Pin { __Name = channel_VI_47; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_47; }
    }
    __Pin { __Name = channel_VI_48; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_48; }
    }
    __Pin { __Name = channel_VI_49; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_49; }
    }
    __Pin { __Name = channel_VI_50; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_50; }
    }
    __Pin { __Name = channel_VI_51; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_51; }
    }
    __Pin { __Name = channel_VI_52; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_52; }
    }
    __Pin { __Name = channel_VI_53; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_53; }
    }
    __Pin { __Name = channel_VI_54; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_54; }
    }
    __Pin { __Name = channel_VI_55; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_55; }
    }
    __Pin { __Name = channel_VI_56; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_56; }
    }
    __Pin { __Name = channel_VI_57; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_57; }
    }
    __Pin { __Name = channel_VI_58; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_58; }
    }
    __Pin { __Name = channel_VI_59; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_59; }
    }
    __Pin { __Name = channel_VI_60; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_60; }
    }
    __Pin { __Name = channel_VI_61; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_61; }
    }
    __Pin { __Name = channel_VI_62; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_62; }
    }
    __Pin { __Name = channel_VI_63; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_63; }
    }
    __Pin { __Name = channel_VI_64; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_64; }
    }
    __Pin { __Name = channel_VI_65; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_65; }
    }
    __Pin { __Name = channel_VI_66; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_66; }
    }
    __Pin { __Name = channel_VI_67; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_67; }
    }
    __Pin { __Name = channel_VI_68; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_68; }
    }
    __Pin { __Name = channel_VI_69; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_69; }
    }
    __Pin { __Name = channel_VI_70; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_70; }
    }
    __Pin { __Name = channel_VI_71; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_71; }
    }
    __Pin { __Name = channel_VI_72; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_72; }
    }
//This will test if failure will be given when intended slave channel is in use
    __Pin { __Name = shareTestGang1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot5.VI_18; __SlotChannel[2] = Slot5.VI_42; }
    }
    __Pin { __Name = shareTestGang2Invalid; __XCoord = (0,0); __Shape = 16; __PinType = my_test_gang_by2_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot5.VI_17; __SlotChannel[2] = Slot5.VI_41; }
    }
    __Pin { __Name = shareTestGang4Invalid; __XCoord = (0,0); __Shape = 16; __PinType = my_test_gang_by4_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot5.VI_17; __SlotChannel[2] = Slot5.VI_41; }
    }
    __Pin { __Name = dvmpin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "DMM34401A,DMM34461A,DMM3458A" }; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = pin_site_check_A1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot7.VI_1; __SlotChannel[2] = Slot7.VI_9; }
    }
    __Pin { __Name = pin_site_check_A2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot7.VI_3; __SlotChannel[2] = Slot7.VI_4; }
    }
    __Pin { __Name = pin_site_check_B1; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot7.VI_25; __SlotChannel[2] = Slot7.VI_33; }
    }
    __Pin { __Name = pin_site_check_B2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Instrument { "PMVIx" }; __SlotChannel[1] = Slot7.VI_35; __SlotChannel[2] = Slot7.VI_36; }
    }
    __Pin { __Name = pin_site_check_B3; __XCoord = (0,0); __Shape = 16; __PinType = my_pt; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot6.VI_34; }
    }
    __Pin { __Name = sysTrigOut12; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
        __Connection[0] { __Instrument { "SYSTRIGOUT" }; __SlotChannel[1] = SYSTRIGOUT_1; __SlotChannel[2] = SYSTRIGOUT_2; }
    }
//GCOV improvement
    __Pin { __Name = pin_q13_fv0_g8; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_g8; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot10.VI_1; }
    }
    __Pin { __Name = pin_q13_fv0_g4; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_g4; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot10.VI_9; }
    }
    __Pin { __Name = pin_q13_fv0_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_g2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot10.VI_13; }
    }
    __Pin { __Name = pin_q13_fv0_g0; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_g0; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot10.VI_15; }
    }
    __Pin { __Name = pin_q3_fv1_g0; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q3_fv1_g0; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot10.VI_16; }
    }
    __Pin { __Name = pin_q13_fv0_inv_g2; __XCoord = (0,0); __Shape = 16; __PinType = my_pt_q13_fv0_g2; 
        __Connection[0] { __Resource = shared; __Instrument { "PMVIx" }; __SlotChannel[1] = Slot10.VI_18; }
    }
    __MaxSite = 2;
    __SyncToConfig = __True;
}

__PinGroup pinGroupOdd1 {
    __Group = __Expression { __String = "pin1+pin3"; }
}
__PinGroup pinGroupEven1 {
    __Group = __Expression { __String = "pin2+pin4"; }
}
__PinGroup pinGroupAll1 {
    __Group = __Expression { __String = "pin1+pin2+pin3+pin4"; }
}
__PinGroup pinGroupOdd2 {
    __Group = __Expression { __String = "pin5+pin7"; }
}
__PinGroup pinGroupEven2 {
    __Group = __Expression { __String = "pin6+pin8"; }
}
__PinGroup pinGroupAll2 {
    __Group = __Expression { __String = "pin5+pin6+pin7+pin8"; }
}

__PinGroup pinGroupOdd3 {
    __Group = __Expression { __String = "pin7"; }
}
__PinGroup pinGroupEven3 {
    __Group = __Expression { __String = "pin8"; }
}
__PinGroup pinGroupAll3 {
    __Group = __Expression { __String = "pin7+pin8"; }
}

__PinGroup pinGroupOdd4 {
    __Group = __Expression { __String = "pin1"; }
}
__PinGroup pinGroupEven4 {
    __Group = __Expression { __String = "pin2"; }
}
__PinGroup pinGroupAll4 {
    __Group = __Expression { __String = "pin1+pin2"; }
}

__PinGroup pinGroupOdd5 {
    __Group = __Expression { __String = "pin3"; }
}
__PinGroup pinGroupEven5 {
    __Group = __Expression { __String = "pin4"; }
}
__PinGroup pinGroupAll5 {
    __Group = __Expression { __String = "pin3+pin4"; }
}
__PinGroup pinGroupGangBy2 {
    __Group = __Expression { __String = "pin9"; }
}
__PinGroup pinGroupGangBy4 {
    __Group = __Expression { __String = "pin11"; }
}
__PinGroup pinGroupGangBy8 {
    __Group = __Expression { __String = "pin13"; }
}
__PinGroup pinGroupQ1Fv2G16 {
    __Group = __Expression { __String = "pin_q1_fv2_g16"; }
}
__PinGroup pinGroupQ1Fv2G8 {
    __Group = __Expression { __String = "pin_q1_fv2_g8"; }
}
__PinGroup pinGroupQ1Fv2G4 {
    __Group = __Expression { __String = "pin_q1_fv2_g4"; }
}
__PinGroup pinGroupQ1Fv2G2 {
    __Group = __Expression { __String = "pin_q1_fv2_g2"; }
}
__PinGroup pinGroupQ1Fv2G1 {
    __Group = __Expression { __String = "pin_q1_fv2_g1"; }
}
__PinGroup pinGroupQ1Fv2G1_1 {
    __Group = __Expression { __String = "pin_q1_fv2_g1_1"; }
}
__PinGroup pinGroupQ1Fv2G1_2 {
    __Group = __Expression { __String = "pin_q1_fv2_g1_2"; }
}
__PinGroup pinGroupQ1Fv2InvCurrent {
    __Group = __Expression { __String = "pin_q1_fv2_inv_current"; }
}
__PinGroup pinGroupQ1InvVoltage {
    __Group = __Expression { __String = "pin_q1_inv_voltage"; }
}

__PinGroup pinGroupQ1Fv1G16 {
    __Group = __Expression { __String = "pin_q1_fv1_g16"; }
}
__PinGroup pinGroupQ1Fv1G8 {
    __Group = __Expression { __String = "pin_q1_fv1_g8"; }
}
__PinGroup pinGroupQ1Fv1G4 {
    __Group = __Expression { __String = "pin_q1_fv1_g4"; }
}
__PinGroup pinGroupQ1Fv1G2 {
    __Group = __Expression { __String = "pin_q1_fv1_g2"; }
}
__PinGroup pinGroupQ1Fv1G1 {
    __Group = __Expression { __String = "pin_q1_fv1_g1"; }
}
__PinGroup pinGroupQ1Fv1G1_1 {
    __Group = __Expression { __String = "pin_q1_fv1_g1_1"; }
}
__PinGroup pinGroupQ1Fv1InvCurrent {
    __Group = __Expression { __String = "pin_q1_fv1_inv_current"; }
}

__PinGroup pinGroupQ1Fv0G16 {
    __Group = __Expression { __String = "pin_q1_fv0_g16"; }
}
__PinGroup pinGroupQ1Fv0G8 {
    __Group = __Expression { __String = "pin_q1_fv0_g8"; }
}
__PinGroup pinGroupQ1Fv0G4 {
    __Group = __Expression { __String = "pin_q1_fv0_g4"; }
}
__PinGroup pinGroupQ1Fv0G2 {
    __Group = __Expression { __String = "pin_q1_fv0_g2"; }
}
__PinGroup pinGroupQ1Fv0G1 {
    __Group = __Expression { __String = "pin_q1_fv0_g1"; }
}
__PinGroup pinGroupQ1Fv0InvCurrent {
    __Group = __Expression { __String = "pin_q1_fv0_inv_current"; }
}
__PinGroup pinGroupQ1FvxG16 {
    __Group = __Expression { __String = "pin_q1_fvx_g16"; }
}
__PinGroup pinGroupQ1FvxG8 {
    __Group = __Expression { __String = "pin_q1_fvx_g8"; }
}
__PinGroup pinGroupQ1FvxG4 {
    __Group = __Expression { __String = "pin_q1_fvx_g4"; }
}
__PinGroup pinGroupQ1FvxG2 {
    __Group = __Expression { __String = "pin_q1_fvx_g2"; }
}
__PinGroup pinGroupQ1FvxG1 {
    __Group = __Expression { __String = "pin_q1_fvx_g1"; }
}

__PinGroup pinGroupQ2G4 {
    __Group = __Expression { __String = "pin_q2_g4"; }
}
__PinGroup pinGroupQ2G2 {
    __Group = __Expression { __String = "pin_q2_g2"; }
}
__PinGroup pinGroupQ2G1 {
    __Group = __Expression { __String = "pin_q2_g1"; }
}
__PinGroup pinGroupQ2InvCurrent {
    __Group = __Expression { __String = "pin_q2_inv_current"; }
}
__PinGroup pinGroupQ2InvVoltage {
    __Group = __Expression { __String = "pin_q2_inv_voltage"; }
}

__PinGroup pinGroupQ3Fv1G16 {
    __Group = __Expression { __String = "pin_q3_fv1_g16"; }
}
__PinGroup pinGroupQ3Fv1G8 {
    __Group = __Expression { __String = "pin_q3_fv1_g8"; }
}
__PinGroup pinGroupQ3Fv1G4 {
    __Group = __Expression { __String = "pin_q3_fv1_g4"; }
}
__PinGroup pinGroupQ3Fv1G2 {
    __Group = __Expression { __String = "pin_q3_fv1_g2"; }
}
__PinGroup pinGroupQ3Fv1G1 {
    __Group = __Expression { __String = "pin_q3_fv1_g1"; }
}
__PinGroup pinGroupQ3Fv1InvCurrent {
    __Group = __Expression { __String = "pin_q3_fv1_inv_current"; }
}
__PinGroup pinGroupQ3InvVoltage {
    __Group = __Expression { __String = "pin_q3_inv_voltage"; }
}

__PinGroup pinGroupQ13Fv2G16 {
    __Group = __Expression { __String = "pin_q13_fv2_g16"; }
}
__PinGroup pinGroupQ13Fv2InvCurrent {
    __Group = __Expression { __String = "pin_q13_fv2_inv_current"; }
}
__PinGroup pinGroupQ13Fv0G16 {
    __Group = __Expression { __String = "pin_q13_fv0_g16"; }
}
__PinGroup pinGroupQ13Fv0InvCurrent {
    __Group = __Expression { __String = "pin_q13_fv0_inv_current"; }
}
__PinGroup pinGroupQ13Fv0InvCurrent1 {
    __Group = __Expression { __String = "pin_q13_fv0_inv_current1"; }
}
__PinGroup pinGroupQ13Fv0InvCurrent2 {
    __Group = __Expression { __String = "pin_q13_fv0_inv_current2"; }
}
__PinGroup pinGroupQ13Fv0InvCurrent3 {
    __Group = __Expression { __String = "pin_q13_fv0_inv_current3"; }
}

__PinGroup pinGroupQ4Fi0G4 {
    __Group = __Expression { __String = "pin_q4_fi0_g4"; }
}
__PinGroup pinGroupQ4Fi0G2 {
    __Group = __Expression { __String = "pin_q4_fi0_g2"; }
}
__PinGroup pinGroupQ4Fi0G1 {
    __Group = __Expression { __String = "pin_q4_fi0_g1"; }
}
__PinGroup pinGroupQ4FixG4 {
    __Group = __Expression { __String = "pin_q4_fix_g4"; }
}
__PinGroup pinGroupQ4FixG2 {
    __Group = __Expression { __String = "pin_q4_fix_g2"; }
}
__PinGroup pinGroupQ4FixG1 {
    __Group = __Expression { __String = "pin_q4_fix_g1"; }
}
__PinGroup pinGroupQ4Fi0InvCurrent {
    __Group = __Expression { __String = "pin_q4_fi0_inv_current"; }
}

__PinGroup pinGroupQ4Fi1G4 {
    __Group = __Expression { __String = "pin_q4_fi1_g4"; }
}
__PinGroup pinGroupQ4Fi1G2 {
    __Group = __Expression { __String = "pin_q4_fi1_g2"; }
}
__PinGroup pinGroupQ4Fi1G1 {
    __Group = __Expression { __String = "pin_q4_fi1_g1"; }
}
__PinGroup pinGroupQ4Fi1G1_1 {
    __Group = __Expression { __String = "pin_q4_fi1_g1_1"; }
}
__PinGroup pinGroupQ4Fi1InvCurrent {
    __Group = __Expression { __String = "pin_q4_fi1_inv_current"; }
}
__PinGroup pinGroupQ4InvVoltage {
    __Group = __Expression { __String = "pin_q4_inv_voltage"; }
}
__PinGroup allChannels {
    __Group = __Expression { __String = "channel_VI_1  + channel_VI_2  + channel_VI_3  + channel_VI_4  + channel_VI_5  + channel_VI_6  + channel_VI_7  + channel_VI_8 + 
                                         channel_VI_9  + channel_VI_10 + channel_VI_11 + channel_VI_12 + channel_VI_13 + channel_VI_14 + channel_VI_15 + channel_VI_16 + 
                                         channel_VI_17 + channel_VI_18 + channel_VI_19 + channel_VI_20 + channel_VI_21 + channel_VI_22 + channel_VI_23 + channel_VI_24 + 
                                         channel_VI_25 + channel_VI_26 + channel_VI_27 + channel_VI_28 + channel_VI_29 + channel_VI_30 + channel_VI_31 + channel_VI_32 + 
                                         channel_VI_33 + channel_VI_34 + channel_VI_35 + channel_VI_36 + channel_VI_37 + channel_VI_38 + channel_VI_39 + channel_VI_40 + 
                                         channel_VI_41 + channel_VI_42 + channel_VI_43 + channel_VI_44 + channel_VI_45 + channel_VI_46 + channel_VI_47 + channel_VI_48 + 
                                         channel_VI_49 + channel_VI_50 + channel_VI_51 + channel_VI_52 + channel_VI_53 + channel_VI_54 + channel_VI_55 + channel_VI_56 + 
                                         channel_VI_57 + channel_VI_58 + channel_VI_59 + channel_VI_60 + channel_VI_61 + channel_VI_62 + channel_VI_63 + channel_VI_64 + 
                                         channel_VI_65 + channel_VI_66 + channel_VI_67 + channel_VI_68 + channel_VI_69 + channel_VI_70 + channel_VI_71 + channel_VI_72"; }
}

__SyncTable SyncTable1 {
    __SyncRow Sync1 {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "sysTrigOut12"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "pin1+pin2+pin4+pin5"; __Type = PIN; }
    }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
    __BinMap = __BinMap {
    }
    __Mode = 0x00000000, 0x00000000, 0xc0000000;
    __CollectTestSummaryInfo = __True;
    __FunctionalFails = 1;
    __IOStreamList[0] {
        __IOStreamType = DataViewIO;
        __IOStreamCode = 0x000019fb;
    }
    __LotTypeSummary = "Lot";
    __ReportSummary = "Final";
    __ShowAllExecTime = __False;
}
__Bin evDefaultBin {
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
