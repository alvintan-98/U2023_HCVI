Unison:U0.2:S4.3;

Pattern ScanPat7{
Type Scan;
PinList = "PinGroupSHd1";
Scan ScanHdr7 {
    Pins = "P00", ChainLength = 80, PreFill = 0;
    Pins = "P16", ChainLength = 80, PreFill = x;
}

PinUsage "PinGroupSHd1" = D96;
AliasMap AliasMap1;
Default WaveformTable W0;
Default Background  *1Hxxxxxxxxxxxxxxxxxxxxxxxxxxxx0L*;
Background BV1      *1H00000000000000000000000000001H*;

$ScanPat7
    *0Lxxxxxxxx1Hxxxxxxxxxxxxxxxxxxxx*; "ScanPat7.uno LTX"
    *0Lxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *1Hxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *1Hxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;
    *1Hxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*;

$scanvector1
*1000111010 1010101010 0011001100 0101010101 1100110011 0011001100 1111000010 1111111111;
 HLLLHHHLHL HLHLHLHLHL LLHHLLHHLL LHLHLHLHLH HHLLHHLLHH LLHHLLHHLL HHHHLLLLHL HHHHHHHHHH;
* scan_md, ScanHdr7;

    *1Hxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *0Lxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *0Lxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;

$scanvector2
*1010000000 0000000000 0000000000 0000000000 0000000000 0000000000 0000000000 00;
 HLHLLLLLLL LLLLLLLLLL LLLLLLLLLL LLLLLLLLLL LLLLLLLLLL LLLLLLLLLL LLLLLLLLLL LL;
* scan_md, ScanHdr7, BV1;

    *0Lxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *0Lxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *0Lxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;

$scanvector3
*111 0011010000 0000000000 0000000000 0000000000 0000000000 1110000001 1111000000 00;
     LLHHLHLLLL LLLLLLLLLL LLLLLLLLLL LLLLLLLLLL LLLLLLLLLL HHHLLLLLLH HHHHLLLLLL LL;
* scan_md, ScanHdr7, BV1; 

    *1Hxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *1Hxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *1Hxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;

    *1Hxxxxxxxxxx0Lxxxxxxxxxxxxxxxxxx*; 
    *1Hxxxxxxxxxxxx1Hxxxxxxxxxxxxxxxx*;
    *1Hxxxxxxxxxxxxxx0Lxxxxxxxxxxxxxx*;
$EndSA
    *1Hxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; <RPT 10>
$LAST
    *1Hxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx*; 
}














