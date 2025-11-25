Unison:U1.0c:S5.3;


MTDPattern MTD_Pat1 {
    DomainGroup Tight_Grp1 {
        PeriodRatio = 1;
        Domain D_80M {
	    DomainRatio = 5;
	}
	Domain D_400M {
            DomainRatio = 1;
        }
    }
}	


Domain D_80M {


Type Logic;
PinList = "OutPins"; 
PinUsage "OutPins" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;
Default Vector *XXXXXXXX*;

/*

Comment = "

   PPPPPPPP 
   00000000 
   00000000 
   01234567 

";

*/

  *HLLLLLLL* T0;
  *LHLLLLLL* T0;
  *LLHLLLLL* T0;
  *LLLHLLLL* T0;
  *LLLLHLLL* T0;
  *LLLLLHLL* T0;
  *LLLLLLHL* T0; <rpt 50>
  *LLLLLLLH* T0;
  *LLLLLLHL* T0; <rpt 43>
  *LLLLLHLL* T0;
  *LLLLHLLL* T0;
  *LLLHLLLL* T0;
  *LLHLLLLL* T0; <rpt 1220>
  *HHLLLLLL* T0;
  *LHHHHHHH* T0;
  *HLHHHHHH* T0; <rpt 450604>
  *HHLHHHHH* T0;
  *HHHLHHHH* T0;
  *HHHHLHHH* T0;
  *HHHHHLHH* T0; <rpt 22201>
  *HHHHHHLH* T0; 
  *HHHHHHHL* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0; 
  *HHLHHHHH* T0; 
  *HLHHHHHH* T0; 
  *LHHHHHHH* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLHH* T0; 
  *LLLLLHLL* T0; 
  *LLLLLHLH* T0; 
  *LLLLLHHL* T0; 
  *LLLLLHHH* T0; 
  *LLLLHLLL* T0; 
  *LLLLHLLH* T0; 
  *LLLLHLHL* T0; 
  *LLLLHLHH* T0; 
  *LLLLHHLL* T0; 
  *LLLLHHLH* T0; 
  *LLLLHHHL* T0; 
  *LLLLHHHH* T0; 
  *LLLHLLLL* T0; 
  *LLLHLLLH* T0; 
  *LLLHLLHL* T0; 
  *LLLHLLHH* T0; 
  *LLLHLHLL* T0; 
  *LLLHLHLH* T0; 
  *LLLHLHHL* T0; 
  *LLLHLHHH* T0; 
  *LLLHHLLL* T0; 
  *LLLHHLLH* T0; 
  *LLLHHLHL* T0; 
  *LLLHHLHH* T0; 
  *LLLHHHLL* T0; 
  *LLLHHHLH* T0; 
  *LLLHHHHL* T0; 
  *LLLHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLHLLL* T0; 
  *LLLLLHLL* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLHLL* T0; 
  *LLLLHLLL* T0; 
  *LLLHLLLL* T0; 
  *LLHLLLLL* T0; 
  *HHLLLLLL* T0; 
  *LHHHHHHH* T0; 
  *HLHHHHHH* T0; 
  *HHLHHHHH* T0; 
  *HHHLHHHH* T0; 
  *HHHHLHHH* T0; 
  *HHHHHLHH* T0; 
  *HHHHHHLH* T0; 
  *HHHHHHHL* T0; 
  *HHHHHHLH* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0; 
  *HHLHHHHH* T0; 
  *HLHHHHHH* T0; 
  *LHHHHHHH* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLHH* T0; 
  *LLLLLHLL* T0; 
  *LLLLLHLH* T0; 
  *LLLLLHHL* T0; 
  *LLLLLHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0; 
  *HHLHHHHH* T0; 
  *HLHHHHHH* T0; 
  *LHHHHHHH* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLHH* T0; 
  *LLLLLHLL* T0; 
  *LLLLLHLH* T0; 
  *LLLLLHHL* T0; 
  *LLLLLHHH* T0; 
  *LLLLHLLL* T0; 
  *LLLLHLLH* T0; 
  *LLLLHLHL* T0; 
  *LLLLHLHH* T0; 
  *LLLLHHLL* T0; 
  *LLLLHHLH* T0; 
  *LLLLHHHL* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0; 
  *HHLHHHHH* T0; 
  *HLHHHHHH* T0; 
  *LHHHHHHH* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLHH* T0; 
  *LLLLLHLL* T0; 
  *LLLLLHLH* T0; 
  *LLLLLHHL* T0; 
  *LLLLLHHH* T0; 
  *LLLLHLLL* T0; 
  *LLLLHLLH* T0; 
  *LLLLHLHL* T0; 
  *LLLLHLHH* T0; 
  *LLLLHHLL* T0; 
  *LLLLHHLH* T0; 
  *LLLLHHHL* T0; 
  *LLLLHHHH* T0; 
  *LLLHLLLL* T0; 
  *LLLHLLLH* T0; 
  *LLLHLLHL* T0; 
  *LLLHLLHH* T0; 
  *LLLHLHLL* T0; 
  *LLLHLHLH* T0; 
  *LLLHLHHL* T0; 
  *LLLHLHHH* T0; 
  *LLLHHLLL* T0; 
  *LLLHHLLH* T0; 
  *LLLHHLHL* T0; 
  *LLLHHLHH* T0; 
  *LLLHHHLL* T0; 
  *LLLHHHLH* T0; 
  *LLLHHHHL* T0; 
  *LLLHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLHHHH* T0; 
  *LLLHLLLL* T0; 
  *LLLHLLLH* T0; 
  *LLLHLLHL* T0; 
  *LLLHLLHH* T0; 
  *LLLHLHLL* T0; 
  *LLLHLHLH* T0; 
  *LLLHLHHL* T0; 
  *LLLHLHHH* T0; 
  *LLLHHLLL* T0; 
  *LLLHHLLH* T0; 
  *LLLHHLHL* T0; 
  *LLLHHLHH* T0; 
  *LLLHHHLL* T0; 
  *LLLHHHLH* T0; 
  *LLLHHHHL* T0; 
  *LLLHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0; 
  *HHLHHHHH* T0; 
  *HLHHHHHH* T0; 
  *LHHHHHHH* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLHH* T0; 
  *LLLLLHLL* T0; 
  *LLLLLHLH* T0; 
  *LLLLLHHL* T0; 
  *LLLLLHHH* T0; 
  *LLLLHLLL* T0; 
  *LLLLHLLH* T0; 
  *LLLLHLHL* T0; 
  *LLLLHLHH* T0; 
  *LLLLHHLL* T0; 
  *LLLLHHLH* T0; 
  *LLLLHHHL* T0; 
  *LLLLHHHH* T0; 
  *LLLHLLLL* T0; 
  *LLLHLLLH* T0; 
  *LLLHLLHL* T0; 
  *LLLHLLHH* T0; 
  *LLLHLHLL* T0; 
  *LLLHLHLH* T0; 
  *LLLHLHHL* T0; 
  *LLLHLHHH* T0; 
  *LLLHHLLL* T0; 
  *LLLHHLLH* T0; 
  *LLLHHLHL* T0; 
  *LLLHHLHH* T0; 
  *LLLHHHLL* T0; 
  *LLLHHHLH* T0; 
  *LLLHHHHL* T0; 
  *LLLHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0; 
  *HHLHHHHH* T0; 
  *HLHHHHHH* T0; 
  *LHHHHHHH* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLHH* T0; 
  *LLLLLHLL* T0; 
  *LLLLLHLH* T0; 
  *LLLLLHHL* T0; 
  *LLLLLHHH* T0; 
  *LLLLHLLL* T0; 
  *LLLLHLLH* T0; 
  *LLLLHLHL* T0; 
  *LLLLHLHH* T0; 
  *LLLLHHLL* T0; 
  *LLLLHHLH* T0; 
  *LLLLHHHL* T0; 
  *LLLLHHHH* T0; 
  *LLLHLLLL* T0; 
  *LLLHLLLH* T0; 
  *LLLHLLHL* T0; 
  *LLLHLLHH* T0; 
  *LLLHLHLL* T0; 
  *LLLHLHLH* T0; 
  *LLLHLHHL* T0; 
  *LLLHLHHH* T0; 
  *LLLHHLLL* T0; 
  *LLLHHLLH* T0; 
  *LLLHHLHL* T0; 
  *LLLHHLHH* T0; 
  *LLLHHHLL* T0; 
  *LLLHHHLH* T0; 
  *LLLHHHHL* T0; 
  *LLLHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *LLLLLLLL* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *HHHHHHHH* T0; 
  *LLLLLLLL* T0; 
  *HHHHHLHH* T0; 
  *HHHHHHLH* T0; 
  *HHHHHHHL* T0; 
  *HHHHHHLH* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0; 
  *HHLHHHHH* T0; 
  *HLHHHHHH* T0; 
  *LHHHHHHH* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLHH* T0; 
  *LLLLLHLL* T0; 
  *LLLLLHLH* T0; 
  *LLLLLHHL* T0; 
  *LLLLLHHH* T0; 
  *LLLLHLLL* T0; 
  *LLLLHLLH* T0; 
  *LLLLHLHL* T0; 
  *LLLLHLHH* T0; 
  *LLLLHHLL* T0; 
  *LLLLHHLH* T0; 
  *HHHHHLHH* T0; 
  *HHHHHHLH* T0; 
  *HHHHHHHL* T0; 
  *HHHHHHLH* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0; 
  *HHLHHHHH* T0; 
  *HLHHHHHH* T0; 
  *LHHHHHHH* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLHH* T0; 
  *LLLLLHLL* T0; 
  *LLLLLHLH* T0; 
  *LLLLLHHL* T0; 
  *LLLLLHHH* T0; 
  *LLLLHLLL* T0; 
  *LLLLHLLH* T0; 
  *LLLLHLHL* T0; 
  *LLLLHLHH* T0; 
  *LLLLHHLL* T0; 
  *LLLLHHLH* T0; 
  *HHHHHLHH* T0; 
  *HHHHHHLH* T0; 
  *HHHHHHHL* T0; 
  *HHHHHHLH* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0; 
  *HHLHHHHH* T0; 
  *HLHHHHHH* T0; 
  *LHHHHHHH* T0; 
  *LLLLLLLH* T0; 
  *LLLLLLHL* T0; 
  *LLLLLLHH* T0; 
  *LLLLLHLL* T0; 
  *LLLLLHLH* T0; 
  *LLLLLHHL* T0; 
  *LLLLLHHH* T0; 
  *LLLLHLLL* T0; 
  *LLLLHLLH* T0; 
  *LLLLHLHL* T0; 
  *LLLLHLHH* T0; 
  *LLLLHHLL* T0; 
  *LLLLHHLH* T0; 
  *HHHHHLHH* T0; 
  *HHHHHHLH* T0; 
  *HHHHHHHL* T0; 
  *HHHHHHLH* T0; 
  *HHHHHLHH* T0; 
  *HHHHLHHH* T0; 
  *HHHLHHHH* T0;     
  
}

Domain D_400M {

Type Logic;
PinList = "InPins"; 
PinUsage "InPins" = HSI;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;
Default Vector *00000000*;
SyncRef {Sync1 }

/*           */
/* TTTTTTTT  */
/* 12345678  */
/* pppppppp  */

  *10000000* T0; <rpt 5>    
  *01000000* T0; <rpt 5>    
  *00100000* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000010* T0; <rpt 250>  
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 215>  
  *00000100* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00100000* T0; <rpt 6100> 
  *11000000* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *10111111* T0; <rpt 2253020>
  *11011111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11111011* T0; <rpt 111005>
  *11111101* T0; <rpt 5>    
  *11111111* T0; <rpt 5> [TRIG]   
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *01111111* T0; <SetFlag(F1)>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00100000* T0; <rpt 5>    
  *11000000* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *00001110* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010001* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010011* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010101* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00010111* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011001* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011011* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011101* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00011111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    
  *11011111* T0; <rpt 5>    
  *10111111* T0; <rpt 5>    
  *01111111* T0; <rpt 5>    
  *00000000* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000010* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000100* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00000110* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001000* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001010* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *00001100* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111111* T0; <rpt 5>    
  *11111101* T0; <rpt 5>    
  *11111011* T0; <rpt 5>    
  *11110111* T0; <rpt 5>    
  *11101110* T0; <rpt 5>    

}




