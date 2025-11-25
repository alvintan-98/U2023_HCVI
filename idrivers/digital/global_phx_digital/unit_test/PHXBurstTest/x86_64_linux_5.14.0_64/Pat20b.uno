Unison:U1.0c:S5.3;

Pattern Pat20b {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;

*sznZsznZsznZsznZsznZsznZsznZsznZ* ; <RPT 3>
*sznZsznZsznZsznZsznZsznZsznZsznZ* ; 
*sznZsznZsznZsznZsznZsznZsznZsznF* ; <STOP_IDLE> /* Fail should be seen */
*sznZsznZsznZsznZsznZsznZsznZsznF* ; /* Fail should not be seen */
}
