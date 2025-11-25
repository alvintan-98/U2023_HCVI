Unison:U1.0c:S5.3;


MTDPattern MTD_Pat1 {
    DomainGroup Tight_Grp1 {
        PeriodRatio = 5;
        Domain D_50M {
	    DomainRatio = 8;
	}
	Domain D_80M {
            DomainRatio = 5;
        }
        Domain D_100M {
            DomainRatio = 4;
        }
    }
}	


Domain D_50M {

/*
Comment = "

 PPPP
 0000 
 0011 
 8901 
 -------- 
 D_50M_Pins
 -------- 

";
*/


Type Logic;
PinList = "D_50M_Pins";
PinUsage "D_50M_Pins" = GX;
AliasMap DigMap_50M;
Default WaveformTable TS01;
Default Vector *XXXX*; 


$LabelA
*XXXX*; "D_50M frame 1"
*HHHH*;
*LLLL*; <rpt 3> 

*LHHH*; "D_50M frame 2"
*HLHH*;
*HHLH*; <FAIL_SEQF>
*HHHL*;
*HHHH*;

$LabelA2
*HHHH* ; <rpt 5> "D_50M frame 3"

*HHHH* ; "D_50M frame 4"
*HHHL* ;
*HHLH* ;
*HLHH* ;
*LHHH* ;

$GlobalL1
*XXXX*; <CLoopA 14> "D_50M frame 5"
*HLLL*;
*LHLL*;
*LLHL*;
*LLLH*; <CEndLoopA F1>
 
*LLLL* ;  "D_50M frame 6"
*LLLL* ;
*LLLL* ;
*LLLL* ;
*LLLL* ;

*HHLL* ; <RPT 1100000>  "220,000 frames"


$GlobalL2
*LLLL*; "D_50M frame 7"
*LLLH*;
*LLHL*;
*LHLL*;
*HLLL*;

}

Domain D_80M {
/*

Comment = "

 PPPPPPPP PPPP 
 00000000 0000 
 00000000 1111 
 01234567 2345 
 -------- -----
 D_80M_Pins
 -------- -----

";

*/
  
Type Logic;
PinList = "D_80M_Pins";
PinUsage "D_80M_Pins" = GX;
AliasMap DigMap_80M;
Default SubsetPins = "D_80M_Pins-P014-P015";
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXX*;


$labelB


*XXXXXXXX XX*; "D_80M frame1"
*10000000 LL*; <rpt 2>
*00100000 LL*;
*00010000 LL*;
*00001000 HL*;
*00000100 LH*;
*00000010 LL*;

$labelB2
*00000001 LL*; <LoopA 14> "D_80M frame2"
*00000010 LL*;
*00000100 LH*;
*00001000 HL*;
*00010000 LL*;
*00100000 LL*;
*01000000 LL*;
*10000000 LL*; <EndLoopA>

$labelG
*01111111 HH* ; "D_80M frame3"
*10111111 HH* ;
*11011111 HH* ;
*11101111 HH* ;
*11110111 LH* ;
*11111011 HL* ;
*11111101 HH* ;
*11111110 HH* ;

*11111101 HH* ;  "D_80M frame4"
*11111011 HL* ;
*11110111 LH* ;
*11101111 HH* ;
*11011111 HH* ;
 *10111111 HH* ;
*01111111 HH* ;
*11111111 HH* ;

$GlobalL1
*00000000 LL*;  "D_80M frame5"
*XXXXXXXX XX*;
*XXXXXXXX XX*;
*01111111 HH*;
*10111111 HH*;
*11011111 HH*;
*11101111 HH*;
*11110111 LH*;

*11111011 HL* ; "D_80M frame6"
*11111101 HH* ;
*11111110 HH* ;
*11111101 HH* ;
*11111011 HL* ;
*11110111 LH* ;
*11101111 HH* ;
*11011111 HH* ;

*11011001 LL*; <RPT 1760000> "220,000 fames"

$GlobalL2
*10111111 HH*; "D_80M frame7"
*01111111 HH*;
*XXXXXXXX XX*;
*10000000 LL*;
*01000000 LL*;
*00100000 LL*;
*00010000 LL*;
*00001000 HL*;
}

Domain D_100M {
Comment = "

 PPPPPP
 000000
 111122
 678901
 -------- --
 D_100M_Pins
 -------- --

";

Type Logic;
PinList = "D_100M_Pins";
PinUsage "D_100M_Pins" = GX;
AliasMap DigMap_100M;
Default WaveformTable TS01;
Default Vector *XXXXXX*;


$LabelC
*LLLLLL*;  "D_100M frame 1"
*LLLLLL*;
*LLLLLH*;
*LLLLHL*;
*LLLHLL*;
*LLHLLL*; < rpt 15>  "end frame 1, start D_100M frame 2 @ count 5"

$labelG
 
*111011* ;  "D_100M frame 3"
*110111* ;
*101111* ;
*011111* ;
*XXXXXX* ;
*100000* ;
*010000* ;
*001000* ;
*000100* ;
*000010* ;

$LabelC2
*000001* ;  "D_100M frame 4"
*000000* ;
*000000* ;
*000000* ;
*000001* ;
*000010* ;
*000100* ;
*001000* ;
*010000* ;
*100000* ;

*XXXXXX*; <Loop_cpu>  "D_100M frame 5"
*XXXXXX*;
*100000*;
*010000*;
*001000*;
*000100*;
*000010*;
*000001*;
*000000*;
*000000*;<EndLoop_Cpu>

*111011* ;  "D_100M fram e 6"
*110111* ;
*101111* ;
*011111* ;	
*XXXXXX* ;
*100000* ;
*010000* ;
*001000* ;
*000100* ;
*000010* ;

*111000* ; <RPT 2200000>  "220,000 frames"

$GlobalL2
*000001*;  "D_100M frame 7"
*000000*;
*000000*;
*000000*;
*000001*;
*000010*;
*000100*;
*001000*;
*010000*;
*100000*;

/*
*000001*;  "D_100M frame 8"
*000000*;
*000000*;
*000000*;
*000001*;
*000010*;
*000100*;
*001000*;
*010000*;
*100000*;
*/

}




