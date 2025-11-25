Unison:U0.2:S4.3;

Pattern PatternD96_DspCapture_Parallel {
Type Logic;

PinList = "D96_AllPins";
PinUsage  "D96_AllPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

CaptureRef CaptureRef_par = "D96_DspCapture_Parallel_Pins";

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
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;  <RPT 96>

                *00000000  LLLLLLLL  LLLLLLLL  00000000*;
                *11111111  HHHHHHHH  HHHHHHHH  11111111*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *01010101  LHLHLHLH  01010101  LHLHLHLH*;
                *10101010  HLHLHLHL  10101010  HLHLHLHL*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *10101010  HLHLHLHL  HLHLHLHL  10101010*;
                *01010101  LHLHLHLH  LHLHLHLH  01010101*;

                *00001111  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_par> "PB04+PB05+PB06+PB07, MaxWords=16"
                *00001110  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_par>
                *00001101  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_par>
                *00001100  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_par>
                *00001011  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_par>
                *00001010  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_par>
                *00001001  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_par>
                *00001000  LLLLLLLL  11111110  HHHHHHHL*;  <NEXT CaptureRef_par>
                *00000111  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_par>
                *00000110  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_par>
                *00000101  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_par>
                *00000100  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_par>
                *00000011  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_par>
                *00000010  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_par>
                *00000001  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_par>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_par>
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}                          
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
