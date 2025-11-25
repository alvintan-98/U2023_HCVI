Unison:U0.2:S4.3;

Pattern PatternD96_Scan {
Type Scan;

PinList = "D96_AllPins";
PinUsage  "D96_AllPins" = D96;

AliasMap LTXC_DigMap;
Default WaveformTable WFT0;

Scan ScanHdr_D96 {
    Pins = "PA00", ChainLength = 80, PostFill = 0;
    Pins = "PB00", ChainLength = 80, PostFill = X;
}

Default Background  *00000000LLLLLLLLXXXXXXX0XXXXXXXL*;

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
                                                 
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  LLLLLLLL  00000000  LLLLLLLL*;
                *11111111  HHHHHHHH  11111111  HHHHHHHH*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  LLLLLLLL  LLLLLLLL  00000000*;
                *11111111  HHHHHHHH  HHHHHHHH  11111111*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *01010101  LHLHLHLH  01010101  LHLHLHLH*;
                *10101010  HLHLHLHL  10101010  HLHLHLHL*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *10101010  HLHLHLHL  HLHLHLHL  10101010*;
                *01010101  LHLHLHLH  LHLHLHLH  01010101*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH*;
                *00010000  LLLHLLLL  11101111  HHHLHHHH*;
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00000100  LLLLLHLL  11111011  HHHHHLHH*;
                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000001  LLLLLLLH  11111110  HHHHHHHL*;
$scanvector1
*1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
 XXXXXXXXXX LHLHLHLHLH LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
* WFT0, ScanHdr_D96;   "fail,  scanReg = 1, scan bits 11..20, cycles 32..41"

                *00000010  LLLLLLHL  11111101  HHHHHHLH*;
                *00000100  LLLLLHLL  11111011  HHHHHLHH*;
                *00001000  LLLLHLLL  11110111  HHHHLHHH*;
                *00010000  LLLHLLLL  11101111  HHHLHHHH*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH*;
                *10000000  HLLLLLLL  01111111  LHHHHHHH*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
                *00000000  XXXXXXXX  XXXXXXXX  XXXXXXXX*;
}                          
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
                           
