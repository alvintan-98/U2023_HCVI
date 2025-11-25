Unison:U1.0c:S5.3;


MTDPattern Kap_MTD {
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


Type Kap;
PinList = "D_50M_Pins";
PinUsage "D_50M_Pins" = GX;
AliasMap DigMap_50M;
Default WaveformTable TS02;
Default Vector *XXXX*; 


*XXXX*; <rpt 10> "D_50M frame 1"
*XXXX*;
*XXXX*; <rpt 3> 

*XXXX*; "D_50M frame 2"
*XXXX*;
*XXXX*;
*XXXX*;
*XXXX*;

*XXXX* ; <rpt 5> "D_50M frame 3"

*XXXX* ; "D_50M frame 4"
*XXXX* ;
*XXXX* ;
*XXXX* ;
*XXXX* ;

*XXXX*; <LoopA 10> "D_50M frame 5"
*XXXX*;
*XXXX*;
*XXXX*;
*XXXX*; <EndLoopA>
 
*XXXX* ;  "D_50M frame 6"
*XXXX* ;
*XXXX* ;
*XXXX* ;
*XXXX* ;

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
  
Type Kap;
PinList = "D_80M_Pins";
PinUsage "D_80M_Pins" = GX;
AliasMap DigMap_80M;
Default WaveformTable TS02;
Default Vector *XXXXXXXX XXXX*;




*00000000 XXXX*; "D_80M frame1"
*10000000 XXXX*; <rpt 2>
*00100000 XXXX*;
*00010000 XXXX*;
*00001000 XXXX*;
*00000100 XXXX*;
*00000010 XXXX*;

*00000001 XXXX*; <LoopA 10> "D_80M frame2"
*00000010 XXXX*;
*00000100 XXXX*;
*00001000 XXXX*;
*00010000 XXXX*;
*00100000 XXXX*;
*01000000 XXXX*;
*10000000 XXXX*; <EndLoopA>

*01111111 XXXX* ; "D_80M frame3"
*10111111 XXXX* ;
*11011111 XXXX* ;
*11101111 XXXX* ;
*11110111 XXXX* ;
*11111011 XXXX* ;
*11111101 XXXX* ;
*11111110 XXXX* ;

*11111101 XXXX* ;  "D_80M frame4"
*11111011 XXXX* ;
*11110111 XXXX* ;
*11101111 XXXX* ;
*11011111 XXXX* ;
*10111111 XXXX* ;
*01111111 XXXX* ;
*11111111 XXXX* ;

*00000000 XXXX*;  "D_80M frame5"
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*01111111 XXXX*;
*10111111 XXXX*;
*11011111 XXXX*;
*11101111 XXXX*;
*11110111 XXXX*;

*11111011 XXXX* ; "D_80M frame6"
*11111101 XXXX* ;
*11111110 XXXX* ;
*11111101 XXXX* ;
*11111011 XXXX* ;
*11110111 XXXX* ;
*11101111 XXXX* ;
*11011111 XXXX* ;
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

Type Kap;
PinList = "D_100M_Pins";
PinUsage "D_100M_Pins" = GX;
AliasMap DigMap_100M;
Default WaveformTable TS02;
Default Vector *XXXXXX*;


*000000*;  "D_100M frame 1"
*000000*;
*000001*;
*000010*;
*000011*;
*000100*; < rpt 15>  "end frame 1, start D_100M frame 2 @ count 5"

 
*111011* ;   "D_100M frame 3"
*110111* ;
*101111* ;
*011111* ;
*000000* ;
*100000* ;
*010000* ;
*001000* ;
*000100* ;
*000010* ; 

*000001* ;  <LoopA 10> "D_100M frame 4"
*000000* ;
*000000* ;
*000000* ;
*000001* ;
*000010* ;
*000100* ;
*001000* ;
*010000* ;
*100000* ; <EndLoopA>

*000000*;  "D_100M frame 5"
*000000*;
*100000*;
*010000*;
*001000*;
*000100*;
*000010*;
*000001*;
*000000*;
*000000*;

*111011* ;  "D_100M fram e 6"
*110111* ;
*101111* ;
*011111* ;	
*000000* ;
*100000* ;
*010000* ;
*001000* ;
*000100* ;
*000010* ;


}












