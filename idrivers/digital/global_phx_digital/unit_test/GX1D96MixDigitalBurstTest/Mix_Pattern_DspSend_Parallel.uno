Unison:U0.2:S4.3;

Pattern PatternMix_DspSend_Parallel {
Type Logic;

PinList = "D96_AllPins+GX1_AllPins";
PinUsage  "D96_AllPins" = D96;
PinUsage  "GX1_AllPins" = GX;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

SendRef SendRef_par_D96 = "D96_DspSend_Parallel_Pins";
SendRef SendRef_par_GX1 = "GX1_DspSend_Parallel_Pins";

Comment = "
                 --------- --------- --------- --------- --------- --------- --------- --------- 
                 D96_PinsA D96_PinsB D96_PinsC D96_PinsD GX1_PinsE GX1_PinsF GX1_PinsG GX1_PinsH
                 --------- --------- --------- --------- --------- --------- --------- ---------
                 PPPPPPPP  PPPPPPPP  PPPPPPPP  PPPPPPPP  PPPPPPPP  PPPPPPPP  PPPPPPPP  PPPPPPPP
                 AAAAAAAA  BBBBBBBB  CCCCCCCC  DDDDDDDD  EEEEEEEE  FFFFFFFF  GGGGGGGG  HHHHHHHH
                 00000000  00000000  00000000  00000000  00000000  00000000  00000000  00000000
                 01234567  01234567  01234567  01234567  01234567  01234567  01234567  01234567
                 --------- --------- --------- --------- --------- --------- --------- ---------
                 Input     Output    Bidirect  Bidirect  Output    Input     Bidirect  Bidirect
                 --------- --------- --------- --------- --------- --------- --------- ---------
";

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;                                              
                *00000000  LLLLLLLL  00000000  LLLLLLLL  LHLHLHLH  01010101  HHHHLLLL  11110000*;                                              
                *11111111  HHHHHHHH  11111111  HHHHHHHH  HLHLHLHL  10101010  LLLLHHHH  00001111*;                                              
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  LLLLLLLL  LLLLLLLL  00000000  LLHLLHLL  00100100  10101010  HLHLHLHL*;                                              
                *11111111  HHHHHHHH  HHHHHHHH  11111111  LLLLLLLL  00000000  11011011  HHLHHLHH*; <SELECT 0>
                                                                                      
$RPT_LABEL      *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  00000000  XXXXXXXX  11111111*; <RPT SendPipeline>
                                                                                               
                *01010101  LHLHLHLH  01010101  LHLHLHLH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                             
                *10101010  HLHLHLHL  10101010  HLHLHLHL  HHHHHHHH  11111111  LLLLLLLL  00000000*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;                                              
                *10101010  HLHLHLHL  10101010  HLHLHLHL  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *01010101  LHLHLHLH  01010101  LHLHLHLH  HHHHHHHH  11111111  LLLLLLLL  00000000*;                                              
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                                                                                      
                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*;             
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *00100000  LLHLLLLL  11011111  HHLHHHHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *00010000  LLLHLLLL  11101111  HHHLHHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00000100  LLLLLHLL  11111011  HHHHHLHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *00000010  LLLLLLHL  11111101  HHHHHHLH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
                *00000001  LLLLLLLH  11111110  HHHHHHHL  LHHHHHHL  01111110  HLLLLLLH  10000001*;                                              
                *00000010  LLLLLLHL  11111101  HHHHHHLH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
                *00000100  LLLLLHLL  11111011  HHHHHLHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00010000  LLLHLLLL  11101111  HHHLHHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00100000  LLHLLLLL  11011111  HHLHHHHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*;                                              
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  00000000  XXXXXXXX  11111111*; 
"PA04-PA07,PH01+PF00+PH00+PF01, MaxWords=16"
                *00000000  LLLLLLLL  01111111  LHHHHHHH  LLLLLLLL  00000000  LLLLLLLL  00000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1> 
                *00000001  LLLLLLLH  10111111  HLHHHHHH  LLLLLLLL  00000000  LHLLLLLL  01000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1> 
                *00000010  LLLLLLHL  11011111  HHLHHHHH  LLLLLLLL  00000000  HLLLLLLL  10000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00000011  LLLLLLHH  11101111  HHHLHHHH  LLLLLLLL  00000000  HHLLLLLL  11000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00000100  LLLLLHLL  11110111  HHHHLHHH  LHLLLLLL  01000000  LLLLLLLL  00000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00000101  LLLLLHLH  11111011  HHHHHLHH  LHLLLLLL  01000000  LHLLLLLL  01000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00000110  LLLLLHHL  11111101  HHHHHHLH  LHLLLLLL  01000000  HLLLLLLL  10000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00000111  LLLLLHHH  11111110  HHHHHHHL  LHLLLLLL  01000000  HHLLLLLL  11000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00001000  LLLLHLLL  11111101  HHHHHHLH  HLLLLLLL  10000000  LLLLLLLL  00000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00001001  LLLLHLLH  11111011  HHHHHLHH  HLLLLLLL  10000000  LHLLLLLL  01000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00001010  LLLLHLHL  11110111  HHHHLHHH  HLLLLLLL  10000000  HLLLLLLL  10000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00001011  LLLLHLHH  11101111  HHHLHHHH  HLLLLLLL  10000000  HHLLLLLL  11000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00001100  LLLLHHLL  11011111  HHLHHHHH  HHLLLLLL  11000000  LLLLLLLL  00000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00001101  LLLLHHLH  10111111  HLHHHHHH  HHLLLLLL  11000000  LHLLLLLL  01000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00001110  LLLLHHHL  01111111  LHHHHHHH  HHLLLLLL  11000000  HLLLLLLL  10000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1>
                *00001111  LLLLHHHH  01111111  LHHHHHHH  HHLLLLLL  11000000  HHLLLLLL  11000000*;  <NEXT SendRef_par_D96, NEXT SendRef_par_GX1> 

                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*;                                              
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
                *00100000  LLHLLLLL  11011111  HHLHHHHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *00010000  LLLHLLLL  11101111  HHHLHHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00000100  LLLLLHLL  11111011  HHHHHLHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *00000010  LLLLLLHL  11111101  HHHHHHLH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
                *00000001  LLLLLLLH  11111110  HHHHHHHL  LHHHHHHL  01111110  HLLLLLLH  10000001*;                                              
                *00000010  LLLLLLHL  11111101  HHHHHHLH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
                *00000100  LLLLLHLL  11111011  HHHHHLHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00010000  LLLHLLLL  11101111  HHHLHHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00100000  LLHLLLLL  11011111  HHLHHHHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*; 
                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  00000000  XXXXXXXX  11111111*;

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  11111111  XXXXXXXX  00000000*;                                              
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  00000000  XXXXXXXX  11111111*;                                              
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  11111111  XXXXXXXX  00000000*;
}

