Unison:U1.0c:S5.3;
Pattern VPatA {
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

SendRef SRef = "AllIns";
RegSendRef RRef = "AllIns";
CaptureRef CRef = "AllOuts";

SyncRef { Sync1, Sync2, Sync3 }

/* AllOuts   AllIns     AllBids       */
/* -------- -------- ---------------- */
/* PPPPPPPP PPPPPPPP PPPPPPPPPPPPPPPP */
/* 00000000 00000000 0000000000000000 */
/* 00000000 00111111 1111222222222233 */
/* 01234567 89012345 6789012345678901 */

$first_vector_label
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 0 comment"
*HHHHHHHH 11111111 HHHHHHHH 11111111*; <SELECT 1>   "vector 1"
*LLLLLLLL 00000000 LLLLLLLL 00000000*; <RPT 300>    "vector 2, original is RPT 100"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 3"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 4"
*LHHHHHHH 01111111 LHHHHHHH 01111111*;              "vector 5"
*HLHHHHHH 10111111 HLHHHHHH 10111111* wft1;         "vector 6"
$label1
*HHLHHHHH 11011111 HHLHHHHH 11011111*;              "vector 7"
*HHHLHHHH 11101111 HHHLHHHH 11101111*;              "vector 8"
" this is a comment befoe vector 9 "
*HHHHLHHH 11110111 HHHHLHHH 11110111*; <NEXT SRef, NEXT CRef>        "vector 9"
*HHHHHLHH 11111011 HHHHHLHH 11111011*; <NEXT RRef>      "vector 10"
*HHHHHHLH 11111101 HHHHHHLH 11111101*;                  "vector 11"
*HHHHHHHL 11111110 HHHHHHHL 11111110* wft2;             "vector 12"
$label2
*HHHHHHLH 11111101 HHHHHHLH 11111101*; <HOLD SRef, HOLD RRef, NEXT CRef>            "vector 13"
*HHHHHLHH 11111011 HHHHHLHH 11111011*; <RPT 100, NEXT RRef, HOLD SRef, NEXT CRef>   "vector 14"
*HHHHLHHH 11110111 HHHHLHHH 11110111*; <NEXT RRef, NEXT CRef>                      "vector 15"
*HHHLHHHH 11101111 HHHLHHHH 11101111*;              "vector 16"
" this is a comment 1 or 3  befoe vector 17 "
" this is a comment 2 or 3  befoe vector 17 "
" this is a comment 3 or 3  befoe vector 17 "
*HHLHHHHH 11011111 HHLHHHHH 11011111*;              "vector 17"
*HLHHHHHH 10111111 HLHHHHHH 10111111*; <LOOPA 10>   "vector 18"
*LHHHHHHH 01111111 LHHHHHHH 01111111*;              "vector 19"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 20"
*HLLLLLLL 10000000 HLLLLLLL 10000000*;              "vector 21"
*LHLLLLLL 01000000 LHLLLLLL 01000000*;              "vector 22"
*LLHLLLLL 00100000 LLHLLLLL 00100000*; <ENDLOOPA>   "vector 23"
*LLLHLLLL 00010000 LLLHLLLL 00010000*;              "vector 24"
*LLLLHLLL 00001000 LLLLHLLL 00001000*;              "vector 25"
" This is line 1 of 4 for a 4 vector multiline comment
  This is line 2 of 4 for a 4 vector multiline comment
  This is line 3 of 4 for a 4 vector multiline comment
  This is line 4 of 4 for a 4 vector multiline comment"
* 00000100 * WF1, SubsetAllIns;                 "vector 26"
* 00000010 * WF1, SubsetAllIns;                 "vector 27"
* 00000001 * WF1, SubsetAllIns;                 "vector 28"
* 00000010 * WF1, SubsetAllIns;                 "vector 29"

* LLLLLHLL 00000100* WF2, SubsetAllBids;        "vector 30"
* LLLLHLLL 00001000* WF2, SubsetAllBids;        "vector 31"
* LLLHLLLL 00010000* WF2, SubsetAllBids;        "vector 32"    
* LLHLLLLL 00100000* WF2, SubsetAllBids;        "vector 33"

*LHLLLLLL 01000000 LHLLLLLL 01000000*;                      "vector 34"
*HLLLLLLL 10000000 HLLLLLLL 10000000*;                      "vector 35"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; <RPT 10>             "vector 36"
*LHHHHHHH 01111111 01111111 LHHHHHHH*;                      "vector 37"
*HLHHHHHH 10111111 10111111 HLHHHHHH*; [ TRIG,     ,     ]  "vector 38"
*HHLHHHHH 11011111 11011111 HHLHHHHH*; [     , TRIG,     ]  "vector 39"
*HHHLHHHH 11101111 11101111 HHHLHHHH*; [     ,     , TRIG]  "vector 40"
*HHHHLHHH 11110111 11110111 HHHHLHHH*; [ TRIG,     , TRIG]  "vector 41"
*HHHHHLHH 11111011 11111011 HHHHHLHH*; [ TRIG, TRIG,     ]  "vector 42"
*HHHHHHLH 11111101 11111101 HHHHHHLH*; [     , TRIG, TRIG]  "vector 43"
*HHHHHHHL 11111110 11111110 HHHHHHHL*;              "vector 44"
*HHHHHHLH 11111101 11111101 HHHHHHLH*;              "vector 45"
*HHHHHLHH 11111011 11111011 HHHHHLHH*;              "vector 46"
*HHHHLHHH 11110111 11110111 HHHHLHHH*;              "vector 47"
*HHHLHHHH 11101111 11101111 HHHLHHHH*;              "vector 48"
*HHLHHHHH 11011111 11011111 HHLHHHHH*;              "vector 49"
*HLHHHHHH 10111111 10111111 HLHHHHHH*;              "vector 50"
*LHHHHHHH 01111111 01111111 LHHHHHHH*;              "vector 51"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 52"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;     
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "Last vector comment"
" comment after the last vector "

}









