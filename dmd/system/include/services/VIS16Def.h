#pragma once

namespace vis16 {
    // For VIS16Type

//##ModelId=411BF2540017
   enum CSCVIS16GateState {DNC,On,Off,External,Timer,ExternalInverted, TimerInverted};

//##ModelId=411BF2540342
   enum CSCVIS16TriggerLine {Trg0=200, Trg1, Trg2, Trg3, Trg4, Trg5, Trg6, Trg7,
                             Trg8, Trg9, Trg10, Trg11, Trg12, Trg13, Trg14, Trg15,
                             CompV1Trg=300, CompV2Trg, CompI1Trg, CompI2Trg, CompHysVTrg, CompHysITrg, 
                             Sync100kHz, Sync100Hz,
                             TrgNone=1000};

//##ModelId=411BF2540392
   enum CSCVIS16TriggerSource {T_DNC, T_Soft, T_Line, T_Rising=T_Line, T_Falling, T_Any};

   enum CSCVIS16Waveforms { Sine, Ramp, Arbitrary };
}
