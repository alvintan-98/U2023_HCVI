Unison:U1.0c:S5.3;
Pattern PatternGX1_PatTrig {
Type Logic;
AliasMap LTXC_DigMap;

PinList = "TwoGX1Pins";
PinUsage "TwoGX1Pins" = GX;
Default WaveformTable W0;

SyncRef { SyncRowGX1Pat_0, SyncRowGX1Pat_1 }

*00*;
*00*;
*00*; <RPT 200>
*00*; [TRIG, TRIG]
*10*; <RPT 6>
*01*;
}
