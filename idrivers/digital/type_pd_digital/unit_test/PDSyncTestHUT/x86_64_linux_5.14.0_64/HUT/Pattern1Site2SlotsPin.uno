Unison:U1.0:S4.1;

Pattern PatternPin {
Type Logic;
PinList = "TrigOut+TrigAux";
PinUsage "TrigOut" = PD;
PinUsage "TrigAux" = GX;
AliasMap AliasMap_pinbased_triggers;
Default WaveformTable W0;

$Pat1
    *LHHLLHHL 01100110*;
    *LHHLLHHL 01100110*; <RPT 19>
    *HHHLHHHL 11101110*;
    *LHHLLHHL 01100110*; <RPT 19>
    *LLHLLLHL 00100010*;
    *LHHLLHHL 01100110*; <RPT 19>
    *LHLLLHLL 01000100*;
    *LHHHLHHH 01110111*; <RPT 19>
    *LHHLLHHL 01100110*;
    *LHHLLHHL 01100110*; <RPT 19>
}
