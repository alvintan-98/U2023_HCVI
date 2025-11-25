Unison:U1.0c:S5.3;
Pattern DMD_DspPat {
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

PinUsage "AllPins" = D96;
PinUsage "AllPins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

SendRef SRef = "AllIns";
CaptureRef CRef = "AllOuts";


/* AllOuts   AllIns     AllBids       */
/* -------- -------- ---------------- */
/* PPPPPPPP PPPPPPPP PPPPPPPPPPPPPPPP */
/* 00000000 00000000 0000000000000000 */
/* 00000000 00111111 1111222222222233 */
/* 01234567 89012345 6789012345678901 */

$first_vector_label
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vector 0 comment"
*HHHHHHHH 11111111 HHHHHHHH 11111111*; <SELECT 0>             "vector 1"
*LLLLLLLL 00000000 LLLLLLLL 00000000*; <RPT SendPipeline>     "vector 2"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; <NEXT SRef>            "vector 3"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vector 4"
*LHHHHHHH 01111111 LHHHHHHH 01111111*;                        "vector 5"
*HHHHLHHH 11110111 HHHHLHHH 11110111*; <NEXT SRef, NEXT CRef> "vector 6"
*HHHHHLHH 11111011 HHHHHLHH 11111011*; <NEXT SRef >           "vector 7"
*HHHHHHLH 11111101 HHHHHHLH 11111101*; <RPT 10, NEXT SRef>    "vector 8"
*HHHHLHHH 11110111 HHHHLHHH 11110111*; <NEXT CRef>            "vector 9"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vector 10"  
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; <RPT MatchPipeline>    "vector 11"  
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vector 12"  
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vector 13"

}









