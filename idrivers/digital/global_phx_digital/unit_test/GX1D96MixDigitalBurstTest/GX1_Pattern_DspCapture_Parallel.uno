Unison:U0.2:S4.3;

Pattern PatternGX1_DspCapture_Parallel {
Type Logic;

PinList = "GX1_AllPins";
PinUsage  "GX1_AllPins" = GX;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

CaptureRef CaptureRef_par = "GX1_DspCapture_Parallel_Pins";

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

                *VVLLLLLL  11000000  VVLLLLLL  11000000*;  <NEXT CaptureRef_par> "PG01+PE00+PG00+PE01, MaxWords=16"
                *VVLLLLLL  10000000  VVLLLLLL  11000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  11000000  VVLLLLLL  01000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  10000000  VVLLLLLL  01000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  01000000  VVLLLLLL  11000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  00000000  VVLLLLLL  11000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  01000000  VVLLLLLL  01000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  00000000  VVLLLLLL  01000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  11000000  VVLLLLLL  10000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  10000000  VVLLLLLL  10000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  11000000  VVLLLLLL  00000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  10000000  VVLLLLLL  00000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  01000000  VVLLLLLL  10000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  00000000  VVLLLLLL  10000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  01000000  VVLLLLLL  00000000*;  <NEXT CaptureRef_par>
                *VVLLLLLL  00000000  VVLLLLLL  00000000*;  <NEXT CaptureRef_par>

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;  
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}

