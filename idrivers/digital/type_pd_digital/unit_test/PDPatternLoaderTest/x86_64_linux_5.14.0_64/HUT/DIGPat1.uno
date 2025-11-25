Unison:U1.0:S4.1;
Pattern DIGFormats {
Type Logic;

PinList = "DIG1Pins";
PinUsage "InPins" = PD;
PinUsage "OutPins" = PD;
AliasMap InputMap;
AliasMap InputMap = "InPins";
AliasMap OutputMap = "OutPins";
Default WaveformTable T0;

/*   InPins1    OutPins1 */
/* ---------- ---------- */
/* DDDDDDDDDD CCCCCCCCCC */
/* 0000000001 0000000001 */
/* 1234567890 1234567890 */

  *0100110001 XHLLHHLLLH*;
  *0100110001 XHLLHHLLLH*;
}
