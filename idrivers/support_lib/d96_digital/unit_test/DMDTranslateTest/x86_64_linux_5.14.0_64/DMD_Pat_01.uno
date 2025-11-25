Unison:U1.0c:S5.3;
Pattern Pat_01 {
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

PinUsage "AllPins" = D96;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

SendRef SRef = "AllIns";
CaptureRef CRef = "AllOuts";

SyncRef { Sync1, Sync2, Sync3 }

/* AllOuts   AllIns     AllBids        */
/* -------- -------- ----------------- */
/* PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP */
/* 00000000 00000000 00000000 00000000 */
/* 00000000 00111111 11112222 22222233 */
/* 01234567 89012345 67890123 45678901 */

$Pat1
$Vec0
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vec 0, several ops <LOOPA> "
$Vec1
  *HHHHHHHH 11111111 HHHHHHHH 11111111*;                        "vec 1 <LOOPB> "
$Vec2
  *LLLLLLLL 00000000 LLLLLLLL 00000000*;                        "vec 2"
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; <RPT 10>               "vec 3"
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vec 4"
$Vec5
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vec 5"
  *LHHHHHHH 01111111 LHHHHHHH 01111111*;                        "vec 6"
$Vec7
  *HLHHHHHH 10111111 HLHHHHHH 10111111* wft1;                   "vec 7, multiple (SCANRPT> <HALT> <HALT_FAIL> <SPMATCH> "
  *HHLHHHHH 11011111 HHLHHHHH 11011111*;                        "vec 8, multiple <JMP jtarget> <CJMP> <CJMP_KA> "
  *HHHLHHHH 11101111 HHHLHHHH 11101111*; [ TRIG,     ,     ]    "vec 9, [TRIG] [TRIG,] [,TRIG] [TRIG,TRIG]"                      
  *HHHHLHHH 11110111 HHHHLHHH 11110111*;                        "vec 10"
  *HHHHHLHH 11111011 HHHHHLHH 11111011*;                        "vec 11,  <LOOPCPU>,,,,,,"
  *HHHHHHLH 11111101 HHHHHHLH 11111101*;                        "vec 12"
  *HHHHHHHL 11111110 HHHHHHHL 11111110* wft2;                   "vec 13"
  *HHHHHHLH 11111101 HHHHHHLH 11111101*;                        "vec 14, <ENDLOOPCPU> "
$jtarget
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vec 15"
  *HHHHHLHH 11111011 HHHHHLHH 11111011*;                        "vec 16"
  *HHHHLHHH 11110111 HHHHLHHH 11110111*;                        "vec 17"
  *HHHLHHHH 11101111 HHHLHHHH 11101111*;                        "vec 18"
  *HHLHHHHH 11011111 HHLHHHHH 11011111*;                        "vec 19"
  
  *HLHHHHHH 10111111 HLHHHHHH 10111111*; <JMP AfterJSRSubroutine1> "vec 20"
$jsrlabel
  *HHLHHHHH 11011111 HHLHHHHH 11011111*;  <Next CRef> 	        "vec 21"
  *HHHLHHHH 11101111 HHHLHHHH 11101111*;  <Next CRef> 		"vec 22"
$AfterJSRSubroutine1
  *HHHHLHHH 11110111 HHHHLHHH 11110111*;  			"vec 23"
  *HHHHHLHH 11111011 HHHHHLHH 11111011*;  <Rpt 10, Next CRef>   "vec 24"
  *HHHHHHLH 11111101 HHHHHHLH 11111101*;  <Select 0>           	"vec 25"
  *HHHHHHHL 11111110 HHHHHHHL 11111110*;  <Rpt SendPipeline>   	"vec 26"
  *HHHHLHHH 11110111 HHHHLHHH 11110111*; 			"vec 27"
  *HHHHHLHH 11111011 HHHHHLHH 11111011*;  <Next SRef>  		"vec 28"
  *HHHHHHLH 11111101 HHHHHHLH 11111101*;  <Next SRef>        	"vec 29"	
  *HHHHHHHL 11111110 HHHHHHHL 11111110*;                    	"vec 30"
  *HHHHLHHH 11110111 HHHHLHHH 11110111*;  <Rpt 30, Next SRef>	"vec 31"
  *HHHHHLHH 11111011 HHHHHLHH 11111011*;            		"vec 32"
  *HHHHHHLH 11111101 HHHHHHLH 11111101*;                   	"vec 33"
  *HHHHHHHL 11111110 HHHHHHHL 11111110*;                    	"vec 34"
  *HHHHLHHH 11110111 HHHHLHHH 11110111*; 			"vec 35"
  *HHHHHLHH 11111011 HHHHHLHH 11111011*;            		"vec 36"
  *HHHHHHLH 11111101 HHHHHHLH 11111101*;                   	"vec 37"
  *HHHHHHHL 11111110 HHHHHHHL 11111110*;                    	"vec 38"
}	











