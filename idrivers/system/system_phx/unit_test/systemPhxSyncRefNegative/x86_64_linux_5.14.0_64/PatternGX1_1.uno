Unison:U1.0c:S5.3;
Pattern PatternGX1_1 {
Type Logic;
AliasMap LTXC_DigMap;

PinList = "PinGroupGX1_1";
PinUsage "PinGroupGX1_1" = GX;
Default WaveformTable W0;

SyncRef { SyncRowGX1Pat1, SyncRowGX1Pat2, SyncRowGX1Pat3, SyncRowGX1Pat4, SyncRowGX1Pat5 }

*0000*;
*0000*;
*0000*; <RPT 200>
*0000*; [TRIG, TRIG, TRIG, TRIG, TRIG]
*1000*;
*0000*; <RPT 6>
*0000*;
}
