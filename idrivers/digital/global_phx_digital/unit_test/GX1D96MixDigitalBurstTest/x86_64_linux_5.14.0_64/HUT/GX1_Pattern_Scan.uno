Unison:U0.2:S4.3;

Pattern PatternGX1_Scan {
Type Scan;

PinList = "GX1_AllPins";
PinUsage  "GX1_AllPins" = GX;

AliasMap LTXC_DigMap;
Default WaveformTable WFT0;

Scan ScanHdr_GX1 {
    Pins = "PE00", ChainLength = 80, PostFill = X;
    Pins = "PF00", ChainLength = 80, PostFill = 0;
}

Default Background  *XXXXXXXX 00000000 XXXXXXX0 XXXXXXXL*;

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
                                              
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*; "#0"
                *LLLLLLLL  00000000  LLLLLLLL  00000000*;
                *HHHHHHHH  11111111  HHHHHHHH  11111111*;
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;
                *LLLLLLLL  00000000  00000000  LLLLLLLL*;
                *HHHHHHHH  11111111  11111111  HHHHHHHH*;
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;
                *LHLHLHLH  01010101  LHLHLHLH  01010101*;
                *HLHLHLHL  10101010  HLHLHLHL  10101010*; "#8"
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;
                *HLHLHLHL  10101010  10101010  HLHLHLHL*;
                *LHLHLHLH  01010101  01010101  LHLHLHLH*;
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*; "#16"
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*; "#24"
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;

*XXXXXXXXXX LHLHLHLHLH LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
 1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
* WFT0, ScanHdr_GX1;   "fail,  scanReg = 1, scan bits 11..20, cycles 38..47"

                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHHLLHHH  11100111  LLLHHLLL  00011000*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;

*LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH HLLLHHHLLL HLHLHLHLHL;
 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111 1000111000 1010101010;
* WFT0, ScanHdr_GX1;

                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;
                *XXXXXXXX  00000000  XXXXXXXX  XXXXXXXX*;
}
