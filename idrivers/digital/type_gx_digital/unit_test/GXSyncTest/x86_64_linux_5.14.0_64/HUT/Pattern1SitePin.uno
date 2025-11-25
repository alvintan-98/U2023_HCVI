Unison:U1.0:S4.1;

Pattern PatternPin {
Type Logic;
PinList = "TrigPins";
PinUsage "TrigPins" = GX;
AliasMap AliasMapSync;
Default WaveformTable W0;

$Pat1
    *011 011*;
    *011 011*; <RPT 19>
    *111 111*;
    *011 011*; <RPT 19>
    *001 001*;
    *011 011*; <RPT 19>
    *010 010*;
    *011 011*; <RPT 19>
    *011 011*;
    *011 011*; <RPT 19>
}
