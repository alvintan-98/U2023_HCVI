Unison:U1.0c:S5.3;
Pattern VPatA {
Comment = "This is multi-line object comments added to the pattern.
This is where we need to describe OLD and NEW syntax.

 PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP
 00000000 00000000 00000000 00000000
 00000000 00111111 11112222 22222233
 01234567 89012345 67890123 45678901
 -------- -------- -----------------
 AllOuts  AllIns   AllBids
 -------- -------- -----------------

";

Type Logic;
PinList = "AllPins2";
SubsetPins SubsetAllIns = "AllIns2";


PinUsage "AllPins2" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX*;


$first_vector_label
*c101111c* TS01, SubsetAllIns; "vector 0"
*C011111C* TS01, SubsetAllIns;  "vector 1"
*1101111C* TS01, SubsetAllIns;  "vector 2"
*C110111C* TS01, SubsetAllIns;  "vector 3"
*C1110111* TS01, SubsetAllIns;  "vector 4"
*11111011* TS01, SubsetAllIns;  "vector 5"
*11111101* TS01, SubsetAllIns;  "vector 6"
*C1111110* TS01, SubsetAllIns;  "vector 7"
*11111101* TS01, SubsetAllIns;  "vector 8"
*C1111011* TS01, SubsetAllIns;  "vector 9"
*11110111* TS01, SubsetAllIns;  "vector 10"
*C1101111* TS01, SubsetAllIns;  "vector 11"
*11011111* TS01, SubsetAllIns;  "vector 12"
*C0111111* TS01, SubsetAllIns;  "vector 13"
*01111111* TS01, SubsetAllIns;  "vector 14"

}









