Unison:U0.2:S4.3;

Pattern PatternGX1_CpuLoop {
Type Logic;

PinList = "GX1_AllPins";
PinUsage  "GX1_AllPins" = GX;

AliasMap LTXC_MSDMap;
Default WaveformTable WFT0;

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
                *LHHHHHHL  01111110  HLLLLLLH  10000001*; <LOOP_CPU>
                *HHHHHHLH  10111101  LHLLLLHL  01000010*; "fail on PE01"
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                              
                *LHHLLHHH  11100111  LHLHHLLL  00011000*; "fail on PE00, PG01"
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;                              
                *HLLHHLHH  11011011  LLHLLHLL  00100100*; "fail on PE01"
                *HLHHHHLH  10111101  HHLLLLHL  01000010*; "fail on PG00"
                *LHHHHHHL  01111110  HLLLLLLH  10000001*; 
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                              
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                              
                *HHHLLHHH  11100111  HHLHHLLL  00011000*; "fail on PG00, PG01"
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;                              
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                              
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                              
                *HHHHHHHL  01111110  LLLLLLLH  10000001*; "fail on PE00, PG00"
                *LLHHHHHL  01111110  LLLLLLLH  10000001*; "fail on PE01, PG00"
                *HLHHHHLH  10111101  HLLLLLHL  01000010*; "fail on PE01, PG00, PG01"
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                              
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;                              
                *HHHLLHHH  11100111  LHLHHLLL  00011000*; "fail on PG01"
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                              
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                              
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;                              
                *LHHHHHLH  10111101  LHLLLLHL  01000010*; "fail on PE00, PE01"
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                              
                *HHHLLHHH  11100111  HHLHHLLL  00011000*; "fail on PG00, PG01"
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;                              
                *HLLHHLHH  11011011  LHHLLHLL  00100100*; "fail on PE01, PG01"
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                              
                *LLHHHHHL  01111110  HLLLLLLH  10000001*; "fail on PE01"
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *LHLHLHLH  01010101  LHLHLHLH  01010101*; <ENDLOOP_CPU>
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}

