Unison:U0.2:S4.3;

Pattern Mix_PatDsp {
Type Logic;

PinList = "DP_AllPins+MP_AllPins";
PinUsage  "DP_AllPins" = D96;
PinUsage  "MP_AllPins" = MP;

Bus BusPort0 { Pins = "MPPort0"; }
Bus BusPort1 { Pins = "MPPort1"; }
Bus BusPort2 { Pins = "MPPort2"; }
Bus BusPort3 { Pins = "MPPort3"; }

AliasMap LTXC_DigMap;
AliasMap LTXC_MPMap = "MP_AllPins";
DataRatio 8 = "MP_AllPins";

CaptureRef cref_DP = "DP_PinsB";
CaptureRef cref_MP = "MPPort0";

Default WaveformTable WFT0; 

Comment = "
                 -------- -------- ----------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- -----------------------------------------------------------------------
                 DP_PinsA DP_PinsB DP_PinsC DP_PinsD <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< BusPort0 >>>>>>>>>>>>>>>>>>>>>>>>>> <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< BusPort1 >>>>>>>>>>>>>>>>>>>>>>>>>> <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< BusPort2 >>>>>>>>>>>>>>>>>>>>>>>>>> <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< BusPort3 >>>>>>>>>>>>>>>>>>>>>>>>>>
                 -------- -------- ----------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- -----------------------------------------------------------------------
                 PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P        P       
                 AAAAAAAA BBBBBBBB CCCCCCCC DDDDDDDD 0        0        0        0        0        0        0        0        1        1        1        1        1        1        1        1        2        2        2        2        2        2        2        2        3        3        3        3        3        3        3        3       
                 00000000 00000000 00000000 00000000 D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D        D       
                 01234567 01234567 01234567 01234567 0        1        2        3        4        5        6        7        0        1        2        3        4        5        6        7        0        1        2        3        4        5        6        7        0        1        2        3        4        5        6        7       
                 -------- -------- ----------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- -----------------------------------------------------------------------
                 Input    Output   Bidirect Bidirect <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< Output >>>>>>>>>>>>>>>>>>>>>>>>>>>> <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< Input >>>>>>>>>>>>>>>>>>>>>>>>>>>>> <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< Output >>>>>>>>>>>>>>>>>>>>>>>>>>>> <<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<< Input >>>>>>>>>>>>>>>>>>>>>>>>>>>>>
                 -------- -------- ----------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- -----------------------------------------------------------------------
                 X1       X1       X1       X1       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8       X8      
                 -------- -------- ----------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- ----------------------------------------------------------------------- -----------------------------------------------------------------------
";
                *11111111 HHHHHHHH 11111111 HHHHHHHH 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*;               

                *11111111 HHHHHHHH 11111111 HHHHHHHH 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*;          

                *11111111 HHHHHHHH 11111111 HHHHHHHH 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*; <RPT 124> 

                *00001010 LLLLLLLL 00000000 LLLLLLLL 
                 HHHHHHHH LLLLLLLL HHHHHHHH LLLLLLLL HHHHHHHH LLLLLLLL HHHHHHHH HHHHHHHH 
                 11111111 00000000 11111111 00000000 11111111 00000000 11111111 11111111 
                 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL 
                 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*; <NEXT cref_DP, NEXT cref_MP> 

                *11111111 LLLLLLLL 11111111 HHHHHHHH 
                 LLLLLLLL LLLLLLLL LLLLLLLL HHHHLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL 
                 00000000 00000000 00000000 11110000 00000000 00000000 00000000 00000000 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*; <NEXT cref_DP, NEXT cref_MP>
 
                *00000000 LLLLLLLL LLLLLLLL 00000000 
                 HLLLLLLH LLHLLLLL LLLHHLLH LLLLLLLL LLLLLLLL LHHHHHHL LLLLLLLL LLLLLLLL 
                 10000001 00100000 00011001 00000000 00000000 01111110 00000000 00000000 
                 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL 
                 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*; <NEXT cref_DP, NEXT cref_MP>
 
                *11111111 LLLLLLLL LLLLLLLL 00000000 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*; <NEXT cref_DP, NEXT cref_MP> 

                *01010111 LLLLLLLL 01010101 LHLHLHLH 
                 LHLHLHLL HLHLHLHH LHLHLHLH HLHLHLHH LHLHLHLL HLHLHLHH LHLHLHLL HLHLHLHH 
                 01010100 10101011 01010101 10101011 01010100 10101011 01010100 10101011 
                 LHLHLHLL HLHLHLHH LHLHLHLL HLHLHLHH LHLHLHLL HLHLHLHH LHLHLHLL HLHLHLHH 
                 01010100 10101011 01010100 10101011 01010100 10101011 01010100 10101011*; <NEXT cref_DP, NEXT cref_MP>
 
                *00000011 LLLLLLLL 00000000 LLLLLLLL 
                 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL 
                 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 
                 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL 
                 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*; <NEXT cref_DP, NEXT cref_MP>
 
                *11111111 LLLLLLLL 11111111 HHHHHHHH 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*; <NEXT cref_DP, NEXT cref_MP>
 
                *00001000 LLLLLLLL LLLLLLLL 00000000 
                 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL 
                 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 
                 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL 
                 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000*; <NEXT cref_DP, NEXT cref_MP> 

                *11111111 HHHHHHHH 11111111 HHHHHHHH 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*;               

                *11111111 HHHHHHHH 11111111 HHHHHHHH 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111 
                 HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH HHHHHHHH 
                 11111111 11111111 11111111 11111111 11111111 11111111 11111111 11111111*;        
}

