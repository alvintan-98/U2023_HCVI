Unison:U0.2:S4.3;

Pattern PatternGX1_DspSendCapture_Parallel {
Type Logic;

PinList = "GX1_AllPins";
PinUsage  "GX1_AllPins" = GX;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

SendRef SendRef_par = "GX1_DspSend_Parallel_Pins";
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
                *HHHHHHHH  11111111  HHHHHHHH  11111111*;  <SELECT 0>
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;  <RPT SendPipeline>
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
"PF00+PF01+PH00+PH01, PE00+PE01+PG00+PG01 MaxWords=16"
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par> 
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>
                *VVLLLLLL  SS000000  VVLLLLLL  SS000000*;  <NEXT SendRef_par, NEXT CaptureRef_par>

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}

