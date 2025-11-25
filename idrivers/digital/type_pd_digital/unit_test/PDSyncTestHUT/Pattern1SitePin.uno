Unison:U1.0:S4.1;

Pattern PatternPin {
Type Logic;
PinList = "TrigOut+TrigAux";
PinUsage "TrigOut" = PD;
PinUsage "TrigAux" = GX;
AliasMap AliasMap_pinbased_triggers;
Default WaveformTable W0;

$Pat1
    *LHHL 0110*;
    *LHHL 0110*; <RPT 19>
    *HHHL 1110*;
    *LHHL 0110*; <RPT 19>
    *LLHL 0010*;
    *LHHL 0110*; <RPT 19>
    *LHLL 0100*;
    *LHHH 0111*; <RPT 19>
    *LHHL 0110*;
    *LHHL 0110*; <RPT 19>
}
