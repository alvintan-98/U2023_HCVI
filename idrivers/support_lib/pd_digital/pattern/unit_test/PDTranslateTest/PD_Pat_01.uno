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

PinUsage "AllPins" = PD;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;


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
  *HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH*;                        "vec 1 <LOOPB> "
$Vec2
  *LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL*;                        "vec 2"
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; <RPT 10>               "vec 3"
//$Vec4
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vec 4"
$Vec5
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vec 5"
//$Vec6
  *LHHHHHHH LHHHHHHH LHHHHHHH LHHHHHHH*;                        "vec 6"
$Vec7
  *HLHHHHHH HLHHHHHH HLHHHHHH HLHHHHHH* wft1;                   "vec 7, multiple (SCANRPT> <HALT> <HALT_FAIL> <SPMATCH> "
  *HHLHHHHH HHLHHHHH HHLHHHHH HHLHHHHH*;                        "vec 8, multiple <JMP jtarget> <CJMP> <CJMP_KA> "
  *HHHLHHHH HHHLHHHH HHHLHHHH HHHLHHHH*; [ TRIG, RESYNC,     ]  "vec 9, [TRIG] [TRIG,] [,TRIG] [TRIG,TRIG]"                      
  *HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*;                        "vec 1L"
  *HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*;                        "vec 1H,  <LOOPCPU>,,,,,,"
  *HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*;                        "vec 12"
  *HHHHHHHL HHHHHHHL HHHHHHHL HHHHHHHL* wft2;                   "vec 13"
  *HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*;                        "vec 14, <ENDLOOPCPU> "
$jtarget
  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;                        "vec 15"
  *HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*;                        "vec 16"
  *HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*;                        "vec 17"
  *HHHLHHHH HHHLHHHH HHHLHHHH HHHLHHHH*;                        "vec 18"
  *HHLHHHHH HHLHHHHH HHLHHHHH HHLHHHHH*;                        "vec 19"
  
  *HLHHHHHH HLHHHHHH HLHHHHHH HLHHHHHH*; <JMP AfterJSRSubroutine1> "vec 20"
$jsrlabel
  *HHLHHHHH HHLHHHHH HHLHHHHH HHLHHHHH*;			"vec 21"
  *HHHLHHHH HHHLHHHH HHHLHHHH HHHLHHHH*; <RET>			"vec 22"
$AfterJSRSubroutine1
  *HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*;  			"vec 23"
  *HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*;            		"vec 24"
  *HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*;                    	"vec 25"
  *HHHHHHHL HHHHHHHL HHHHHHHL HHHHHHHL*;                 	"vec 26"
  *HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*; 			"vec 27"
  *HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*;            		"vec 28"
  *HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*;                   	"vec 29"	
  *HHHHHHHL HHHHHHHL HHHHHHHL HHHHHHHL*; [RESYNC, RESYNC,]     	"vec 30"
  *HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*; 			"vec 31"
  *HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*;            		"vec 32"
  *HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*;                   	"vec 33"
  *HHHHHHHL HHHHHHHL HHHHHHHL HHHHHHHL*;                    	"vec 34"
  *HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*; 			"vec 35"
  *HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*;         		"vec 36"
  *HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*; <RPT 300>             	"vec 37"
  *HHHHHHHL HHHHHHHL HHHHHHHL HHHHHHHL*;                    	"vec 38"
  *HHHHLHHH HHHHLHHH HHHHLHHH HHHHLHHH*; 			"vec 39"
  *HHHHHLHH HHHHHLHH HHHHHLHH HHHHHLHH*;        		"vec 40"
  *HHHHHHLH HHHHHHLH HHHHHHLH HHHHHHLH*;                   	"vec 41"
  *HHHHHHHL HHHHHHHL HHHHHHHL HHHHHHHL*;                    	"vec 42"
}	











