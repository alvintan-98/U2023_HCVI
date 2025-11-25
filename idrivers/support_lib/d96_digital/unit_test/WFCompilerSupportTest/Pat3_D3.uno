Unison:U1.0c:S5.3;
Pattern VPat3_D3 {

Comment = "This is multi-line object comments added to the pattern.
This is where we need to describe OLD and NEW syntax.

 PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP
 00000000 00000000 00000000 00000000
 00000000 00111111 11112222 22222233
 01234567 89012345 67890123 45678901
 -------- -------- -----------------
 AllBids
 -------- -------- -----------------
 
Mode Digital;  - No longer a setting
Type Generic;  - Changed to Logic/Scan/KeepAlive/APG
Default SignalHeader Hd1;  - Using PinList

";

Type Logic;
PinList = "AllOuts+AllIns+AllBids";
PinUsage "AllOuts+AllIns+AllBids" = D96;
AliasMap WFCompilerAliasMap2;
Default WaveformTable WNRZ3;
Default Vector *XXXXXXXX aaaaaaaa XXXXXXXX XXXXXXXX*;

$Pat3Nrz3
 * XXXXXXXX aaaaaaaa XXXXXXXX aaaaaaaa * WNRZ3; < RPT 2 > "Format NRZ3"
 * XXXXXXXX aaaaaaaa XXXXXXXX aaaaaaaa * WNRZ3;
 * XXXXXXXX bbbbbbbb XXXXXXXX bbbbbbbb * WNRZ3;
 * XXXXXXXX cccccccc XXXXXXXX cccccccc * WNRZ3;
 * XXXXXXXX dddddddd XXXXXXXX dddddddd * WNRZ3;
 * XXXXXXXX eeeeeeee XXXXXXXX eeeeeeee * WNRZ3;
 * XXXXXXXX ffffffff XXXXXXXX ffffffff * WNRZ3;
 * XXXXXXXX gggggggg XXXXXXXX gggggggg * WNRZ3;
 * XXXXXXXX hhhhhhhh XXXXXXXX hhhhhhhh * WNRZ3;
 * XXXXXXXX hhhhhhhh hhhhhhhh XXXXXXXX * WNRZ3; "Switch the Bidirection Pins"
 * XXXXXXXX hhhhhhhh hhhhhhhh XXXXXXXX * WNRZ3;
 * XXXXXXXX gggggggg gggggggg XXXXXXXX * WNRZ3;
 * XXXXXXXX ffffffff ffffffff XXXXXXXX * WNRZ3; 
 * XXXXXXXX eeeeeeee eeeeeeee XXXXXXXX * WNRZ3;
 * XXXXXXXX dddddddd dddddddd XXXXXXXX * WNRZ3; 
 * XXXXXXXX cccccccc cccccccc XXXXXXXX * WNRZ3;
 * XXXXXXXX bbbbbbbb bbbbbbbb XXXXXXXX * WNRZ3;
 * XXXXXXXX aaaaaaaa aaaaaaaa XXXXXXXX * WNRZ3;
 * XXXXXXXX aaaaaaaa XXXXXXXX aaaaaaaa * WNRZ3;"Start Validation"
 * XXXXXXXX hhhhhhhh XXXXXXXX hhhhhhhh * WNRZ3;"  Preload with 1"
 * zzzzzzzz aaaaaaaa XXXXXXXX aaaaaaaa * WNRZ3;
 * oooooooo bbbbbbbb XXXXXXXX bbbbbbbb * WNRZ3;
 * XXXXXXXX bbbbbbbb XXXXXXXX bbbbbbbb * WNRZ3;
$Pat3Nrz3a
 * XXXXXXXX hhhhhhhh XXXXXXXX hhhhhhhh * WNRZ3;"  Preload with 1"
 * zzzzzzzz cccccccc XXXXXXXX cccccccc * WNRZ3;
 * oooooooo dddddddd XXXXXXXX dddddddd * WNRZ3;
 * XXXXXXXX dddddddd XXXXXXXX dddddddd * WNRZ3;
$Pat3Nrz3b
 * XXXXXXXX hhhhhhhh XXXXXXXX hhhhhhhh * WNRZ3;"  Preload with 1"
 * zzzzzzzz eeeeeeee XXXXXXXX eeeeeeee * WNRZ3;
 * XXXXXXXX aaaaaaaa XXXXXXXX aaaaaaaa * WNRZ3;"  Preload with 0"
 * oooooooo ffffffff XXXXXXXX ffffffff * WNRZ3;
 * XXXXXXXX ffffffff XXXXXXXX ffffffff * WNRZ3;
$Pat3Nrz3c
 * XXXXXXXX hhhhhhhh XXXXXXXX hhhhhhhh * WNRZ3;"  Preload with 1"
 * zzzzzzzz gggggggg XXXXXXXX gggggggg * WNRZ3;
 * XXXXXXXX aaaaaaaa XXXXXXXX aaaaaaaa * WNRZ3;"  Preload with 0"
 * oooooooo hhhhhhhh XXXXXXXX hhhhhhhh * WNRZ3;
 * XXXXXXXX aaaaaaaa aaaaaaaa XXXXXXXX * WNRZ3;
 * XXXXXXXX aaaaaaaa aaaaaaaa XXXXXXXX * WNRZ3;
}
