Unison:U0.2:S4.3;

Pattern Mix_Scan_GX {
Type Scan;

PinList = "PG_DPIN+PG_GX";
PinUsage  "PG_DPIN" = D96;
PinUsage  "PG_GX" = GX;

Scan ScanHdr_GX {
    Pins = "G0000", ChainLength = 64, PostFill = 0;
    Pins = "G0001", ChainLength = 64, PostFill = X;
    Pins = "G0002", ChainLength = 64, PostFill = 0;
    Pins = "G0003", ChainLength = 64, PostFill = X;
}

AliasMap LTXC_DigMap;
Default WaveformTable WFT0;

Default Background  *11111111  HHHHHHHH  11111111  HHHHHHHH  HLHLHLHL  10101010  LLLLHHHH  00001111*;

Comment = "
                 --------- --------- --------- ---------|--------- --------- --------- --------- 
                 --------- -------PG_DPIN----- ---------|--------- --- PG_GX --------- ---------
                 --------- --------- --------- ---------|--------- --------- --------- ---------
                 DDDDDDDD  DDDDDDDD  DDDDDDDD  DDDDDDDD |GGGGGGGG  GGGGGGGG  GGGGGGGG  GGGGGGGG
                 00000000  00000000  00000000  00000000 |00000000  00000000  00000000  00000000
                 00000000  00000000  00000000  00000000 |00000000  00000000  00000000  00000000
                 00000111  00000111  11222223  11222223 |00000111  00000111  11222223  11222223 
                                 02468024  13579135  68024680  79135791 |02468024  13579135  68024680  79135791
                 --------- --------- --------- ---------|--------- --------- --------- ---------
                 Input     Output    Bidirect  Bidirect  Output    Input     Bidirect  Bidirect
                 --------- --------- --------- ---------|--------- --------- --------- ---------
";

                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX*;                                              
                *11111111  HHHHHHHH  11111111  HHHHHHHH  HLHLHLHL  10101010  LLLLHHHH  00001111*;                                              
                *00000000  LLLLLLLL  LLLLLLLL  00000000  LLHLLHLL  00100100  10101010  HLHLHLHL*;                                              
                *11111111  HHHHHHHH  HHHHHHHH  11111111  LLLLLLLL  00000000  11011011  HHLHHLHH*;
                                                                                      
                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*; <RPT 10>
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*; 
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00010000  LLLHLLLL  11101111  HHHLHHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*; <RPT 40>                                             
                *00100000  LLHLLLLL  11011111  HHLHHHHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*;                                              
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  00000000  XXXXXXXX  11111111*; <RPT 60>
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;

                *1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111;
                 XXXXXXXXXX LHLHLHLHLH LLHHLLHHLH LHLHLHLHHH HHLLHHLLHH LLHHLLHHLL HHHH;
                 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101;
                 LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLH;
	        * WFT0, ScanHdr_GX; 


                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;
                *00100000  LLHLLLLL  11011111  HHLHHHHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *00000100  LLLLLHLL  11111011  HHHHHLHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00010000  LLLHLLLL  11101111  HHHLHHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;                                              
                *00100000  LLHLLLLL  11011111  HHLHHHHH  HHLHHLHH  11011011  LLHLLHLL  00100100*;                                              
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;   
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*; 
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     

                *1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111;
                 XXXXXXXXXX LHLHLHLHLH LLHHLLHHLH LHLHLHLHHH HHLLHHLLHH LLHHLLHHLL HHHH;
                 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101;
                 LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLH;
	        * WFT0, ScanHdr_GX; 


                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*; 
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                              
                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*;  
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *00001000  LLLLHLLL  11110111  HHHHLHHH  LLLLLLLL  00000000  HHHHHHHH  11111111*;
                *01000000  LHLLLLLL  10111111  HLHHHHHH  HLHHHHLH  10111101  LHLLLLHL  01000010*;                                     
                *XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  XXXXXXXX  00000000  XXXXXXXX  11111111*; 
                *10000000  HLLLLLLL  01111111  LHHHHHHH  LHHHHHHL  01111110  HLLLLLLH  10000001*; 

}


