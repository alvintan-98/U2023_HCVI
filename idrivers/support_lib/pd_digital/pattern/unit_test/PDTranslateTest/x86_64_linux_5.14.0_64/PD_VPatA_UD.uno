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
SubsetPins SubsetAllIns = "P008+P009+P010+P011+P012+P013+P014+P015";

PinUsage "AllPins" = PD;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;


SyncRef { Sync1, Sync2, Sync3 }

/* AllOuts   AllIns     AllBids       */
/* -------- -------- ---------------- */
/* PPPPPPPP PPPPPPPP PPPPPPPPPPPPPPPP */
/* 00000000 00000000 0000000000000000 */
/* 00000000 00111111 1111222222222233 */
/* 01234567 89012345 6789012345678901 */

$first_vector_label
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 0 comment"
*HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH*;              "vector 1"
*LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL*; <RPT 300>    "vector 2, original is RPT HLL"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 3"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 4"
*LHHHHHHH LHHHHHHH LHHHHHHH LHHHHHHH*;              "vector 5"
*HLHHHHHH HLHHHHHH HLHHHHHH HLHHHHHH* wft1;         "vector 6"
$labelH
*HHLHHHHH HHLHHHHH HHLHHHHH HHLHHHHH*;              "vector 7"
*HHHLHHHH HHHLHHHH HHHLHHHH HHHLHHHH*;              "vector 8"
" this is a comment befoe vector 9 "
*HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*;              "vector 9"
*HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*;              "vector 10"
*HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*;              "vector 11"
*HHHHHHHL HHHHHHHL HHHHHHHL HHHHHHHL* wft2;         "vector 12"
$label2
*HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*;              "vector 13"
*HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*; <RPT 100>    "vector 14"
*HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*;              "vector 15"
*HHHLHHHH HHHLHHHH HHHLHHHH HHHLHHHH*;              "vector 16"
" this is a comment H or 3  befoe vector 17 "
" this is a comment 2 or 3  befoe vector 17 "
" this is a comment 3 or 3  befoe vector 17 "
*HHLHHHHH HHLHHHHH HHLHHHHH HHLHHHHH*;              "vector 17"
*HLHHHHHH HLHHHHHH HLHHHHHH HLHHHHHH*; <LOOPA 10>   "vector 18"
*LHHHHHHH LHHHHHHH LHHHHHHH LHHHHHHH*;              "vector 19"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 20"
*HLLLLLLL HLLLLLLL HLLLLLLL HLLLLLLL*;              "vector 21"
*LHLLLLLL LHLLLLLL LHLLLLLL LHLLLLLL*;              "vector 22"
*LLHLLLLL LLHLLLLL LLHLLLLL LLHLLLLL*; <ENDLOOPA>   "vector 23"
*LLLHLLLL LLLHLLLL LLLHLLLL LLLHLLLL*;              "vector 24"
*LLLLHLLL LLLLHLLL LLLLHLLL LLLLHLLL*;              "vector 25"
" This is line H of 4 for a 4 vector multiline comment
  This is line 2 of 4 for a 4 vector multiline comment
  This is line 3 of 4 for a 4 vector multiline comment
  This is line 4 of 4 for a 4 vector multiline comment"
* LLLLLHLL * WF1, SubsetAllIns;                 "vector 26"
* LLLLLLHL * WF1, SubsetAllIns;                 "vector 27"
* LLLLLLLH * WF1, SubsetAllIns;                 "vector 28"
* LLLLLLHL * WF1, SubsetAllIns;                 "vector 29"

* LLLLLHLL LLLLLHLL* WF2, SubsetAllBids;        "vector 30"
* LLLLHLLL LLLLHLLL* WF2, SubsetAllBids;        "vector 31"
* LLLHLLLL LLLHLLLL* WF2, SubsetAllBids;        "vector 32"    
* LLHLLLLL LLHLLLLL* WF2, SubsetAllBids;        "vector 33"

*LHLLLLLL LHLLLLLL LHLLLLLL LHLLLLLL*;                      "vector 34"
*HLLLLLLL HLLLLLLL HLLLLLLL HLLLLLLL*;                      "vector 35"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; <RPT 10>             "vector 36"
*LHHHHHHH LHHHHHHH LHHHHHHH LHHHHHHH*;                      "vector 37"
*HLHHHHHH HLHHHHHH HLHHHHHH HLHHHHHH*; [ TRIG,     ,     ]  "vector 38"
*HHLHHHHH HHLHHHHH HHLHHHHH HHLHHHHH*; [     , TRIG,     ]  "vector 39"
*HHHLHHHH HHHLHHHH HHHLHHHH HHHLHHHH*; [     ,     , TRIG]  "vector 40"
*HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*; [ TRIG,     , TRIG]  "vector 41"
*HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*; [ TRIG, TRIG,     ]  "vector 42"
*HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*; [     , TRIG, TRIG]  "vector 43"
*HHHHHHHL HHHHHHHL HHHHHHHL HHHHHHHL*;              "vector 44"
*HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*;              "vector 45"
*HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*;              "vector 46"
*HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*;              "vector 47"
*HHHLHHHH HHHLHHHH HHHLHHHH HHHLHHHH*;              "vector 48"
*HHLHHHHH HHLHHHHH HHLHHHHH HHLHHHHH*;              "vector 49"
*HLHHHHHH HLHHHHHH HLHHHHHH HLHHHHHH*;              "vector 50"
*LHHHHHHH LHHHHHHH LHHHHHHH LHHHHHHH*;              "vector 51"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "vector 52"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;     
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;              "Last vector comment"
" comment after the last vector "

}









