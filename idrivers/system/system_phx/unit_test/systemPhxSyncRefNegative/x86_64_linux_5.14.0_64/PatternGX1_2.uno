Unison:U1.0c:S5.3;
Pattern PatternGX1_2 {
Type Logic;
AliasMap LTXC_DigMap;

PinList = "PinGroupGX1_2";
PinUsage "PinGroupGX1_2" = GX;
Default WaveformTable W0;

SyncRef { SyncRowGX1Pat1, SyncRowGX1Pat2, SyncRowGX1Pat3, SyncRowGX1Pat4, SyncRowGX1Pat5 }

*00000*;
*00000*;
*00000*; <RPT 200>
*00000*; [TRIG, TRIG, TRIG, TRIG, TRIG]
*00000*;
*00000*; <RPT 6>
*00000*;
}
