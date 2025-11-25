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
PinUsage "D_50M_Pins" = PD;
AliasMap DigMap_50M;
Default WaveformTable TS02;
Default Vector *XXXX*; 


*XXXX*; "D_50M frame 1"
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
PinUsage "D_80M_Pins" = PD;
AliasMap DigMap_80M;
Default WaveformTable TS02;
Default Vector *XXXXXXXX XXXX*;




*XXXXXXXX XXXX*; "D_80M frameH"
*XXXXXXXX XXXX*; <rpt 2>
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
          
*XXXXXXXX XXXX*; <LoopA 10> "D_80M frame2"
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*; <EndLoopA>
          
*XXXXXXXX XXXX* ; "D_80M frame3"
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
          
*XXXXXXXX XXXX* ;  "D_80M frame4"
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
          
*XXXXXXXX XXXX*;  "D_80M frame5"
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
*XXXXXXXX XXXX*;
          
*XXXXXXXX XXXX* ; "D_80M frame6"
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;
*XXXXXXXX XXXX* ;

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
PinUsage "D_100M_Pins" = PD;
AliasMap DigMap_100M;
Default WaveformTable TS02;
Default Vector *XXXXXX*;


*XXXXXX*;  "D_100M frame H"
*XXXXXX*;
*XXXXXX*;
*XXXXXX*;
*XXXXXX*;
*XXXXXX*; < rpt 15>  "end frame H, start D_HLLM frame 2 @ count 5"
       
       
*XXXXXX* ;   "D_100M frame 3"
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ; 
       
*XXXXXX* ;  <LoopA 10> "D_100M frame 4"
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ; <EndLoopA>
       
*XXXXXX*;  "D_100M frame 5"
*XXXXXX*;
*XXXXXX*;
*XXXXXX*;
*XXXXXX*;
*XXXXXX*;
*XXXXXX*;
*XXXXXX*;
*XXXXXX*;
*XXXXXX*;
       
*XXXXXX* ;  "D_100M fram e 6"
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;	
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;
*XXXXXX* ;

}












