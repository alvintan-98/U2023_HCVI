Unison:U0.2:S4.3;

Pattern Scan_DPIN {
Type Scan;

PinList = "PG_DPIN";
PinUsage  "PG_DPIN" = D96;

Scan ScanHdr_D96 {
    Pins = "D0000", ChainLength = 80, PostFill = 0;
    Pins = "D0001", ChainLength = 80, PostFill = X;
    Pins = "D0002", ChainLength = 80, PostFill = 0;
    Pins = "D0003", ChainLength = 80, PostFill = X;
}

AliasMap LTXC_SplitCells;
Default WaveformTable WFT0;

Default Background  *11111111  HHHHHHHH *;

Comment = "
                 --------- --------- -- 
                 ------PG_DPIN-----   -
                 --------- --------- --
                 DDDDDDDD  DDDDDDDD   
                 00000000  00000000   
                 00000000  00000000   
                 00000111  00000111    
                 02468024  13579135   
                 --------- --------- --
                 Input     Output     
                 --------- --------- --
";

                *XXXXXXXX  XXXXXXXX   *;                                              
                *11111111  HHHHHHHH   *;                                              
                *00000000  LLLLLLLL   *;                                              
                *11111111  HHHHHHHH   *;
                                      
                *10000000  HLLLLLLL   *; <RPT 10>
                *01000000  LHLLLLLL   *;                                     
                *00001000  LLLLHLLL   *; 
                *01000000  LHLLLLLL   *;                                     
                *00001000  LLLLHLLL   *;                                              
                *00010000  LLLHLLLL   *; <RPT 40>                                             
                *00100000  LLHLLLLL   *;                                              
                *01000000  LHLLLLLL   *;                                              
                *10000000  HLLLLLLL   *;                                              
                *XXXXXXXX  XXXXXXXX   *; <RPT 60>
                *01000000  LHLLLLLL   *;                                     
                *00001000  LLLLHLLL   *;

                *1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
                 XXXXXXXXXX LHLHLHLHLH LLHHLLHHLH LHLHLHLHHH HHLLHHLLHH LLHHLLHHLL HHHHLHLLHL HHHHLHHHHH;
                 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101;
                 LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH;
	        * WFT0, ScanHdr_D96; 


                *01000000  LHLLLLLL   *;                                     
                *10000000  HLLLLLLL   *;
                *01000000  LHLLLLLL   *;
                *00100000  LLHLLLLL   *;                                              
                *00000100  LLLLLHLL   *;                                              
                *00001000  LLLLHLLL   *;                                              
                *00010000  LLLHLLLL   *;                                              
                *00100000  LLHLLLLL   *;                                              
                *01000000  LHLLLLLL   *;   
                *01000000  LHLLLLLL   *; 
                *01000000  LHLLLLLL   *;                                     
                *10000000  HLLLLLLL   *;
                *01000000  LHLLLLLL   *;                                     
                *00001000  LLLLHLLL   *;
}













