Unison:U0.2:S4.3;

Pattern GX_ScanPattern1 {
Type Scan;

PinList = "PG_GX";
PinUsage  "PG_GX" = GX;

Scan ScanHdr_GX {
    Pins = "G0000", ChainLength = 80, PostFill = 0;
    Pins = "G0001", ChainLength = 80, PostFill = X;
    Pins = "G0002", ChainLength = 80, PostFill = 0;
    Pins = "G0003", ChainLength = 80, PostFill = X;
}

AliasMap LTXC_DigMap;
Default WaveformTable WFT0;

Default Background  *HLHLHLHL  10101010  LLLLHHHH  00001111*;

Comment = "
                 --------- --------- --------- --------- 
                 --------- --- PG_GX --------- ---------
                 --------- --------- --------- ---------
                 GGGGGGGG  GGGGGGGG  GGGGGGGG  GGGGGGGG
                 00000000  00000000  00000000  00000000
                 00000000  00000000  00000000  00000000
                 00000111  00000111  11222223  11222223 
                 02468024  13579135  68024680  79135791
                 --------- --------- --------- ---------
                 Output    Input     Bidirect  Bidirect
                 --------- --------- --------- ---------
";

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;                                              
                *HLHLHLHL  10101010  LLLLHHHH  00001111*;                                              
                *LLHLLHLL  00100100  10101010  HLHLHLHL*;                                              
                *LLLLLLLL  00000000  11011011  HHLHHLHH*;

                *1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
                 XXXXXXXXXX LHLHLHLHLH LLHHLLHHLH LHLHLHLHHH HHLLHHLLHH LLHHLLHHLL HHHHLHLLHL HHHHLHHHHH;
                 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101;
                 LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH;
	        * WFT0, ScanHdr_GX; 
                                              
                *LHHHHHHL  01111110  HLLLLLLH  10000001*; <RPT 10>
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *LLLLLLLL  00000000  HHHHHHHH  11111111*; 
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *LLLLLLLL  00000000  HHHHHHHH  11111111*; <RPT 40>                                             
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;                                              
                *XXXXXXXX  00000000  XXXXXXXX  11111111*; <RPT 60>
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *LLLLLLLL  00000000  HHHHHHHH  11111111*;

                *1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
                 XXXXXXXXXX LHLHLHLHLH LLHHLLHHLH LHLHLHLHHH HHLLHHLLHH LLHHLLHHLL HHHHLHLLHL HHHHLHHHHH;
                 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101;
                 LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH;
	        * WFT0, ScanHdr_GX; 


                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;   
                *HLHHHHLH  10111101  LHLLLLHL  01000010*; 
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *LLLLLLLL  00000000  HHHHHHHH  11111111*;
}













