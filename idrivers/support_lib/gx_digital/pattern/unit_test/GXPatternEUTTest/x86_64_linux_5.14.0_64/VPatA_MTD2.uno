Unison:U1.0c:S5.3;


MTDPattern MTD_Pat2 {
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

*HHLL* ; <RPT 2000000>  "400,000 frames"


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

*HHLL* ; <RPT 1500000>  "300,000 frames"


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
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXX*;


$labelB


*XXXXXXXX XXXX*; "D_80M frame1"
*10000000 LLLL*; <rpt 2>
*00100000 LLLL*;
*00010000 LLLL*;
*00001000 HLLL*;
*00000100 LHLL*;
*00000010 LLHL*;

$labelB2
*00000001 LLLH*; <LoopA 14> "D_80M frame2"
*00000010 LLHL*;
*00000100 LHLL*;
*00001000 HLLL*;
*00010000 LLLL*;
*00100000 LLLL*;
*01000000 LLLL*;
*10000000 LLLL*; <EndLoopA>

*11111111 HHLL* ; <RPT 3200000>  "400,000 frames"

$labelG
*01111111 HHHH* ; "D_80M frame3"
*10111111 HHHH* ;
*11011111 HHHH* ;
*11101111 HHHH* ;
*11110111 LHHH* ;
*11111011 HLHH* ;
*11111101 HHLH* ;
*11111110 HHHL* ;

*11111101 HHLH* ;  "D_80M frame4"
*11111011 HLHH* ;
*11110111 LHHH* ;
*11101111 HHHH* ;
*11011111 HHHH* ;
 *10111111 HHHH* ;
*01111111 HHHH* ;
*11111111 HHHH* ;

$GlobalL1
*00000000 LLLL*;  "D_80M frame5"
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*01111111 HHHH*;
*10111111 HHHH*;
*11011111 HHHH*;
*11101111 HHHH*;
*11110111 LHHH*;

*11111011 HLHH* ; "D_80M frame6"
*11111101 HHLH* ;
*11111110 HHHL* ;
*11111101 HHLH* ;
*11111011 HLHH* ;
*11110111 LHHH* ;
*11101111 HHHH* ;
*11011111 HHHH* ;

*11011001 LLLL*; <RPT 1120000> "140,000 fames"
*11011001 LLLL*; <RPT 1280000> "160,000 fames"

$GlobalL2
*10111111 HHHH*; "D_80M frame7"
*01111111 HHHH*;
*XXXXXXXX XXXX*;
*10000000 LLLL*;
*01000000 LLLL*;
*00100000 LLLL*;
*00010000 LLLL*;
*00001000 HLLL*;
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


*LLLLLL* ; <RPT 4000000>  "400,000 frames"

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

*111000* ; <RPT 1500000>  "150,000 frames"
*111000* ; <RPT 1500000>  "150,000 frames"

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




