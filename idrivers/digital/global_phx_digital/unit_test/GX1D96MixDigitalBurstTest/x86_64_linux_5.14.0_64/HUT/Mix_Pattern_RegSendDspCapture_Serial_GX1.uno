Unison:U0.2:S4.3;

Pattern PatternMix_RegSendDspCapture_Serial_GX1 {
Type Logic;

PinList = "D96_AllPins+GX1_AllPins";
PinUsage  "D96_AllPins" = D96;
PinUsage  "GX1_AllPins" = GX;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

RegSendRef RegSendRef_ser_GX1 = "GX1_RegSend_Serial_Pins";
CaptureRef RegSendCaptureRef_ser_GX1 = "GX1_RegSendDspCapture_Serial_Pins";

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
        *11111111  HHHHHHHH  HHHHHHHH  11111111  LLLLLLLL  00000000  11011011  HHLHHLHH*; "<SELECT 0> No select needed for RegSend, CaptureRef type of pin reference"
                                                                              
        *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  00000000  XXXXXXXX  11111111*; <RPT 224>
                                                                                       
        *01010101  LHLHLHLH  01010101  LHLHLHLH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                             
        *10101010  HLHLHLHL  10101010  HLHLHLHL  HHHHHHHH  11111111  LLLLLLLL  00000000*;
        *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;                                              
        *10101010  HLHLHLHL  10101010  HLHLHLHL  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
        *01010101  LHLHLHLH  01010101  LHLHLHLH  HHHHHHHH  11111111  LLLLLLLL  00000000*;                                              
        *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
"PF00, PE00, MaxWords=9, WordSize=5, WORD_MSB_FIRST"
                                                                              
        *10000000  HLLLLLLL  01111111  LHHHHHHH  VHHHHHHL  W1111110  HLLLLLLH  10000001*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *01000000  LHLLLLLL  10111111  HLHHHHHH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00100000  LLHLLLLL  11011111  HHLHHHHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00010000  LLLHLLLL  11101111  HHHLHHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00001000  LLLLHLLL  11110111  HHHHLHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
                                                                                                             
        *00000100  LLLLLHLL  11111011  HHHHHLHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000010  LLLLLLHL  11111101  HHHHHHLH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000001  LLLLLLLH  11111110  HHHHHHHL  VHHHHHHL  W1111110  HLLLLLLH  10000001*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000010  LLLLLLHL  11111101  HHHHHHLH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000100  LLLLLHLL  11111011  HHHHHLHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
                                                                                                             
        *00001000  LLLLHLLL  11110111  HHHHLHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00010000  LLLHLLLL  11101111  HHHLHHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00100000  LLHLLLLL  11011111  HHLHHHHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *01000000  LHLLLLLL  10111111  HLHHHHHH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *10000000  HLLLLLLL  01111111  LHHHHHHH  VHHHHHHL  W1111110  HLLLLLLH  10000001*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
                                                                                                             
        *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  VXXXXXXX  W0000000  XXXXXXXX  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *10000000  HLLLLLLL  01111111  LHHHHHHH  VHHHHHHL  W1111110  HLLLLLLH  10000001*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *01000000  LHLLLLLL  10111111  HLHHHHHH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00100000  LLHLLLLL  11011111  HHLHHHHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00010000  LLLHLLLL  11101111  HHHLHHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
                                                                                                             
        *00001000  LLLLHLLL  11110111  HHHHLHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000100  LLLLLHLL  11111011  HHHHHLHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000010  LLLLLLHL  11111101  HHHHHHLH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000001  LLLLLLLH  11111110  HHHHHHHL  VHHHHHHL  W1111110  HLLLLLLH  10000001*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000010  LLLLLLHL  11111101  HHHHHHLH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
                                                                                                             
        *00000100  LLLLLHLL  11111011  HHHHHLHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00001000  LLLLHLLL  11110111  HHHHLHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00010000  LLLHLLLL  11101111  HHHLHHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00100000  LLHLLLLL  11011111  HHLHHHHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *01000000  LHLLLLLL  10111111  HLHHHHHH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
                                                                                                             
        *10000000  HLLLLLLL  01111111  LHHHHHHH  VHHHHHHL  W1111110  HLLLLLLH  10000001*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  VXXXXXXX  W0000000  XXXXXXXX  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *10000000  HLLLLLLL  01111111  LHHHHHHH  VHHHHHHL  W1111110  HLLLLLLH  10000001*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *01000000  LHLLLLLL  10111111  HLHHHHHH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00100000  LLHLLLLL  11011111  HHLHHHHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
                                                                                                             
        *00010000  LLLHLLLL  11101111  HHHLHHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00001000  LLLLHLLL  11110111  HHHHLHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000100  LLLLLHLL  11111011  HHHHHLHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000010  LLLLLLHL  11111101  HHHHHHLH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000001  LLLLLLLH  11111110  HHHHHHHL  VHHHHHHL  W1111110  HLLLLLLH  10000001*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
                                                                                                             
        *00000010  LLLLLLHL  11111101  HHHHHHLH  VLHHHHLH  W0111101  LHLLLLHL  01000010*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00000100  LLLLLHLL  11111011  HHHHHLHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00001000  LLLLHLLL  11110111  HHHHLHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00010000  LLLHLLLL  11101111  HHHLHHHH  VLLLLLLL  W0000000  HHHHHHHH  11111111*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>
        *00100000  LLHLLLLL  11011111  HHLHHHHH  VHLHHLHH  W1011011  LLHLLHLL  00100100*;  <NEXT RegSendRef_ser_GX1, NEXT RegSendCaptureRef_ser_GX1>

        *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
        *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*;
        *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  00000000  XXXXXXXX  11111111*;
        *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  11111111  XXXXXXXX  00000000*;                                              
        *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  00000000  XXXXXXXX  11111111*;                                              
        *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  11111111  XXXXXXXX  00000000*;
}


