Unison:U1.0c:S5.3;

MTDPattern USeqPat_MTD {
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
        Domain D_200M {
	    DomainRatio = 2;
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
DataRatio 1 = "D_50M_DR1_Pins";
DataRatio 4 = "D_50M_DR2_Pins";
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XX XXXXXXXX*; 


$LabelA
*XX XXXXXXXX*; "D_50M frame 1"
*HH HHHHHHHH*;
*LL LLLLLLLL*; <rpt 3> 

*LH HHHHHHHH*; "D_50M frame 2"
*HL HHHHHHHH*;
*HH LHLHLHLH*;
*HH HLHLHLHL*;
*HH HHHHHHHH*;

$LabelA2
*HH HHHHHHHH* TS02; <rpt 5> "D_50M frame 3"

*HH HHHHHHHH* TS02; "D_50M frame 4"
*HH HLHLHLHL* TS02;
*HH LHLHLHLH* TS02;
*HL HHHHHHHH* TS02;
*LH HHHHHHHH* TS02;

*XX XXXXXXXX*; "D_50M frame 5"
*HL LLLLLLLL*;
*LH LLLLLLLL*;
*LL HLHLHLHL*;
*LL LHLHLHLH*;
 
*LL LLLLLLLL* TS03;  "D_50M frame 6"
*LL LLLLLLLL* TS03;
*LL LLLLLLLL* TS03;
*LL LLLLLLLL* TS03;
*LL LLLLLLLL* TS03;

*LL LLLLLLLL*; "D_50M frame 7"
*LL LHLHLHLH*;
*LL HLHLHLHL*;
*LH LLLLLLLL*;
*HL LLLLLLLL*;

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
AliasMap LTXC_DigMap;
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
*00000001 LLLH*; "D_80M frame2"
*00000010 LLHL*;
*00000100 LHLL*;
*00001000 HLLL*;
*00010000 LLLL*;
*00100000 LLLL*;
*01000000 LLLL*;
*10000000 LLLL*;

*01111111 HHHH* TS02; "D_80M frame3"
*10111111 HHHH* TS02;
*11011111 HHHH* TS02;
*11101111 HHHH* TS02;
*11110111 LHHH* TS02;
*11111011 HLHH* TS02;
*11111101 HHLH* TS02;
*11111110 HHHL* TS02;

*11111101 HHLH* TS02;  "D_80M frame4"
*11111011 HLHH* TS02;
*11110111 LHHH* TS02;
*11101111 HHHH* TS02;
*11011111 HHHH* TS02;
 *10111111 HHHH* TS02;
*01111111 HHHH* TS02;
*11111111 HHHH* TS02;

*00000000 LLLL*;  "D_80M frame5"
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*01111111 HHHH*;
*10111111 HHHH*;
*11011111 HHHH*;
*11101111 HHHH*;
*11110111 LHHH*;

*11111011 HLHH* TS03; "D_80M frame6"
*11111101 HHLH* TS03;
*11111110 HHHL* TS03;
*11111101 HHLH* TS03;
*11111011 HLHH* TS03;
*11110111 LHHH* TS03;
*11101111 HHHH* TS03;
*11011111 HHHH* TS03;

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
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXX*;


$LabelC
*LLLLLL*;  "D_100M frame 1"
*LLLLLL*;
*LLLLLH*;
*LLLLHL*;
*LLLHLL*;
*LLHLLL*; < rpt 15>  "end frame 1, start D_100M frame 2 @ count 5"

 
*111011* TS02;  "D_100M frame 3"
*110111* TS02;
*101111* TS02;
*011111* TS02;
*XXXXXX* TS02;
*100000* TS02;
*010000* TS02;
*001000* TS02;
*000100* TS02;
*000010* TS02;

$LabelC2
*000001* TS02;  "D_100M frame 4"
*000000* TS02;
*000000* TS02;
*000000* TS02;
*000001* TS02;
*000010* TS02;
*000100* TS02;
*001000* TS02;
*010000* TS02;
*100000* TS02;

*XXXXXX*;  "D_100M frame 5"
*XXXXXX*;
*100000*;
*010000*;
*001000*;
*000100*;
*000010*;
*000001*;
*000000*;
*000000*;

*111011* TS03;  "D_100M frame 6"
*110111* TS03;
*101111* TS03;
*011111* TS03;	
*XXXXXX* TS03;
*100000* TS03;
*010000* TS03;
*001000* TS03;
*000100* TS03;
*000010* TS03;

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

Domain D_200M {
Comment = "

  PPPPPPPP PP
  00000000 00
  22222233 22
  45678901 23
 -------- ---
 D_200M_Pins
 -------- ---

";

Type USeq;
PinList = "D_200M_Pins";
PinUsage "D_200M_Pins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX*;
USeqPins mspgPins = "D_200M_Pins_Ins";


$useq1Sub
* XXXX* TS01, mspgPins;    <USEQ 200>   "start of uSequencer 1"    
* 1111* TS01, mspgPins; 					    
* 0000* TS01, mspgPins; 					    
* XXXX* TS01, mspgPins; 					    
* XXXX* TS01, mspgPins; 					    
* 0111* TS01, mspgPins; 					    
* 1011* TS01, mspgPins; 					    
* 1101* TS01, mspgPins; 					    
* 1110* TS01, mspgPins;                                           
* 1111* TS01, mspgPins;  					    
* 1111* TS01, mspgPins; 					    
* 1111* TS01, mspgPins;  <RPT 100>				    
* 1111* TS01, mspgPins;  					    
* 1111* TS01, mspgPins; 					    
* 1111* TS01, mspgPins;  
* 1111* TS01, mspgPins; 					    
* 1110* TS01, mspgPins;  <ret>				    
* 1101* TS01, mspgPins;                                           
* 1011* TS01, mspgPins; 					    
* 0111* TS01, mspgPins; <USEQ_END>    "end of uSequencer 1"      					    
	     					    
$useq2Sub                                              
* XXXX* mspgPins;  <USEQ 300>					    
* 1000* mspgPins; 					    
* 0100* mspgPins; 					    
* 0010* mspgPins; 					    
* 0001* mspgPins;  <USEQ_END>    "end of uSequencer 2"      
$useq3Sub
* 0000* mspgPins;  <USEQ 301>
* 0000* mspgPins;
* 0000* mspgPins;
* 0000* mspgPins;
* 0000* mspgPins;
* 0000* mspgPins;
* 0000* mspgPins;
* 0001* mspgPins;
* 0010* mspgPins;
* 0100* mspgPins;
* 1000* mspgPins;
* XXXX* mspgPins;
* LHHH* mspgPins;
* HLHH* mspgPins;
* HHLH* mspgPins; <USEQ_END>
	  
$useq4Sub
* HHHL* TS02, mspgPins; <USEQ 200>  "D_200M frame 3"
* HHHH* TS02, mspgPins;
* HHHH* TS02, mspgPins;
* HHHH* TS02, mspgPins;
* HHHH* TS02, mspgPins;
* HHHH* TS02, mspgPins;
* HHHH* TS02, mspgPins;
* HHHH* TS02, mspgPins;
* HHHL* TS02, mspgPins;
* HHLH* TS02, mspgPins;
* HLHH* TS02, mspgPins;
* LHHH* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* HLLL* TS02, mspgPins;
* LHLL* TS02, mspgPins;
* LLHL* TS02, mspgPins;
* LLLH* TS02, mspgPins;
* LLLL* TS02, mspgPins;
* LLLL* TS02, mspgPins;
* LLLL* TS02, mspgPins; 
      
* LLLL* TS02, mspgPins; "D_200M frame 4"
* LLLL* TS02, mspgPins;
* LLLL* TS02, mspgPins; 
* LLLL* TS02, mspgPins;
* LLLL* TS02, mspgPins;
* LLLH* TS02, mspgPins;
* LLHL* TS02, mspgPins;
* LHLL* TS02, mspgPins;
* HLLL* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins;
* XXXX* TS02, mspgPins; <USEQ_END>
	  
$useq5Sub
* XXXX* mspgPins; <USEQ 200> "D_200M frame 5"
* XXXX* mspgPins;
* XXXX* mspgPins;
* XXXX* mspgPins;
* XXXX* mspgPins;
* XXXX* mspgPins;
* XXXX* mspgPins; 
* 1111* mspgPins;
* 1111* mspgPins;
* 1111* mspgPins;
* 1111* mspgPins;
* 1111* mspgPins;
* 1111* mspgPins;
* 1110* mspgPins;
* 1101* mspgPins;
* 1011* mspgPins;
* 0111* mspgPins;
* XXXX* mspgPins;
* 1000* mspgPins;
* 0100* mspgPins; <USEQ_END>
	  
$useq6Sub
* 0010* TS03, mspgPins; <USEQ 400> "D_200M frame 6"
* 0001* TS03, mspgPins;
* 0000* TS03, mspgPins;
* 0000* TS03, mspgPins;
* 0000* TS03, mspgPins;
* 0000* TS03, mspgPins;
* 0000* TS03, mspgPins;
* 0000* TS03, mspgPins;
* 0000* TS03, mspgPins;
* 0001* TS03, mspgPins;
* 0010* TS03, mspgPins;
* 0100* TS03, mspgPins;
* 1000* TS03, mspgPins;
* XXXX* TS03, mspgPins;
* LHHH* TS03, mspgPins;
* HLHH* TS03, mspgPins;
* HHLH* TS03, mspgPins;
* HHHL* TS03, mspgPins;
* HHHH* TS03, mspgPins;
* HHHH* TS03, mspgPins; <USEQ_END>
	  
$useq7Sub
* HHHH* mspgPins; <USEQ 200> "D_200M frame 7"
* HHHH* mspgPins;
* HHHH* mspgPins;
* HHHH* mspgPins;
* HHHH* mspgPins;
* HHHL* mspgPins;
* HHLH* mspgPins;
* HLHH* mspgPins;
* LHHH* mspgPins;
* XXXX* mspgPins;
* HLLL* mspgPins;
* LHLL* mspgPins;
* LLHL* mspgPins;
* LLLH* mspgPins;
* LLLL* mspgPins;
* LLLL* mspgPins;
* LLLL* mspgPins;
* LLLL* mspgPins;
* LLLL* mspgPins;
* LLLL* mspgPins; <USEQ_END>
}












