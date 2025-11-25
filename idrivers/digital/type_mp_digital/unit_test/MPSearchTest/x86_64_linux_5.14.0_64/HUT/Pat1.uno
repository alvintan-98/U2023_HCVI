Unison:U1.0c:S5.3;

Pattern Pat1 {
Type Logic;

PinList = "PG_A_SE";
DataRatio 8 = "PG_A_SE";
PinUsage  "PG_A_SE" = MP;

Bus Bus_PG_SE_P0_P1 { Pins = "PG_SE_P0_P1"; }
Bus Bus_P0CP { Pins = "P0CP"; }
Bus Bus_PG_SE_P1_P0 { Pins = "PG_SE_P1_P0"; }
Bus Bus_P1CP { Pins = "P1CP"; }
Bus Bus_PG_SE_P2_P3 { Pins = "PG_SE_P2_P3"; }
Bus Bus_P2CP { Pins = "P2CP"; }
Bus Bus_PG_SE_P3_P2 { Pins = "PG_SE_P3_P2"; }
Bus Bus_P3CP { Pins = "P3CP"; }
Bus Bus_PG_SE_P4_P6 { Pins = "PG_SE_P4_P6"; }
Bus Bus_PG_SE_P6_P4 { Pins = "PG_SE_P6_P4"; }
Bus Bus_PG_SE_P4_P5 { Pins = "PG_SE_P4_P5"; }
Bus Bus_P4CP { Pins = "P4CP"; }
Bus Bus_PG_SE_P5_P4 { Pins = "PG_SE_P5_P4"; }
Bus Bus_P5D0 { Pins = "P5D0"; }
Bus Bus_P5CP { Pins = "P5CP"; }
Bus Bus_P6CP { Pins = "P6CP"; }

AliasMap LTXC_MPMap;
Default WaveformTable WFT0;

/*
.-----------------------------------------------------------------------------------------.
|D0       D1       D2       D3       D4       D5       D6       D7       D8       CP      | PORT 0
|-----------------------------------------------------------------------------------------|
|D0       D1       D2       D3       D4       D5       D6       D7       D8       CP      | PORT 1
|-----------------------------------------------------------------------------------------|
|D0       D1       D2       D3       D4       D5       D6       D7       D8       CP      | PORT 2
|-----------------------------------------------------------------------------------------|
|D0       D1       D2       D3       D4       D5       D6       D7       D8       CP      | PORT 3
|-----------------------------------------------------------------------------------------|
|D0       D1       D2       D3       D4       D5                                          | PORT 4
|-----------------------------------------------------------------------------------------|
|D0       D1       D2       D3       D4       D5                                          | PORT 6
|-----------------------------------------------------------------------------------------|
|D6       D7       D8       CP                                                            | PORT 4
|-----------------------------------------------------------------------------------------|
|D4       D5       D2       D0                                                            | PORT 5
|-----------------------------------------------------------------------------------------|
|CP                                                                                       | PORT 5
|-----------------------------------------------------------------------------------------|
|CP                                                                                       | PORT 6
'-----------------------------------------------------------------------------------------'
*/

*00000000 00000000 00000001 00000010 00000100 00001000 00010000 00100000 01000000 01010101
 LLLLLLLL LLLLLLLL LLLLLLLH LLLLLLHL LLLLLHLL LLLLHLLL LLLHLLLL LLHLLLLL LHLLLLLL LHLHLHLH
 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 01010101
 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LHLHLHLH
 00000000 00000000 00000000 00000000 00000000 00000000
 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL
 00000000 00000000 00000000 01010101
 LLLLLLLL LLLLLLLL LLLLLLLL LHLHLHLH
 01010101 
 LHLHLHLH*;

*01000000 10000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 01010101
 LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LHLHLHLH
 00000000 00000000 00000000 00000000 00000000 00000000 00000001 00000010 00000100 01010101
 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLH LLLLLLHL LLLLLHLL LHLHLHLH
 00000000 00000000 00000000 00000000 00000000 00000000
 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL
 00000000 00000000 00000000 01010101
 LLLLLLLL LLLLLLLL LLLLLLLL LHLHLHLH
 01010101
 LHLHLHLH*;

*00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 01010101
 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LHLHLHLH
 00000100 00001000 00010000 00100000 01000000 10000000 00000000 00000000 00000000 01010101
 LLLLLHLL LLLLHLLL LLLHLLLL LLHLLLLL LHLLLLLL HLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LHLHLHLH
 00000000 00000000 00000000 00000000 00000000 00000000
 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL
 00000000 00000000 00000000 01010101
 LLLLLLLL LLLLLLLL LLLLLLLL LHLHLHLH
 01010101
 LHLHLHLH*;

*00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 01010101
 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LHLHLHLH
 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 01010101
 LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LLLLLLLL LHLHLHLH
 00000010 00000100 00001000 00010000 00100000 01000000
 LLLLLLHL LLLLLHLL LLLLHLLL LLLHLLLL LLHLLLLL LHLLLLLL
 00010000 00100000 01000000 01010101
 LLLHLLLL LLHLLLLL LHLLLLLL LHLHLHLH
 01010101
 LHLHLHLH*;
}
