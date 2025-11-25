Unison:U1.0c:S5.3;


MTDPattern Kap_MTD {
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


Type Kap;
PinList = "OutPins"; 
PinUsage "OutPins" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable TOKap;
Default Vector *XXXXXXXX*;

/*

Comment = "

   PPPPPPPP 
   00000000 
   00000000 
   01234567 

";

*/

  *XXXXXXXX* TOKap; 
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 128>
  *XXXXXXXX* TOKap; <rpt 127>
  
}

Domain D_400M {

Type Kap;
PinList = "InPins"; 
PinUsage "InPins" = HSI;
AliasMap LTXC_MSDMap; 
Default WaveformTable TOKap;
Default Vector *00000000*;

/*           */
/* TTTTTTTT  */
/* 12345678  */
/* pppppppp  */

  *10000000* TOKap; <rpt 5>
  *01000000* TOKap; <rpt 640>
  *00100000* TOKap; <rpt 640>
  *00010001* TOKap; <rpt 640>
  *10000000* TOKap; <rpt 640>
  *01000000* TOKap; <rpt 640>
  *00100000* TOKap; <rpt 640>
  *00010001* TOKap; <rpt 640>
  *10000000* TOKap; <rpt 640>
  *01000000* TOKap; <rpt 640>
  *00100000* TOKap; <rpt 640>
  *00010001* TOKap; <rpt 640>
  *00010001* TOKap; <rpt 635>

}




