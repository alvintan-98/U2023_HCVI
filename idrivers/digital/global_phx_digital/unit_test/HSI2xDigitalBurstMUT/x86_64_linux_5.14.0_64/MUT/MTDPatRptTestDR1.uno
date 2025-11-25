Unison:SyntaxRevision1909.7;

MTDPattern MTDPat1RptTestDR1 {
    DomainGroup Domain_Grp1 {
        PeriodRatio = 1;
        Domain D12_8G {
            DomainRatio = 1;
        }
        Domain D200M {
            DomainRatio = 64 ;
        }
    }
}

Domain D12_8G {
    Type Logic;

    PinList = "SerDesTxPosPins";
    PinUsage "SerDesTxPosPins" = HSI;
    DataRatio 1 = "SerDesTxPosPins";
    AliasMap LTXC_DigMap;
    Default WaveformTable WFT0;


   *00000 * WFT0; "frame 0, cycle 1"
   *00000 * WFT0; "frame 0, cycle 2"
   *00000 * WFT0; "frame 0, cycle 3"
   *00000 * WFT0; "frame 0, cycle 4"
   *00000 * WFT0; "frame 0, cycle 5"
   *00000 * WFT0; "frame 0, cycle 6"
   *00000 * WFT0; "frame 0, cycle 7"
   *00000 * WFT0; "frame 0, cycle 8"
   *00000 * WFT0; "frame 0, cycle 9"
   *00000 * WFT0; "frame 0, cycle 10"
   *00000 * WFT0; "frame 0, cycle 11"
   *00000 * WFT0; "frame 0, cycle 12"
   *00000 * WFT0; "frame 0, cycle 13"
   *00000 * WFT0; "frame 0, cycle 14"
   *00000 * WFT0; "frame 0, cycle 15"
   *00000 * WFT0; "frame 0, cycle 16"
   *00000 * WFT0; "frame 0, cycle 17"
   *00000 * WFT0; "frame 0, cycle 18"
   *00000 * WFT0; "frame 0, cycle 19"
   *00000 * WFT0; "frame 0, cycle 20"
   *00000 * WFT0; "frame 0, cycle 21"
   *00000 * WFT0; "frame 0, cycle 22"
   *00000 * WFT0; "frame 0, cycle 23"
   *00000 * WFT0; "frame 0, cycle 24"
   *00000 * WFT0; "frame 0, cycle 25"
   *00000 * WFT0; "frame 0, cycle 26"
   *00000 * WFT0; "frame 0, cycle 27"
   *00000 * WFT0; "frame 0, cycle 28"
   *00000 * WFT0; "frame 0, cycle 29"
   *00000 * WFT0; "frame 0, cycle 30"
   *00000 * WFT0; "frame 0, cycle 31"
   *00000 * WFT0; "frame 0, cycle 32"
   *00000 * WFT0; "frame 0, cycle 33"
   *00000 * WFT0; "frame 0, cycle 34"
   *00000 * WFT0; "frame 0, cycle 35"
   *00000 * WFT0; "frame 0, cycle 36"
   *00000 * WFT0; "frame 0, cycle 37"
   *00000 * WFT0; "frame 0, cycle 38"
   *00000 * WFT0; "frame 0, cycle 39"
   *00000 * WFT0; "frame 0, cycle 40"
   *00000 * WFT0; "frame 0, cycle 41"
   *00000 * WFT0; "frame 0, cycle 42"
   *00000 * WFT0; "frame 0, cycle 43"
   *00000 * WFT0; "frame 0, cycle 44"
   *00000 * WFT0; "frame 0, cycle 45"
   *00000 * WFT0; "frame 0, cycle 46"
   *00000 * WFT0; "frame 0, cycle 47"
   *00000 * WFT0; "frame 0, cycle 48"
   *00000 * WFT0; "frame 0, cycle 49"
   *00000 * WFT0; "frame 0, cycle 50"
   *00000 * WFT0; "frame 0, cycle 51"
   *00000 * WFT0; "frame 0, cycle 52"
   *00000 * WFT0; "frame 0, cycle 53"
   *00000 * WFT0; "frame 0, cycle 54"
   *00000 * WFT0; "frame 0, cycle 55"
   *00000 * WFT0; "frame 0, cycle 56"
   *00000 * WFT0; "frame 0, cycle 57"
   *00000 * WFT0; "frame 0, cycle 58"
   *00000 * WFT0; "frame 0, cycle 59"
   *00000 * WFT0; "frame 0, cycle 60"
   *00000 * WFT0; "frame 0, cycle 61"
   *00000 * WFT0; "frame 0, cycle 62"
   *00000 * WFT0; "frame 0, cycle 63"
   *00000 * WFT0; "frame 0, cycle 64"

   *11111 * WFT0;          "frame 1, cycle 1"
   *11111 * WFT0; <rpt 17> "frame 1, cycle 2-18" 
   *11111 * WFT0; <rpt 14> "frame 1, cycle 19-32"
   *11111 * WFT0;          "frame 1, cycle 33"
   *11111 * WFT0;          "frame 1, cycle 34"
   *11111 * WFT0; <rpt 15> "frame 1, cycle 35-49"
   *11111 * WFT0; <rpt 44> "frame 1, cycle 50- frame 2 29"
   *11111 * WFT0; <rpt 35> "frame 2, cycle 30-64"


   *01010 * WFT0; < rpt 512>  "frame 3- 10 cycle 64"
   *10101 * WFT0; < rpt 3392>  "frame 11- 63 cycle 64"
   *11111 * WFT0; < rpt 262144> "frame 64 - frame 4160"
   *00000 * WFT0; < rpt 258048> "frame 4161 - frame "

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
    *HHHHH LXLLX1* WFT0; "frame 2 "
    *LHLHL HXHLX1* WFT0; <rpt 8> " frame 3-10"
    *HLHLH LXLHX1* WFT0; <rpt 53> "frame 11-64"
    *HHHHH LXLLX1* WFT0; <rpt 4096>
    *LLLLL HXHHX0* WFT0; <rpt 4031>
    *LLLLL HXHHX0* WFT0; 
}
















