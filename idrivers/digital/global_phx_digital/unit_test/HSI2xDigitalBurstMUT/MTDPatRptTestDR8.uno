Unison:SyntaxRevision1909.7;

MTDPattern MTDPat1RptTestDR8 {
    DomainGroup Domain_Grp1 {
        PeriodRatio = 1;
        Domain D12_8G {
            DomainRatio = 1;
        }
        Domain D200M {
            DomainRatio = 8;
        }
    }
}

Domain D12_8G {
    Type Logic;

    PinList = "SerDesTxPosPins";
    PinUsage "SerDesTxPosPins" = HSI;
    DataRatio 8 = "SerDesTxPosPins";
    AliasMap LTXC_DigMap;
    Default WaveformTable WFT0;


   *00000000 00000000 00000000 00000000 00000000 * WFT0; "frame 0, cycle 1-8"
   *00000000 00000000 00000000 00000000 00000000 * WFT0; "frame 0, cycle 9-16"
   *00000000 00000000 00000000 00000000 00000000 * WFT0; "frame 0, cycle 17-24"
   *00000000 00000000 00000000 00000000 00000000 * WFT0; "frame 0, cycle 25-32"
   *00000000 00000000 00000000 00000000 00000000 * WFT0; "frame 0, cycle 33-40"
   *00000000 00000000 00000000 00000000 00000000 * WFT0; "frame 0, cycle 41-48"
   *00000000 00000000 00000000 00000000 00000000 * WFT0; "frame 0, cycle 49-56"
   *00000000 00000000 00000000 00000000 00000000 * WFT0; "frame 0, cycle 57-64"

   *11111111 11111111 11111111 11111111 11111111 * WFT0; <rpt 3> "frame 1, cycle 1-24"
   *11111111 11111111 11111111 11111111 11111111 * WFT0; <rpt 4> "frame 1, cycle 25-56"
   *11111111 11111111 11111111 11111111 11111111 * WFT0;         "frame 1, cycle 57-64"

   *00000000 11111111 00000000 11111111 00000000 * WFT0; <rpt 5>  "frame 2, cycle 1-40"
   *00000000 11111111 00000000 11111111 00000000 * WFT0; <rpt 20> "frame 2, cycle 41- frame 4 cycle 16"
   *00000000 11111111 00000000 11111111 00000000 * WFT0; <rpt 7> "frame 4, cycle 17- frame 5 cycle 64"

   *11111111 00000000 11111111 00000000 11111111 * WFT0; <rpt 16> "frame 6 - frame 7"
   *00000000 00000000 00000000 00000000 00000000 * WFT0; <rpt 32768>
   *11111111 11111111 11111111 11111111 11111111 * WFT0; <rpt 32704> 



}


Domain D200M {
    Type Logic;
    PinList = "LSPins+P_TRIG";
    PinUsage "LSPins+P_TRIG" = GX;
    PinUsage "LSPins+P_TRIG" = D96;
    AliasMap LTXC_DigMap;
    Default WaveformTable WFT0;

    *LLLLL HXHHX0* WFT0; "frame 0 "
    *HHHHH LXLLX1* WFT0; "frame 1 "
    *LHLHL HXHLH1* WFT0; <rpt 4> "frame 2-5 "
    *HLHLH LHLHL1* WFT0; <rpt 2> "frame 6-7 "
    *LLLLL HXHHX0* WFT0; <rpt 4096>
    *HHHHH LXLLX1* WFT0; <rpt 4087>
    *HHHHH LXLLX1* WFT0; 
}




















