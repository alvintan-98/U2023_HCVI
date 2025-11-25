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
PinUsage "D_50M_Pins" = PD;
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
PinUsage "D_80M_Pins" = PD;
AliasMap DigMap_80M;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXX*;


$labelB


*XXXXXXXX XXXX*; "D_80M frame1"
*HLLLLLLL LLLL*; <rpt 2>
*LLHLLLLL LLLL*;
*LLLHLLLL LLLL*;
*LLLLHLLL HLLL*;
*LLLLLHLL LHLL*;
*LLLLLLHL LLHL*;

$labelB2
*LLLLLLLH LLLH*; <LoopA 14> "D_80M frame2"
*LLLLLLHL LLHL*;
*LLLLLHLL LHLL*;
*LLLLHLLL HLLL*;
*LLLHLLLL LLLL*;
*LLHLLLLL LLLL*;
*LHLLLLLL LLLL*;
*HLLLLLLL LLLL*; <EndLoopA>

*HHHHHHHH HHLL* ; <RPT 3200000>  "400,000 frames"

$labelG
*LHHHHHHH HHHH* ; "D_80M frame3"
*HLHHHHHH HHHH* ;
*HHLHHHHH HHHH* ;
*HHHLHHHH HHHH* ;
*HHHHLHHH LHHH* ;
*HHHHHLHH HLHH* ;
*HHHHHHLH HHLH* ;
*HHHHHHHL HHHL* ;

*HHHHHHLH HHLH* ;  "D_80M frame4"
*HHHHHLHH HLHH* ;
*HHHHLHHH LHHH* ;
*HHHLHHHH HHHH* ;
*HHLHHHHH HHHH* ;
 *HLHHHHHH HHHH* ;
*LHHHHHHH HHHH* ;
*HHHHHHHH HHHH* ;

$GlobalLH
*LLLLLLLL LLLL*;  "D_80M frame5"
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*LHHHHHHH HHHH*;
*HLHHHHHH HHHH*;
*HHLHHHHH HHHH*;
*HHHLHHHH HHHH*;
*HHHHLHHH LHHH*;

*HHHHHLHH HLHH* ; "D_80M frame6"
*HHHHHHLH HHLH* ;
*HHHHHHHL HHHL* ;
*HHHHHHLH HHLH* ;
*HHHHHLHH HLHH* ;
*HHHHLHHH LHHH* ;
*HHHLHHHH HHHH* ;
*HHLHHHHH HHHH* ;

*HHLHHLLH LLLL*; <RPT 1120000> "H4L,LLL fames"
*HHLHHLLH LLLL*; <RPT 1280000> "H6L,LLL fames"

$GlobalL2
*HLHHHHHH HHHH*; "D_80M frame7"
*LHHHHHHH HHHH*;
*XXXXXXXX XXXX*;
*HLLLLLLL LLLL*;
*LHLLLLLL LLLL*;
*LLHLLLLL LLLL*;
*LLLHLLLL LLLL*;
*LLLLHLLL HLLL*;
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
PinUsage "D_100M_Pins" = PD;
AliasMap DigMap_100M;
Default WaveformTable TS01;
Default Vector *XXXXXX*;


$LabelC
*LLLLLL*;  "D_100M frame H"
*LLLLLL*;
*LLLLLH*;
*LLLLHL*;
*LLLHLL*;
*LLHLLL*; < rpt 15>  "end frame H, start D_HLLM frame 2 @ count 5"


*LLLLLL* ; <RPT 4000000>  "400,000 frames"

$labelG
 
*HHHLHH* ;  "D_100M frame 3"
*HHLHHH* ;
*HLHHHH* ;
*LHHHHH* ;
*XXXXXX* ;
*HLLLLL* ;
*LHLLLL* ;
*LLHLLL* ;
*LLLHLL* ;
*LLLLHL* ;

$LabelC2
*LLLLLH* ;  "D_100M frame 4"
*LLLLLL* ;
*LLLLLL* ;
*LLLLLL* ;
*LLLLLH* ;
*LLLLHL* ;
*LLLHLL* ;
*LLHLLL* ;
*LHLLLL* ;
*HLLLLL* ;

*XXXXXX*; <Loop_cpu>  "D_100M frame 5"
*XXXXXX*;
*HLLLLL*;
*LHLLLL*;
*LLHLLL*;
*LLLHLL*;
*LLLLHL*;
*LLLLLH*;
*LLLLLL*;
*LLLLLL*;<EndLoop_Cpu>

*HHHLHH* ;  "D_100M fram e 6"
*HHLHHH* ;
*HLHHHH* ;
*LHHHHH* ;	
*XXXXXX* ;
*HLLLLL* ;
*LHLLLL* ;
*LLHLLL* ;
*LLLHLL* ;
*LLLLHL* ;

*HHHLLL* ; <RPT 1500000>  "150,000 frames"
*HHHLLL* ; <RPT 1500000>  "150,000 frames"

$GlobalL2
*LLLLLH*;  "D_100M frame 7"
*LLLLLL*;
*LLLLLL*;
*LLLLLL*;
*LLLLLH*;
*LLLLHL*;
*LLLHLL*;
*LLHLLL*;
*LHLLLL*;
*HLLLLL*;

/*
*LLLLLH*;  "D_100M frame 8"
*LLLLLL*;
*LLLLLL*;
*LLLLLL*;
*LLLLLH*;
*LLLLHL*;
*LLLHLL*;
*LLHLLL*;
*LHLLLL*;
*HLLLLL*;
*/

}




