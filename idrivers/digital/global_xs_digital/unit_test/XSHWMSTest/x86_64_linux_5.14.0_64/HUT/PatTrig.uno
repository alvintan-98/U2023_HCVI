Unison:U1.0c:S5.3;

Pattern PatTrig {
Type Logic;
PinList = "P00+P16+P32+P48";
PinUsage "P00+P16+P32+P48" = FX;
AliasMap LTXC_MSDMap;
AliasMap CUS_DigMap = "DIGPins";

SyncRef { SyncRefPat }

*0000* T0;
*0000* T0; <COND !F1>
*0000* T0;
*0000* T0; <CJMP .>
*0000* T0;
*0000* T0; [TRIG]
*0000* T0; <RPT 6>
*0000* T0;
}

