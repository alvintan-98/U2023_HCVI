Unison:U1.0c:S5.3;

// This pattern is used to test the domain scoping. Domains should be scoped
// by the DomainName of and NameSpace.  Thus the same DomainName can contain
// different pins as long as it is in a unique PatSetup. This pattern has the
// contents of the Domains swapped from that of VPatA_MTD as follows:
//
//     Domain Name           Contents VPatA_MTD           Contents the pattern
//     D_50M                 D_50M_Pins                   D_200M_Pins
//     D_80M                 D_80M_Pins                   D_100M_Pins               
//     D_100M                D_100M_Pins                  D_80M_Pins
//     D_200M                D_200M_Pins                  D_50M_Pins

MTDPattern MTD_Pat1 {
    DomainGroup Tight_Grp1 {
        PeriodRatio = 5;
        Domain D_50M {
	    DomainRatio = 2;
	}
	Domain D_80M {
            DomainRatio = 4;
        }
        Domain D_100M {
            DomainRatio = 5;
        }
        Domain D_200M {
	    DomainRatio = 8;
        }
    }

    DomainGroup Tight_Grp2 {
        PeriodRatio = 1;
        Domain D_30M {
	    DomainRatio = 1;
        }
    }	
}	


Domain D_50M {

Comment = "

  PPPPPPPP PP
  00000000 00
  22222233 22
  45678901 23
 -------- ---
 D_200M_Pins
 -------- ---

";

Type Logic;
PinList = "D_200M_Pins";
PinUsage "D_200M_Pins" = FX;
PinUsage "D_200M_Pins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX*;


$LabelD
* XXXXXXXX*; "D_200M frame 1"
* 11111111*;
* 00000000*;
* XXXXXXXX*;
* XXXXXXXX*;
* 01111111*;
* 10111111*;
* 11011111*;
* 11101111*;
* 11110111*;
* 11111011*;
* 11111101*;
* 11111110*;
* 11111101*;
* 11111011*;
* 11110111*;
* 11101111*;
* 11011111*;
* 10111111*;
* 01111111*;
	  
$LabelD2
* XXXXXXXX*; "D_200M frame 2"
* 10000000*; 
* 01000000*;
* 00100000*;
* 00010000*;
* 00001000*;
* 00000100*;
* 00000010*;
* 00000001*;
* 00000010*;
* 00000100*;
* 00001000*;
* 00010000*;
* 00100000*;
* 01000000*;
* 10000000*;
* XXXXXXXX*;
* LHHHHHHH*;
* HLHHHHHH*;
* HHLHHHHH*;
	  
* HHHLHHHH* TS02; "D_200M frame 3"
* HHHHLHHH* TS02;
* HHHHHLHH* TS02;
* HHHHHHLH* TS02;
* HHHHHHHL* TS02;
* HHHHHHLH* TS02;
* HHHHHLHH* TS02;
* HHHHLHHH* TS02;
* HHHLHHHH* TS02;
* HHLHHHHH* TS02;
* HLHHHHHH* TS02;
* LHHHHHHH* TS02;
* XXXXXXXX* TS02;
* HLLLLLLL* TS02;
* LHLLLLLL* TS02;
* LLHLLLLL* TS02;
* LLLHLLLL* TS02;
* LLLLHLLL* TS02;
* LLLLLHLL* TS02;
* LLLLLHLL* TS02;
	  
* LLLLLLHL* TS02; "D_200M frame 4"
* LLLLLLLH* TS02;
* LLLLLLHL* TS02; 
* LLLLLHLL* TS02;
* LLLLHLLL* TS02;
* LLLHLLLL* TS02;
* LLHLLLLL* TS02;
* LHLLLLLL* TS02;
* HLLLLLLL* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
* XXXXXXXX* TS02;
	  
* XXXXXXXX*; "D_200M frame 5"
* XXXXXXXX*;
* XXXXXXXX*;
* XXXXXXXX*;
* XXXXXXXX*;
* XXXXXXXX*;
* XXXXXXXX*; 
* 11111011*;
* 11111101*;
* 11111110*;
* 11111101*;
* 11111011*;
* 11110111*;
* 11101111*;
* 11011111*;
* 10111111*;
* 01111111*;
* XXXXXXXX*;
* 10000000*;
* 01000000*;
	  
* 00100000* TS03; "D_200M frame 6"
* 00010000* TS03;
* 00001000* TS03;
* 00000100* TS03;
* 00000010* TS03;
* 00000001* TS03;
* 00000010* TS03;
* 00000100* TS03;
* 00001000* TS03;
* 00010000* TS03;
* 00100000* TS03;
* 01000000* TS03;
* 10000000* TS03;
* XXXXXXXX* TS03;
* LHHHHHHH* TS03;
* HLHHHHHH* TS03;
* HHLHHHHH* TS03;
* HHHLHHHH* TS03;
* HHHHLHHH* TS03;
* HHHHHLHH* TS03;
	  
* HHHHHHLH*; "D_200M frame 7"
* HHHHHHHL*;
* HHHHHHLH*;
* HHHHHLHH*;
* HHHHLHHH*;
* HHHLHHHH*;
* HHLHHHHH*;
* HLHHHHHH*;
* LHHHHHHH*;
* XXXXXXXX*;
* HLLLLLLL*;
* LHLLLLLL*;
* LLHLLLLL*;
* LLLHLLLL*;
* LLLLHLLL*;
* LLLLLHLL*;
* LLLLLLHL*;
* LLLLLLLH*;
* LLLLLLHL*;
* LLLLLHLL*;

}

Domain D_80M {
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
PinUsage "D_100M_Pins" = FX;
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

Domain D_100M {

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
PinUsage "D_80M_Pins" = FX;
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

Domain D_200M {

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
PinUsage "D_50M_Pins" = FX;
PinUsage "D_50M_Pins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXX*; 


$LabelA
*XXXX*; "D_50M frame 1"
*HHHH*;
*LLLL*; <rpt 3> 

*LHHH*; "D_50M frame 2"
*HLHH*;
*HHLH*;
*HHHL*;
*HHHH*;

$LabelA2
*HHHH* TS02; <rpt 5> "D_50M frame 3"

*HHHH* TS02; "D_50M frame 4"
*HHHL* TS02;
*HHLH* TS02;
*HLHH* TS02;
*LHHH* TS02;

*XXXX*; "D_50M frame 5"
*HLLL*;
*LHLL*;
*LLHL*;
*LLLH*;
 
*LLLL* TS03;  "D_50M frame 6"
*LLLL* TS03;
*LLLL* TS03;
*LLLL* TS03;
*LLLL* TS03;

*LLLL*; "D_50M frame 7"
*LLLH*;
*LLHL*;
*LHLL*;
*HLLL*;





}



Domain D_30M {

Type Logic;
PinList = "D_30M_Pins";

PinList = "D_30M_Pins";
PinUsage "D_30M_Pins" = FX;
PinUsage "D_30M_Pins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable WTS01;
Default Vector *XX*;

$LabelE
* XX *;  "frame 1"
* HH * TS021; "frame 2"
* LL *;  "frame 3"
* XX *;  "frame 4"
}
