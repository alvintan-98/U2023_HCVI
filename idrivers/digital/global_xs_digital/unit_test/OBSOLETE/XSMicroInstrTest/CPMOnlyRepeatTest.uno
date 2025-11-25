Unison:U1.0c:S5.3;

Pattern InstrRpt1 {

Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = FX;
AliasMap LTXC_DigMap;
Default WaveformTable DCS_WftRef;

Default Vector *XXXXXXXX 00000000 XXXXXXXX XXXXXXXX*;

 * XXXXXXXX 00000000 XXXXXXXX 00000000 *;                     "count = 1"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 *; < rpt 20>           "count = 21"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 *;                     "count = 22"  
 * HHHHHHHH 11111111 HHHHHHHH 11111111 *;                     "count = 23"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 *;                     "count = 24"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 *;  <rpt 30>           "count = 54"
$force_cpm1
 * HLLLLLLL 10000000 HLLLLLLL 10000000 *;                     "count = 55"
 * LHLLLLLL 01000000 LHLLLLLL 01000000 *;                     "count = 56" 
 * LLHLLLLL 00100000 LLHLLLLL 00100000 *;                     "count = 57"
 * LLLHLLLL 00010000 LLLHLLLL 00010000 *; <rpt 30000>         "count = 30057"
$force_cpm2
 * LLLLHLLL 00001000 LLLLHLLL 00001000 *;                     "count = 30058"
 * LLLLLHLL 00000100 LLLLLHLL 00000100 *;                     "count = 30059"
 * LLLLLLHL 00000010 LLLLLLHL 00000010 *;                     "count = 30060" 
 * LLLLLLLH 00000001 LLLLLLLH 00000001 *;                     "count = 30061"
 * LLLLLLLH 00000001 LLLLLLLH 00000001 *; <rpt 65534>         "count = 95595"
$force_cpm3
 * LLLLLLHL 00000010 LLLLLLHL 00000010 *;                     "count = 95596"
 * LLLLLHLL 00000100 LLLLLHLL 00000100 *;                     "count = 95597"
 * LLLLHLLL 00001000 LLLLHLLL 00001000 *;                     "count = 95598" 
 * LLLHLLLL 00010000 LLLHLLLL 00010000 *;                     "count = 95599"
 * LLHLLLLL 00100000 LLHLLLLL 00100000 *; <rpt 65535>         "count = 161134"
$force_cpm4
 * LHLLLLLL 01000000 LHLLLLLL 01000000 *;                     "count = 161135"
 * HLLLLLLL 10000000 HLLLLLLL 10000000 *;                     "count = 161136"
 * HHHHHHHH 11111111 HHHHHHHH 11111111 *; <rpt 65536>         "count = 226672"
$force_cpm5 
 * LHHHHHHH 01111111 LHHHHHHH 01111111 *;                     "count = 226673"
 * HLHHHHHH 10111111 HLHHHHHH 10111111 *;                     "count = 226674" 
 * HHLHHHHH 11011111 HHLHHHHH 11011111 *;                     "count = 226675" 
 * HHHLHHHH 11101111 HHHLHHHH 11101111 *; <rpt 80000>         "count = 306675"
$force_cpm6
 * HHHHLHHH 11110111 HHHHLHHH 11110111 *;                     "count = 306676"
 * HHHHHLHH 11111011 HHHHHLHH 11111011 *;                     "count = 306677"
 * HHHHHHLH 11111101 HHHHHHLH 11111101 *; <rpt 200000>        "count = 506677"
$force_cpm7
 * HHHHHHHL 11111110 HHHHHHHL 11111110 *;                     "count = 506678" 
 * HHHHHHLH 11111101 HHHHHHLH 11111101 *;                     "count = 506679"
 * HHHHHLHH 11111011 HHHHHLHH 11111011 *;                     "count = 506680" 
 * HHHHLHHH 11110111 HHHHLHHH 11110111 *;                     "count = 506681"
 * HHHLHHHH 11101111 HHHLHHHH 11101111 *;                     "count = 506682"
 }





