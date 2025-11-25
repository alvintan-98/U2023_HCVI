Unison:U1.0c:S5.3;
Pattern Pat_01_RSP {
Comment = "This is multi-line object comments added to the pattern.
This is where we need to describe OLD and NEW syntax.

 PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP
 00000000 00000000 00000000 00000000
 00000000 00111111 11112222 22222233
 01234567 89012345 67890123 45678901
 -------- -------- -----------------
 AllOuts  AllIns   AllBids
 -------- -------- -----------------

";

Type Logic;
PinList = "AllPins";
SubsetPins SubsetAllBids = "AllBids";
SubsetPins SubsetAllIns = "AllIns";

PinUsage "AllPins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

RegSendRef RRef2 = "AllIns";


/* AllOuts   AllIns     AllBids        */
/* -------- -------- ----------------- */
/* PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP */
/* 00000000 00000000 00000000 00000000 */
/* 00000000 00111111 11112222 22222233 */
/* 01234567 89012345 67890123 45678901 */

$Pat1
$Vec0
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vec 0 "
  *HHHHHHHH 11111111 HHHHHHHH 11111111*;                        "vec 1 "
  *LLLLLLLL 00000000 LLLLLLLL 00000000*;                        "vec 2"
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; <RPT 10>               "vec 3"
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vec 4"
  *HHHHHHLH 11111101 HHHHHHLH 11111101*;              	        "vec 5"
  *HHHHHHHL 11111110 HHHHHHHL 11111110*; <RPT 200>             	"vec 6"
  *HHHHLHHH 11110111 HHHHLHHH 11110111*; 			"vec 7"
  *HHHHHLHH 11111011 HHHHHLHH 11111011*;            		"vec 8"
  *HHHHHHLH 11111101 HHHHHHLH 11111101*; <NEXT RRef2>          	"vec 9"	
  *HHHHHHHL 11111110 HHHHHHHL 11111110*; <NEXT RRef2>          	"vec 10"
  *HHHHLHHH 11110111 HHHHLHHH 11110111*; 			"vec 11"
  *HHHHHLHH 11111011 HHHHHLHH 11111011*;            		"vec 12"
  *HHHHHHLH 11111101 HHHHHHLH 11111101*;                   	"vec 13"
}	











