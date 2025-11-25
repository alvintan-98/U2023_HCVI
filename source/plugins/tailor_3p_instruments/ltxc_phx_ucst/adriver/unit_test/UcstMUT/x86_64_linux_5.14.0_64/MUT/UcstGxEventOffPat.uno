Unison:U1.0:S4.1;

Pattern EventOffPattern {
Type Logic;
PinList = "TrigPins+HvGatePerSitePin";
PinUsage "TrigPins+HvGatePerSitePin" = GX;
AliasMap LTXC_DigMap; // AliasMapSync;
Default WaveformTable W0;

$EventOffPatternBegin
    * 00 *; 
    * 00 *; <RPT 600>
    * 00 *;
    * 00 *;
    * 00 *;
    * 00 *;
    * 00 *;
    * 00 *;
    * 00 *;
    * 00 *;
    * 00 *; 
    * 00 *; 
    * 00 *;
}
