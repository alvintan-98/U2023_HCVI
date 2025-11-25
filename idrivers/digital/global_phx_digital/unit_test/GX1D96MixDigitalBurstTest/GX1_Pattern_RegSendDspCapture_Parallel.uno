Unison:U0.2:S4.3;

Pattern PatternGX1_RegSendDspCapture_Parallel {
Type Logic;

PinList = "GX1_AllPins";
PinUsage  "GX1_AllPins" = GX;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

RegSendRef RegSendRef_par = "GX1_RegSend_Parallel_Pins";
CaptureRef RegSendCaptureRef_par = "GX1_RegSendDspCapture_Parallel_Pins";

Comment = "
                 --------- --------- --------- ---------
                 GX1_PinsE GX1_PinsF GX1_PinsG GX1_PinsH
                 --------- --------- --------- ---------
                 PPPPPPPP  PPPPPPPP  PPPPPPPP  PPPPPPPP
                 EEEEEEEE  FFFFFFFF  GGGGGGGG  HHHHHHHH
                 00000000  00000000  00000000  00000000
                 01234567  01234567  01234567  01234567
                 --------- --------- --------- ---------
                 Output    Input     Bidirect  Bidirect
                 --------- --------- --------- ---------
";                                            
                                              
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *LLLLLLLL  00000000  LLLLLLLL  00000000*;
                *HHHHHHHH  11111111  HHHHHHHH  11111111*;  
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;  <RPT 224>
                *LLLLLLLL  00000000  00000000  LLLLLLLL*;
                *HHHHHHHH  11111111  11111111  HHHHHHHH*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *LHLHLHLH  01010101  LHLHLHLH  01010101*;
                *HLHLHLHL  10101010  HLHLHLHL  10101010*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *HLHLHLHL  10101010  10101010  HLHLHLHL*;
                *LHLHLHLH  01010101  01010101  LHLHLHLH*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;

                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par> "PF00+PF01, PE00+PE01 MaxWords=16"
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>
                *VVLLLLLL  WW000000  LLLLLLLL  00000000*;  <NEXT RegSendRef_par, NEXT RegSendCaptureRef_par>

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}

