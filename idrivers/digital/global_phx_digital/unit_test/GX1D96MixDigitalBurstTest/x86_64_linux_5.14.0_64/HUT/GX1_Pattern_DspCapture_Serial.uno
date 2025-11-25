Unison:U0.2:S4.3;

Pattern PatternGX1_DspCapture_Serial {
Type Logic;

PinList = "GX1_AllPins";
PinUsage  "GX1_AllPins" = GX;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

CaptureRef CaptureRef_ser = "GX1_DspCapture_Serial_Pins";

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
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *LLLLLLLL  00000000  00000000  LLLLLLLL*;
                *HHHHHHHH  11111111  11111111  HHHHHHHH*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *LHLHLHLH  01010101  LHLHLHLH  01010101*;
                *HLHLHLHL  10101010  HLHLHLHL  10101010*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *HLHLHLHL  10101010  10101010  HLHLHLHL*;
                *LHLHLHLH  01010101  01010101  LHLHLHLH*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;

                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>  "PG01, MaxWords=7, WordSize=11, WORD_LSB_FIRST"
                *LLLLLLLL  00000000  LVLLLLLL  01000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  01000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                                                                                
                *LLLLLLLL  00000000  LVLLLLLL  01000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  01000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                                                                                
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  01000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                                                                                
                *LLLLLLLL  00000000  LVLLLLLL  01000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  01000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                                                                                
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  01000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                                                                                
                *LLLLLLLL  00000000  LVLLLLLL  01000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                                                                                
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>
                *LLLLLLLL  00000000  LVLLLLLL  00000000*;  <NEXT CaptureRef_ser>

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}

