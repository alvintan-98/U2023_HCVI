Unison:U0.2:S4.3;

Pattern PatternD96_Fail_Overflow {
Type Logic;

PinList = "D96_AllPins";
PinUsage  "D96_AllPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

Comment = "
                 --------- --------- --------- ---------
                 D96_PinsA D96_PinsB D96_PinsC D96_PinsD
                 --------- --------- --------- ---------
                 PPPPPPPP  PPPPPPPP  PPPPPPPP  PPPPPPPP
                 AAAAAAAA  BBBBBBBB  CCCCCCCC  DDDDDDDD
                 00000000  00000000  00000000  00000000
                 01234567  01234567  01234567  01234567
                 --------- --------- --------- ---------
                 Input     Output    Bidirect  Bidirect
                 --------- --------- --------- ---------

";                                               
                                                 
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  LLLLLLLL  00000000  LLLLLLLL*;
                *11111111  HHHHHHHH  11111111  HHHHHHHH*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  LLLLLLLL  LLLLLLLL  00000000*;
                *11111111  HHHLHHHH  HHHHHHHH  11111111*; "fail on PB03"
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *01010101  LHLHHHLH  01010101  LHLLLHLH*; "fail on PB04, PD03"
                *10101010  HLHLHLHL  10101010  HLHLHLHL*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *10101010  HLHLHLHH  HLHLHLLL  10101010*; "fail on PB07, PC06"
                *01010101  LHLHLLLH  HLLHLHLH  01010101*; "fail on PB05, PC00, PC01"
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH*;
                *00010000  LLLHLLLL  11101111  HHHLHHHH*;
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00000100  LLLLLHLL  11111011  HHHHHLHH*;
                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000001  LLLLLLLH  11111110  HHHHHHHL*;
                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000100  LLLLLHLL  11111011  HHHHHLHH*;
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00010000  LLLHLLLL  11101111  HHHLHHHH*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*;
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH*;
                *00010000  LLLHLLLL  11101111  HHHLHHHH*;
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00000100  LLLLLHLL  11111011  HHHHHLHH*;
                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000001  LLLLLLLH  11111110  HHHHHHHL*;
                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000100  LLLLLHLL  11111011  HHHHHLHH*;
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00010000  LLLHLLLL  11101111  HHHLHHHH*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*;
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *01010101  LLLHLHLH  01010101  HHLHLHLL*;<RPT 1100> "fail on PB01, PD00, PD07"
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}                          
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
