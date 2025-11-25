Unison:U0.2:S4.3;

Pattern ScanPat3 {
Type Scan;
PinList = "AllPins";
Scan ScanHdrA {
    Pins = "P00", ChainLength = 80, PostFill = 0;
    Pins = "P01", ChainLength = 80, PostFill = x;
}
PinUsage "AllPins" = D96;

AliasMap AliasMap1;
Default WaveformTable W0;
Default Background  *1xxxxxxxxxxxxxxxxxxxxxxxxxxxxx0L*;
Background BV1      *1x00000000000000000000000000000L*;
Background BV8      *1x11111111111111111111111111111L*;


$ScanPat3
    *xxxxxxxxxx1Hxxxxxxxxxxxxxxxxxxxx*; "ScanPat3.uno LTX"
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;

$scanvector31
*1000111000 1010101010 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
 xxxxxxxxxx LHLHLHLHLH LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
* scan_md, ScanHdrA;   "fail,  scanReg = 1, scan bits 11..20, cycles 16..25"

    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;
$scanvector32
*1110000000 0000001000 0000000000 0000000000 0000000000 1110000001 1111000000 00;
 HHHLLHLLLL LLLLLLLLLL LLLLLLLLLL LLLLLLLLLL LLLLLLLLLL HHHLLLLLLH HHHHLLLLLL LL;
* scan_md, ScanHdrA, BV8;   "fails,  scanReg = 2  background fails pin 31 (cycles 96.175), scan fails bit 6 (cycle 101), 17 (cycle 112)"

    *xx1Lxxxxxxxx0Hxxxxxxxxxxxxxxxxxx*;  "fail pin 3, 13 (cycle 176)"
    *xxxx1Lxxxxxxxx0Hxxxxxxxxxxxxxxxx*;  "fail pin 5, 15 (cycle 177)"
    *xxxxxx1Lxxxxxxxx0Hxxxxxxxxxxxxxx*;  "fail pin 7, 17 (cycle 178)"
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;

$scanvector33
*1000111000 0101010101 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
 xxxxxxxxxx LHLHLHLHLH LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
* scan_md, ScanHdrA; "passing scan vector, scanReg = 3"

    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;

$scanvector34
*1000111000 0101010101 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
 xxxxxxxxxx LHLHLHLHLH LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
* scan_md, ScanHdrA; "passing scan vector, scanReg = 4"

    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;

$scanvector35
*1000111000 1101010101 0011101100 0101010101 1100110011 0011001100 1111000010 1111111111;
 xxxxxxxxxx LHLHLHLHLH LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
* scan_md, ScanHdrA; "fails, scanReg = 5, scan bits 11 (cycle ), 25 (cycle )"

    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;

$scanvector36
*1000111000 0101010101 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
 xxxxxxxxxx LHLHLHLHLH LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
* scan_md, ScanHdrA; "passing scan vector, scanReg = 6"

    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;

$scanvector37
*1000111000 0101010101 1011001100 0101010101 1100010011 0011001100 1111000010 1111111111;
 xxxxxxxxxx LHLHLHLHLH LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
* scan_md, ScanHdrA; "fails, scanReg = 7, scan bits 21 (cycle ), 45 (cycle )"

    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;

$scanvector38
*1000111000 0101010101 0011001100 0101010101 1100110011 0011001100 1111010010 1111111110;
 xxxxxxxxxx LHLHLHLHLH LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
* scan_md, ScanHdrA; "fails, scanReg = 8, scan bits 66 (cycle ), 80 (cycle )"


    *xxxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *xxxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;
$EndSA3
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; <RPT 500>
$LAST3
    *xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; 
}





