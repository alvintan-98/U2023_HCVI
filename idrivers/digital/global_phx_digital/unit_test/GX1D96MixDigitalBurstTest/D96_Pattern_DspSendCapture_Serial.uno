Unison:U0.2:S4.3;

Pattern PatternD96_DspSendCapture_Serial {
Type Logic;

PinList = "D96_AllPins";
PinUsage  "D96_AllPins" = D96;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

SendRef SendRef_ser = "D96_DspSend_Serial_Pins";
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
                *11111111  HHHHHHHH  11111111  HHHHHHHH*;  <SELECT 0>
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;  <RPT 96>
                *00000000  LLLLLLLL  LLLLLLLL  00000000*;
                *11111111  HHHHHHHH  HHHHHHHH  11111111*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *01010101  LHLHLHLH  01010101  LHLHLHLH*;
                *10101010  HLHLHLHL  10101010  HLHLHLHL*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *10101010  HLHLHLHL  HLHLHLHL  10101010*;
                *01010101  LHLHLHLH  LHLHLHLH  01010101*;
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
              
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser> "PA07, MaxWords=5, WordSize=9, WORD_MSB_FIRST"
                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>                                   
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000001  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111110  HHHHHHHL*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>

                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>                                  
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>                                   
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000001  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000001  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>

                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>                                   
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111110  HHHHHHHL*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>                                   
                *00000001  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>

                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>                                   
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  01111111  LHHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  10111111  HLHHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>                                   
                *00000001  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>

                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111110  HHHHHHHL*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>                                   
                *00000000  LLLLLLLL  11111101  HHHHHHLH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11111011  HHHHHLHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11110111  HHHHLHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11101111  HHHLHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>
                *00000000  LLLLLLLL  11011111  HHLHHHHH*;  <NEXT SendRef_ser, NEXT CaptureRef_ser>

                *00000000  LLLLLLLL  10111111  HLHHHHHH*; 
                *00000001  LLLLLLLH  01111111  LHHHHHHH*; 
                *00000001  LLLLLLLH  01111111  LHHHHHHH*;  
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}                          
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
