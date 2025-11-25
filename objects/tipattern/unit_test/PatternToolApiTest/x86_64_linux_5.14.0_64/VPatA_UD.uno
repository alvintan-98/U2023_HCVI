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
SubsetPins SubsetAllOuts = "AllOuts";
SubsetPins SubsetAllOutsA = "AllOutsA";
SubsetPins SubsetAllOutsB = "AllOutsB";
SubsetPins AllPinsRev = "P031+P030+P029+P028+P027+P026+P025+P024+P023+P022+P021+P020+P019+P018+P017+P016+P015+P014+P013+P012+P011+P010+P009+P008+P007+P006+P005+P004+P003+P002+P001+P000";


PinUsage "AllPins" = FX;
PinUsage "AllPins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

SendRef SRef = "AllIns";
CaptureRef CRef = "AllOuts";

SyncRef { Sync1, Sync2, Sync3 }


$first_vector_label
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; 			"vector 0 comment"
*HHHHHHHH 11111111 HHHHHHHH 11111111*; <Select 1>	"vector 1"
*LLLLLLLL 00000000 LLLLLLLL 00000000*; < rpt 100>	"vector 2"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; 			"vector 3"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;  		"vector 4"
*LHHHHHHH 01111111 LHHHHHHH 01111111*; 			"vector 5"
*HLHHHHHH 10111111 HLHHHHHH 10111111* wft1;  		"vector 6"
$label1
*HHLHHHHH 11011111 HHLHHHHH 11011111*; 			"vector 7"
*HLHHHHHH 10111111 10111111 HLHHHHHH*; [ TRIG,     ,     ]  	"vector 8"
*HHLHHHHH 11011111 11011111 HHLHHHHH*; [     , TRIG,     ]	"vector 9"
*HHHLHHHH 11101111 11101111 HHHLHHHH*; [     ,     , TRIG]	"vector 10"
*HHHHLHHH 11110111 11110111 HHHHLHHH*; [ TRIG,     , TRIG]	"vector 11"
*HHHHHLHH 11111011 11111011 HHHHHLHH*; [ TRIG, TRIG,     ]	"vector 12"
*HHHHHHLH 11111101 11111101 HHHHHHLH*; [     , TRIG, TRIG] 	"vector 13"
*HHHHHHHL 11111110 11111110 HHHHHHHL*; 			"vector 14"
*HHHHHHLH 11111101 11111101 HHHHHHLH*; 			"vector 15"
*HHHHHLHH 11111011 11111011 HHHHHLHH*; 			"vector 16"
*HHHHLHHH 11110111 11110111 HHHHLHHH*; 			"vector 17"
*HHHLHHHH 11101111 11101111 HHHLHHHH*; 			"vector 18"
*HHLHHHHH 11011111 11011111 HHLHHHHH*; 			"vector 19"
*HLHHHHHH 10111111 10111111 HLHHHHHH*; 			"vector 20"
*LHHHHHHH 01111111 01111111 LHHHHHHH*; 			"vector 21"
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; 			"vector 22"

// *LLLLHLLL 00001000 LLLLHLLL 00001000*; 		 "orig vector 25 PinList order"	
*00010000 LLLHLLLL 00010000LLLHLLLL *  TS01, AllPinsRev; "vector 25"  

*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; 	
*XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*; 			"Last vector comment"
" comment after the last vector "

}









