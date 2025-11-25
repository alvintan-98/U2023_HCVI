Unison:U0.2:S4.3;

Pattern Scan_FX1 {
Type Scan;

PinList = "PG_ALL";
PinUsage  "PG_ALL" = FX;

Scan ScanHdr_FX1 {
    Pins = "P00", ChainLength = 80, PostFill = 0;
    Pins = "P04", ChainLength = 80, PostFill = X;
    Pins = "P08", ChainLength = 80, PostFill = 0;
    Pins = "P12", ChainLength = 80, PostFill = X;
}

AliasMap LTXC_SplitCells;
Default WaveformTable WFT0;

Default Background  *1111HHHH 1111HHHH 1111HHHH 1111HHHH *;

Comment = "
                 --------- -------- --------- --------- 
                 --------- -------- --------- ---------
                 PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP 
                 00000000  00111111 00000000  00111111 
                 01234567  89012345 01234567  89012345 
                 --------- -------- --------- ---------
";				                       
				                       
                *XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX   *;                                              
                *1111HHHH  1111HHHH 1111HHHH  1111HHHH   *;                                              
                *0000LLLL  0000LLLL 0000LLLL  0000LLLL   *;                                              
                *1111HHHH  1111HHHH 1111HHHH  1111HHHH   *;
                                                         
                *1000HLLL  0000LLLL 1000HLLL  0000LLLL   *; <RPT 10>
                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *;                                     
                *0000LLLL  1000HLLL 0000LLLL  1000HLLL   *; 
                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *;                                     
                *0000LLLL  1000HLLL 0000LLLL  1000HLLL   *;                                              
                *0001LLLH  0000LLLL 0001LLLH  0000LLLL   *; <RPT 40>                                             
                *0010LLHL  0000LLLL 0010LLHL  0000LLLL   *;                                              
                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *;                                              
                *1000HLLL  0000LLLL 1000HLLL  0000LLLL   *;                                              
                *XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX   *; <RPT 60>
                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *;                                     
                *0000LLLL  1000HLLL 0000LLLL  1000HLLL   *;

                *1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
                 XXXXXXXXXX LHLHLHLHLH LLHHLLHHLH LHLHLHLHHH HHLLHHLLHH LLHHLLHHLL HHHHLHLLHL HHHHLHHHHH;
                 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101;
                 LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH;
	        * WFT0, ScanHdr_FX1; 


                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *;                                     
                *1000HLLL  0000LLLL 1000HLLL  0000LLLL   *;
                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *;
                *0010LLHL  0000LLLL 0010LLHL  0000LLLL   *;                                              
                *0000LLLL  0100LHLL 0000LLLL  0100LHLL   *;                                              
                *0000LLLL  1000HLLL 0000LLLL  1000HLLL   *;                                              
                *0001LLLH  0000LLLL 0001LLLH  0000LLLL   *;                                              
                *0010LLHL  0000LLLL 0010LLHL  0000LLLL   *;                                              
                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *;   
                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *; 
                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *;                                     

                *1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
                 XXXXXXXXXX LHLHLHLHLH LLHHLLHHLH LHLHLHLHHH HHLLHHLLHH LLHHLLHHLL HHHHLHLLHL HHHHLHHHHH;
                 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101 0101010101;
                 LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH LHLHLHLHLH;
	        * WFT0, ScanHdr_FX1; 

                *1000HLLL  0000LLLL 1000HLLL  0000LLLL   *;
                *0100LHLL  0000LLLL 0100LHLL  0000LLLL   *;                                     
                *0000LLLL  1000HLLL 0000LLLL  1000HLLL   *;
}













