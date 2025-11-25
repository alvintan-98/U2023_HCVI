Unison:U1.0c:S5.3;

Pattern Pat18 {
Type Logic;

PinList = "P0D4+P0D6+P1D4+P1D6";
DataRatio 8 = "P0D4+P0D6+P1D4+P1D6";
PinUsage  "P0D4+P0D6+P1D4+P1D6" = MP;

Bus Bus_P0D4 { Pins = "P0D4"; }
Bus Bus_P0D6 { Pins = "P0D6"; }
Bus Bus_P1D4 { Pins = "P1D4"; }
Bus Bus_P1D6 { Pins = "P1D6"; }

AliasMap LTXC_MPMap;
Default WaveformTable WFT0;

*00000000 00000000 LLLLLLLL LLLLLLLL* ; "fails none"
*00000001 00000000 LLLLLLLL LLLLLLLL* ; "fails P1D4 on cycle 16"
*00000000 00000000 LLLLLLLL LLLLLLLL* ; "fails none"
*00000000 00000001 LLLLLLLL LLLLLLLL* ; "fails P1D6 on cycle 32"
*00000000 00000000 LLLLLLLL LLLLLLLL* ; "fails none"
*10000000 10000000 LLLLLLLL LLLLLLLL* ; "fails P1D4 and P1D6 on cycle 41"
*00000000 00000000 LLLLLLLL LLLLLLLL* ; "fails none"
}
