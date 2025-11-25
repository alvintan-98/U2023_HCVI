Unison:U1.0:S4.1;

Pattern PatternMultiSitePin {
Type Logic;
PinList = "TrigPins";
PinUsage "TrigPins" = GX;
AliasMap LTXC_MSDMap;

SendRef DspRef = "TrigPins";
Default WaveformTable W1;

$Pat1
    *00 00*; <SELECT 0>
    *00 00*; <RPT 256>
    *00 00*;
    *00 00*; <RPT 19>
    *S0 S0*; <NEXT DspRef>
    *00 00*; <RPT 19>
    *00 00*;
    *00 00*; <RPT 19>
    *0S 0S*; <NEXT DspRef>
    *00 00*; <RPT 19>
    *00 00*;
    *00 00*; <RPT 19>
}
