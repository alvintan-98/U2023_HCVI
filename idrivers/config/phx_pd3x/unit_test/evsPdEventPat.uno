Unison:U1.0:S4.1;

Pattern EventPattern {
Type Logic;
PinList = "TrigPins";
PinUsage "TrigPins" = PD;
AliasMap AliasMapSync;
AliasMap InputMapPD3x = "TrigPins";
Default WaveformTable W0;
SyncRef { SyncRowPat4, SyncRowPat5, SyncRowPat6, SyncRowPat7, SyncRowPat8}

$Pat1
    * 000 000 *;
    * 000 000 *; <RPT 19>
    * 100 100 *;
    * 000 000 *; <RPT 19>
    * 010 010 *;
    * 000 000 *; <RPT 19>
    * 001 001 *;
    * 000 000 *; <RPT 19>
    * 000 000 *; [ TRIG,     ,     ,     ,     ] 
    * 000 000 *; <RPT 19>
    * 000 000 *; [     , TRIG,     ,     ,     ] 
    * 000 000 *; <RPT 19>
    * 000 000 *; [     ,     , TRIG,     ,     ] 
    * 000 000 *; <RPT 19>
    * 000 000 *; [     ,     ,     , TRIG,     ] 
    * 000 000 *; <RPT 19>
    * 000 000 *; [     ,     ,     ,     , TRIG] 
    * 000 000 *; <RPT 19>
    * 000 000 *; <RPT 200>
    * 000 000 *; <RPT 200>
    * 010 010 *;
    * 000 000 *; <RPT 10>
    * 100 100 *;
    * 000 000 *; <RPT 10>
    * 001 001 *;
    * 000 000 *; <RPT 10>
    * 000 000 *; [ TRIG,     ,     ,     ,     ] 
    * 000 000 *; <RPT 10>
    * 000 000 *; [     , TRIG,     ,     ,     ] 
    * 000 000 *; <RPT 10>
    * 000 000 *; [     ,     ,     , TRIG,     ] 
    * 000 000 *; <RPT 10>
    * 000 000 *; [     ,     , TRIG,     ,     ] 
    * 000 000 *; <RPT 10>
    * 000 000 *; [     ,     ,     ,     , TRIG] 
    * 000 000 *; <RPT 10>
    * 010 010 *;
    * 000 000 *;
    * 001 001 *;
    * 000 000 *; <RPT 5>
    * 000 000 *; [ TRIG,     ,     ,     ,     ] 
    * 000 000 *; <RPT 100>
    * 000 000 *; [     , TRIG,     ,     ,     ] 
    * 000 000 *; <RPT 100>
    * 000 000 *; [     ,     , TRIG,     ,     ] 
    * 000 000 *; <RPT 100>
    * 000 000 *; [     ,     ,     , TRIG,     ] 
    * 000 000 *; <RPT 100>
    * 000 000 *; [     ,     ,     ,     , TRIG] 
    * 000 000 *;
    * 100 100 *;
    * 000 000 *; <RPT 100>
    * 000 000 *; <RPT 19>
}

