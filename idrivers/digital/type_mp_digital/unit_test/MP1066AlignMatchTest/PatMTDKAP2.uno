Unison:U0.2:S4.3;

MTDPattern PatMTDKAP2 {
    DomainGroup Domain2DomainLoopback {
        PeriodRatio = 1;
        Domain ADomain {
            DomainRatio = 8;
        }
        Domain BDomain {
            DomainRatio = 8;
        }
    }
}

Domain ADomain {

    Type Kap;
    PinList      = "ADomainPatternPins";
    DataRatio 8  = "ADomainPatternPins";
    PinUsage       "ADomainPatternPins" = MP;

    Bus Bus_APort0  { Pins = "APort0Data"; }
    Bus Bus_AP0CP   { Pins = "AP0CP"     ; }
    Bus Bus_APort1  { Pins = "APort1Data"; }
    Bus Bus_AP1CP   { Pins = "AP1CP"     ; }
    Bus Bus_APort2  { Pins = "APort2Data"; }
    Bus Bus_AP2CP   { Pins = "AP2CP"     ; }
    Bus Bus_APort3  { Pins = "APort3Data"; }
    Bus Bus_AP3CP   { Pins = "AP3CP"     ; }

    AliasMap LTXC_MPMap;
    Default WaveformTable WFT0;

/*                 .-----------------------------------------------------------------------------------------.
                   |                                        PORT 0 A                                         |
                   |                                        PORT 1 A                                         |
                   |                                        PORT 2 A                                         |
                   |                                        PORT 3 A                                         |
                   |--------------------------------------------------------------------------------+--------+
                   |D        D        D        D        D        D        D        D        D       |C       |
                   |0        1        2        3        4        5        6        7        8       |P       |
                   `--------------------------------------------------------------------------------+--------' */

                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 01010101
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX *;

                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 01010101
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX *; < RPT 533 > "frame length delay set for max data rate (for this program) of 1066Mb"

                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 01010101
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX *;

                  * 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 01010101
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX *;
}

Domain BDomain {

    Type Kap;
    PinList      = "BDomainPatternPins";
    DataRatio 8  = "BDomainPatternPins";
    PinUsage       "BDomainPatternPins" = MP;

    Bus Bus_BPort0  { Pins = "BPort0Data"; }
    Bus Bus_BP0CP   { Pins = "BP0CP"     ; }
    Bus Bus_BPort1  { Pins = "BPort1Data"; }
    Bus Bus_BP1CP   { Pins = "BP1CP"     ; }
    Bus Bus_BPort2  { Pins = "BPort2Data"; }
    Bus Bus_BP2CP   { Pins = "BP2CP"     ; }
    Bus Bus_BPort3  { Pins = "BPort3Data"; }
    Bus Bus_BP3CP   { Pins = "BP3CP"     ; }

    AliasMap LTXC_MPMap;
    Default WaveformTable WFT0;

/*                 .-----------------------------------------------------------------------------------------.
                   |                                        PORT 0 B                                         |
                   |                                        PORT 1 B                                         |
                   |                                        PORT 2 B                                         |
                   |                                        PORT 3 B                                         |
                   |--------------------------------------------------------------------------------+--------+
                   |D        D        D        D        D        D        D        D        D       |C       |
                   |0        1        2        3        4        5        6        7        8       |P       |
                   `--------------------------------------------------------------------------------+--------' */

                  * XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 *;

                  * XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 *; < RPT 533 > "frame length delay set for max data rate (for this program) of 1066Mb"

                  * XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 *;

                  * XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000
                    00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 00000000 *;
}
