Unison:U0.2:S4.3;

Pattern DSPPat2 {
Type Logic;
PinList = "DataPins";
PinUsage "DataPins" = D96;
AliasMap AliasMapCom;
Default WaveformTable W0;

SendRef par_send1_ref = "P0000+P0001+P0002+P0003+P0004+P0005+P0006";
SendRef par_send2_ref = "P0007+P0008";
SendRef par_send3_ref = "P0007+P0009";

$DSPPat2
    *xxxxxxxxxxxxxx*; "DSPPat2.uno LTX"
    *xxxxxxxxxxxxxx*;
    *xxxxxxxxxxxxxx*; <SELECT 0>
    *xxxxxxxxxxxxxx*; <RPT 96>
    *1111111HHHHHHH*;
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *1111111HHHHHHH*;
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *1111111HHHHHHH*;
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *1111111HHHHHHH*;
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *0000000LLLLLLL*; <NEXT par_send1_ref, NEXT par_send2_ref, NEXT par_send3_ref>
    *ZZZZZZZZZZZZZZ*; <RPT 26>
$EndSA
    *ZZZZZZZZZZZZZZ*; <RPT 10>
$LAST
    *xxxxxxxxxxxxxx*;
}

