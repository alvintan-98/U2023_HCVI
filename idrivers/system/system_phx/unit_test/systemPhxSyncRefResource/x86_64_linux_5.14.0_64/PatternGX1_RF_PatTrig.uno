Unison:U1.0c:S5.3;
Pattern PatternGX1_RF_PatTrig {
Type Logic;
AliasMap LTXC_DigMap;

PinList = "OneGX1Pin";
PinUsage "OneGX1Pin" = GX;
Default WaveformTable W0;

SyncRef { SyncRowGX1PatToRFSYS }

*0*;
*0*;
*0*; <RPT 200>
*0*; [TRIG]
*0*; <RPT 6>
*1*;
}
