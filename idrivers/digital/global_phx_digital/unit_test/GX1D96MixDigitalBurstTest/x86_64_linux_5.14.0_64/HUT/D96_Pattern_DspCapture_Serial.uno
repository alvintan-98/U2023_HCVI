Unison:U0.2:S4.3;

Pattern PatternD96_DspCapture_Serial {
Type Logic;

PinList = "D96_AllPins";
PinUsage  "D96_AllPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

CaptureRef CaptureRef_ser = "D96_DspCapture_Serial_Pins";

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

                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser> "PB07, MaxWords=7, WordSize=11, WORD_LSB_FIRST"
                *00000001  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_ser>
                *00000001  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111110  HHHHHHHL*;  <NEXT CaptureRef_ser>                              
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                            
                *00000001  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>
                *00000001  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>                               
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                            
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111110  HHHHHHHL*;  <NEXT CaptureRef_ser>                             
                *00000001  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>                               
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>
                            
                *00000001  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_ser>
                *00000001  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111110  HHHHHHHL*;  <NEXT CaptureRef_ser>                              
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                            
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>
                *00000001  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>                              
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                            
                *00000001  LLLLLLLL  11111110  HHHHHHHL*;  <NEXT CaptureRef_ser>                              
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>                               
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT CaptureRef_ser>
                            
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111110  HHHHHHHL*;  <NEXT CaptureRef_ser>                               
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT CaptureRef_ser>

                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}                          
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
