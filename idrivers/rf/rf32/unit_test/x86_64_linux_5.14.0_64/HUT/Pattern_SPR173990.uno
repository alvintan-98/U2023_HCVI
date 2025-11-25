Unison:U1.0c:S5.3;
Pattern Pattern_SPR173990 {
Type Logic;
AliasMap LTXC_MSDMap;

PinList = "P0"; 
PinUsage "P0" = FX;
Default WaveformTable WaveformTable_SPR173990;

*0*; <RPT 4>
*0*; 
*0*; <COND !GF>
*0*; <CJMP .> /* loop until system trigger sets the global flag high */
*0*;
*1*; /* send pin trigger to digitizer */
*0*;
*0*;
}
