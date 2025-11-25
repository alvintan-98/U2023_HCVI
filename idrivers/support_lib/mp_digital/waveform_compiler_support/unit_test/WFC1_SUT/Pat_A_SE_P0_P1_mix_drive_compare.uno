Unison:U0.2:S4.3;

Pattern Pat_A_SE_P0_P1_mix_drive_compare {
Type Logic;

PinList = "PG_A_SE";
DataRatio 8 = "PG_A_SE";
PinUsage  "PG_A_SE" = MP;

SubsetPins Sub_P0_P1 = "PG_SE_P0_P1 + P0CP + PG_SE_P1_P0 + P1CP";

Bus Bus_PG_SE_P0_P1 { Pins = "PG_SE_P0_P1"; }
Bus Bus_P0CP { Pins = "P0CP"; }
Bus Bus_PG_SE_P1_P0 { Pins = "PG_SE_P1_P0"; }
Bus Bus_P1CP { Pins = "P1CP"; }
Bus Bus_PG_SE_P2_P3 { Pins = "PG_SE_P2_P3"; }
Bus Bus_P2CP { Pins = "P2CP"; }
Bus Bus_PG_SE_P3_P2 { Pins = "PG_SE_P3_P2"; }
Bus Bus_P3CP { Pins = "P3CP"; }
Bus Bus_PG_SE_P4_P6 { Pins = "PG_SE_P4_P6"; }
Bus Bus_PG_SE_P6_P4 { Pins = "PG_SE_P6_P4"; }
Bus Bus_PG_SE_P4_P5 { Pins = "PG_SE_P4_P5"; }
Bus Bus_P4CP { Pins = "P4CP"; }
Bus Bus_PG_SE_P5_P4 { Pins = "PG_SE_P5_P4"; }
Bus Bus_P5D0 { Pins = "P5D0"; }
Bus Bus_P5CP { Pins = "P5CP"; }
Bus Bus_P6CP { Pins = "P6CP"; }

AliasMap LTXC_MPMap;
Default WaveformTable WFT0;
Default Vector  *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX 00000000 00000000 00000000 00000000 00000000 00000000 XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX 00000000 00000000 00000000 00000000 XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;

/* 
        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        
        0        0        0        0        0        0        0        0        0        0        1        1        1        1        1        1        1        1        1        1        2        2        2        2        2        2        2        2        2        2        3        3        3        3        3        3        3        3        3        3        4        4        4        4        4        4        6        6        6        6        6        6        4        4        4        4        5        5        5        5        5        6        
        D        D        D        D        D        D        D        D        D        C        D        D        D        D        D        D        D        D        D        C        D        D        D        D        D        D        D        D        D        C        D        D        D        D        D        D        D        D        D        C        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        C        D        D        D        D        C        C        
        0        1        2        3        4        5        6        7        8        P        0        1        2        3        4        5        6        7        8        P        0        1        2        3        4        5        6        7        8        P        0        1        2        3        4        5        6        7        8        P        0        1        2        3        4        5        0        1        2        3        4        5        6        7        8        P        4        5        2        0        P        P        
*/

*0LLL0LLL 0LLL0LLL 0LLL0LLH 0LLL0LHL 0LLL0HLL 0LLL1LLL 0LLH0LLL 0LHL0LLL 0HLL0LLL 0101L101 L000L000 L000L000 L000L001 L000L010 L000L100 L000H000 L001L000 L010L000 L100L000 LHLH0HLH* WFT0, Sub_P0_P1; 
*0HLL0LLL 1LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL L1010101 L100L000 H000L000 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 0HLHLHLH* WFT0, Sub_P0_P1; 
*0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL L101L101 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 0HLH0HLH* WFT0, Sub_P0_P1; 
*0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0LLL0LLL 0101L101 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 L000L000 LHLH0HLH* WFT0, Sub_P0_P1; 
}
