Unison:U1.0:S4.1;

Pattern PatternPinDP {
Type Logic;
PinList = "TrigOutDP+TrigAuxDP";
PinUsage "TrigOutDP" = PD;
PinUsage "TrigAuxDP" = D96;
AliasMap AliasMap_pinbased_triggers;
Default WaveformTable W0;

$Pat1
    *LHH 011*;
    *LHH 011*; <RPT 19>
    *HHH 111*;
    *LHH 011*; <RPT 19>
    *LLH 001*;
    *LHH 011*; <RPT 19>
    *LHL 010*;
    *LHH 011*; <RPT 19>
    *LHH 011*;
    *LHH 011*; <RPT 18>
    *LHH 011*;
}
