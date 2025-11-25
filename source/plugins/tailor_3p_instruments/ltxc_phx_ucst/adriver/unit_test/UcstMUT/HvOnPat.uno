Unison:U1.0:S4.1;
Pattern HvOnPat {
Type Logic;
//PinList = "P1700+P1701+P1702+P1703+TrigPins"; 
//PinUsage "P1700+P1701+P1702+P1703+TrigPins" = GX;
PinList = "P000+P001+P002+P003+TrigPins"; 
PinUsage "P000+P001+P002+P003+TrigPins" = GX;
AliasMap LTXC_DigMap; // AliasMapSync; 
Default WaveformTable W0;

/* Pins   */
/* -------*/
/* PPPP H */
/* 1111 V */
/* 7777   */
/* 0000   */
/* 0123   */
$HvOnPatBegin
  *0L0L 1 *;
  *0L1H 1 *;
  *0X1H 1 *; <RPT 350>
  *0X1H 1 *;
  *1H0L 1 *;
  *0L0L 1 *; 
  *1H0L 1 *; 
  *0L0L 1 *;

  *0L1H 1 *; 
  *1H1H 1 *;
  *0L0L 1 *;
  *1H0L 1 *;
  *0L1H 1 *;
  *1H1H 1 *;
  *0L0L 1 *;
  *1H0L 1 *;
}
