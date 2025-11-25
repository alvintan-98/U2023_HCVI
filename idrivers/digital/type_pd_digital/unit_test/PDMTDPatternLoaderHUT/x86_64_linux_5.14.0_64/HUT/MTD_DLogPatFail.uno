Unison:U1.0c:S5.3;

MTDPattern MTD_DlogPatFail {
    DomainGroup Tight_Grp1 {
        PeriodRatio = 2;
        Domain D_50M {
            DomainRatio = 8;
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

 PPPP PPPP PPPP PPPP
 0000 0011 0011 1111
 0123 8901 4567 2345
 ---- ---- ---- ----
 Ins  Outs Bids Bids
 ---- ---- ---- ----
";
*/

Type Logic;
PinList = "D_50M_Pins_DL";
PinUsage "D_50M_Pins_DL" = PD;
AliasMap InputMap;
AliasMap InputMap = "D_50M_Pins_DLDrivePins";
AliasMap OutputMap = "D_50M_Pins_DLComparePins";
Default WaveformTable TS01DL;
Default Vector *0000 XXXX 0000 XXXX*;

$LabelA
*0000 XXXX 0000 XXXX*;                 "D_50M frame 1"
*1111 HHHH 1111 HHHH*;                 "D_50M frame 2" 
*0000 LLLL 0000 LLLL*; <rpt 3>         "D_50M frame 3"  

*0111 LHHH 0111 LHHH*;                 "D_50M frame 6"
*1011 HLHH 1011 HLHH*;                 "D_50M frame 7" 
//    F           F 
*1101 LHLH 1101 HHHH*;                 "D_50M frame 8,  Fail pins P08, P14"
//     F
*1110 HLHL 1110 HHHL*;                 "D_50M frame 9, Fail pin P09 "
*1111 HHHH 1111 HHHH*;                 "D_50M frame 10"

$LabelA2
*1111 HHHH 1111 HHHH* TS02DL; <rpt 5>  "D_50M frame 11"

*1111 HHHH 1111 HHHH* TS02DL;          "D_50M frame 16"
*1110 HHHL 1110 HHHL* TS02DL;          "D_50M frame 17"
*1101 HHLH 1101 HHLH* TS02DL;          "D_50M frame 18" 
//    FFFF
*1011 LHLL 1011 HLHH* TS02DL;          "D_50M frame 19,  Fail pins P08, P09, P10, P11"
*0111 LHHH 0111 LHHH* TS02DL;          "D_50M frame 20" 

*0000 XXXX 0000 XXXX*;                 "D_50M frame 21"
*1000 HLLL 1000 HLLL*;                 "D_50M frame 22"
*0100 LHLL 0100 LHLL*;                 "D_50M frame 23"
*0010 LLHL 0010 LLHL*;                 "D_50M frame 24"  
*0001 LLLH 0001 LLLH*;                 "D_50M frame 25" 
 
*0000 LLLL 0000 LLLL* TS03DL;          "D_50M frame 26"
*0000 LLLL 0110 LHHL* TS03DL;          "D_50M frame 27"  
*0000 LLLL 1001 HLLH* TS03DL;          "D_50M frame 28" 
*0000 LLLL 0110 LHHL* TS03DL;          "D_50M frame 29"   
*0000 LLLL 0000 LLLL* TS03DL;          "D_50M frame 30"

*0000 LLLL 0000 LLLL*;                 "D_50M frame 31"
*0001 LLLH 0001 LLLH*;                 "D_50M frame 32"
*0010 LLHL 0010 LLHL*;                 "D_50M frame 33"
*0100 LHLL 0100 LHLL*;                 "D_50M frame 34"
*1000 HLLL 1000 HLLL*;                 "D_50M frame 35"
}


Domain D_100M {
/*
Comment = "

 P  P  P  P   P  P  P  P  
 3  3  3  3   4  4  4  4  
 2  3  4  5   0  1  2  3  
 -----------  ------------
 Ins          Outs
 -----------  ------------
";
*/

Type Logic;
PinList = "D_100M_Pins_DL";
PinUsage "D_100M_Pins_DL" = PD;
AliasMap InputMap;
AliasMap InputMap = "D_100M_Pins_DLDrivePins";
AliasMap OutputMap = "D_100M_Pins_DLComparePins";
Default WaveformTable TS03DL;
Default Vector *0000 XXXX*;

$LabelC
*0000 XXXX * TS01DL;  "D_100M frame 1"
*0000 LLLL * TS01DL;
*0010 LLHL * TS01DL;  "D_100M frame 2"
//    F  F          
*1001 LLHL * TS01DL;  " fail pins P40, P42, P43"
//     F
*0110 LLHL * TS01DL;   "D_100M frame 3, fail pin P41"
*0010 LLHL * TS01DL;
*0010 LLHL * TS01DL;   "D_100M frame 4" 
*0010 LLHL * TS01DL;
*0010 LLHL * TS01DL;   "D_100M frame 5" 
*0010 LLHL * TS01DL;
*0010 LLHL * TS01DL;   "D_100M frame 6" 
*0010 LLHL * TS01DL;
*0010 LLHL * TS01DL;   "D_100M frame 7" 
*0010 LLHL * TS01DL;
*0010 LLHL * TS01DL;   "D_100M frame 8" 
*0010 LLHL * TS01DL;
*0010 LLHL * TS01DL;   "D_100M frame 9" 
*0010 LLHL * TS01DL;
*0010 LLHL * TS01DL;   "D_100M frame 10" 
*0010 LLHL * TS01DL;

*1011 HLHH * TS02DL;   "D_100M frame 11"
*1101 HHLH * TS02DL;
*1110 HHHL * TS02DL;   "D_100M frame 12" 
*0111 LHHH * TS02DL;  
*0000 XXXX * TS02DL;   "D_100M frame 13" 
//        
*1100 LLLH * TS02DL;  // fail P40, P41, P43
*0001 LLLH * TS02DL;   "D_100M frame 14" 
*0010 LLHL * TS02DL;
*0100 LHLL * TS02DL;   "D_100M frame 15" 
*0000 LLLL * TS02DL;

*0000 LLLL * TS02DL;  "D_100M frame 16"
*0000 LLLL * TS02DL;
*0000 LLLL * TS02DL;  "D_100M frame 17" 
*0000 LLLL * TS02DL;
*0000 LLLL * TS02DL;  "D_100M frame 18"  
*0000 LLLL * TS02DL;
*0100 LHLL * TS02DL;  "D_100M frame 19" 
*0010 LLHL * TS02DL;
*0001 LLLH * TS02DL;  "D_100M frame 20" 
*1000 HLLL * TS02DL;
*0000 XXXX * TS01DL;  "D_100M frame 21"
*0000 XXXX * TS01DL;
*1000 HLLL * TS01DL;  "D_100M frame 22"
*0001 LLLH * TS01DL;
*0010 LLHL * TS01DL;  "D_100M frame 23" 
*0100 LHLL * TS01DL;
*0000 LLLL * TS01DL;  "D_100M frame 24"
*0000 LLLL * TS01DL;
*0000 LLLL * TS01DL;  "D_100M frame 25"
*0000 LLLL * TS01DL;
*1011 HLHH * TS03DL;  "D_100M frame 26"
*1101 HHLH * TS03DL;
*1110 HHHL * TS03DL;  "D_100M frame 27"
*0111 LHHH * TS03DL;     
*0000 XXXX * TS03DL;  "D_100M frame 28"
*1000 HLLL * TS03DL;
*0001 LLLH * TS03DL;  "D_100M frame 29"
*0010 LLHL * TS03DL;
*0100 LHLL * TS03DL;  "D_100M frame 30"
*0000 LLLL * TS03DL;
*0000 LLLL * TS01DL;  "D_100M frame 31"
*0000 LLLL * TS01DL;
*0000 LLLL * TS01DL;  "D_100M frame 32"
*0000 LLLL * TS01DL;
*0000 LLLL * TS01DL;  "D_100M frame 33"
*0000 LLLL * TS01DL;
*0100 LHLL * TS01DL;  "D_100M frame 34"
*0010 LLHL * TS01DL;
*0001 LLLH * TS01DL;  "D_100M frame 35"
*1000 HLLL * TS01DL;
}

Domain D_200M {
/*
Comment = "

 P        P        P        P
 4        4        5        5
 8        9        6        7
 -------- -------- -------- --------
 Ins               Outs 
 -------- -------- -------- --------
";
*/

Type Logic;
PinList = "D_200M_Pins_DL";
PinUsage "D_200M_Pins_DL" = PD;
AliasMap InputMap;
AliasMap InputMap = "D_200M_Pins_DLDrivePins";
AliasMap OutputMap = "D_200M_Pins_DLComparePins";

Default WaveformTable TS01DL;
Default Vector *0 0 X X*;

$LabelD
*0 1 X X*; "D_200M frame 1"
*1 1 H H*;
*0 0 L L*;
*0 0 X X*;
*0 0 X X*; "D_200M frame 2"
*0 0 L L*;
*1 1 H H*;
//   F
*1 1 L H*; // fail pin P56
//    
*1 1 L H*; "D_200M frame 3, Fail pin P56"
*1 1 H H*; 
*1 1 H H*;
*0 0 L L*;
*0 0 L L*; "D_200M frame 4" 
*1 1 H H*;
//   F F                 
*1 1 L L*; // Fail pin P56, P57
*1 1 H H*;
*1 1 H H*; "D_200M frame 5"
*1 1 H H*;
*0 0 L L*;
*0 0 X X*;
   
*0 0 X X*;  "D_200M frame 6" 
*1 1 H H*;
*0 0 L L*;
*0 0 L L*;
*0 0 L L*;  "D_200M frame 7"
*1 1 H H*;
*0 0 L L*;
*0 0 L L*;
*0 0 L L*;  "D_200M frame 8"
*1 1 H H*; 
*0 0 L L*;
*0 0 L L*;
*0 0 L L*;  "D_200M frame 9"
*0 0 L L*;
*0 0 L L*;
*0 0 L L*;
*1 1 H H*;  "D_200M frame 10"
*0 0 L L*;
*1 1 H H*;
*1 1 H H*;
*1 1 H H* TS02DL; "D_200M frame 11"
*1 1 H H* TS02DL;
*1 1 H H* TS02DL;
*1 1 H H* TS02DL;
*1 1 H H* TS02DL;  "D_200M frame 12"
*1 1 H H* TS02DL;
*1 1 H H* TS02DL;
*1 1 H H* TS02DL;
*1 1 H H* TS02DL;  "D_200M frame 13"
*1 1 H H* TS02DL;
*1 1 H H* TS02DL;
*0 0 L L* TS02DL;
*0 0 X X* TS02DL;  "D_200M frame 14"
*1 1 H H* TS02DL;
*0 0 L L* TS02DL;
*0 0 L L* TS02DL;
*0 0 L L* TS02DL;  "D_200M frame 15"
*0 0 L L* TS02DL;
*0 0 L L* TS02DL;
*0 0 L L* TS02DL;
*0 0 L L* TS02DL; "D_200M frame 16"
*0 0 L L* TS02DL;
*0 0 L L* TS02DL; 
*0 0 L L* TS02DL;
*0 0 L L* TS02DL;  "D_200M frame 17"
*0 0 L L* TS02DL;
*0 0 L L* TS02DL;
*0 0 L L* TS02DL;
*1 1 H H* TS02DL;  "D_200M frame 18"
*0 0 X X* TS02DL;
*0 0 X X* TS02DL;
*0 0 X X* TS02DL;
*0 0 X X* TS02DL;  "D_200M frame 19"
*0 0 X X* TS02DL;
*0 0 X X* TS02DL;
*0 0 X X* TS02DL;
*0 0 X X* TS02DL;  "D_200M frame 20"
*0 0 X X* TS02DL;
*0 0 X X* TS02DL;
*0 0 X X* TS02DL;
*0 0 X X*; "D_200M frame 21"
*0 0 X X*;
*0 0 X X*;
*0 0 X X*;
*0 0 X X*;  "D_200M frame 22"
*0 0 X X*;
*0 0 X X*; 
*1 1 H H*;
*1 1 H H*;  "D_200M frame 23"
*1 1 H H*;
*1 1 H H*;
*1 1 H H*;
*1 1 H H*;  "D_200M frame 24"
//           
*1 1 L L*; " Fail P56, P57"
*1 1 H H*;
*1 1 H H*;
*0 0 L L*;  "D_200M frame 25"
*0 0 X X*;
*1 1 H H*;
*0 0 L L*;
*0 0 L L* TS03DL; "D_200M frame 26"
*0 0 L L* TS03DL;
*0 0 L L* TS03DL;
*0 0 L L* TS03DL;
*0 0 L L* TS03DL;  "D_200M frame 27"
*0 0 L L* TS03DL;
*0 0 L L* TS03DL;
*0 0 L L* TS03DL;
*0 0 L L* TS03DL;  "D_200M frame 28"
*0 0 L L* TS03DL;
*0 0 L L* TS03DL;
*0 0 L L* TS03DL;
*1 1 H H* TS03DL;  "D_200M frame 29"
*0 0 X X* TS03DL;
*0 0 L L* TS03DL;
*1 1 H H* TS03DL;
*1 1 H H* TS03DL;  "D_200M frame 30"
*1 1 H H* TS03DL;
*1 1 H H* TS03DL;
*1 1 H H* TS03DL;
*1 1 H H*; "D_200M frame 31"
*1 1 H H*;
*1 1 H H*;
*1 1 H H*;
*1 1 H H*;  "D_200M frame 32"
*1 1 H H*;
*1 1 H H*;
*1 1 H H*;
*0 0 L L*;  "D_200M frame 33"
*0 0 X X*;
*1 1 H H*;
*0 0 L L*;
*0 0 L L*;  "D_200M frame 34"
*0 0 L L*;
*0 0 L L*;
*0 0 L L*;
*0 0 L L*;  "D_200M frame 35"
*0 0 L L*;
*0 0 L L*;
*0 0 L L*;
}













