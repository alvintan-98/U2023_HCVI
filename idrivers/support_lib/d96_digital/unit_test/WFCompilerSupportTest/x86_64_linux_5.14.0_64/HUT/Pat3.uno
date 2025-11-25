Unison:U1.0c:S5.3;
Pattern VPat3 {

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
Default WaveformTable WNRZ;
Default Vector *XXXXXXXX 00000000 XXXXXXXX XXXXXXXX*;

$Pat3
 * xxxxxxxx 00000000 xxxxxxxx 00000000 *; < RPT 2 >
 * LLLLLLLL 00000000 LLLLLLLL 00000000 *;
 * LLLLLLLL 00000000 LLLLLLLL 00000000 *;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 *;
 * LLLLLLLL 00000000 LLLLLLLL 00000000 *;
 * LLLLLLLL 00000000 LLLLLLLL 00000000 *;
 * HLLLLLLL 10000000 HLLLLLLL 10000000 *;
 * LHLLLLLL 01000000 LHLLLLLL 01000000 *;
 * LLHLLLLL 00100000 LLHLLLLL 00100000 *;
 * LLLHLLLL 00010000 LLLHLLLL 00010000 *;
 * LLLLHLLL 00001000 LLLLHLLL 00001000 *;
 * LLLLLHLL 00000100 LLLLLHLL 00000100 *;
 * LLLLLLHL 00000010 LLLLLLHL 00000010 *;
 * LLLLLLLH 00000001 LLLLLLLH 00000001 *;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 *;
 * LHHHHHHH 01111111 LHHHHHHH 01111111 *;
 * HLHHHHHH 10111111 HLHHHHHH 10111111 *;
 * HHLHHHHH 11011111 HHLHHHHH 11011111 *;
 * HHHLHHHH 11101111 HHHLHHHH 11101111 *;
 * HHHHLHHH 11110111 HHHHLHHH 11110111 *;
 * HHHHHLHH 11111011 HHHHHLHH 11111011 *;
 * HHHHHHLH 11111101 HHHHHHLH 11111101 *;
 * HHHHHHHL 11111110 HHHHHHHL 11111110 *;
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WNRZ; < RPT 2 > "Format NRZ/NRZC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WNRZ;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WNRZ;
 * RRRRRRRR 00000000 RRRRRRRR 00000000 * WNRZ; "Compare Low"
 * SSSSSSSS 11111111 SSSSSSSS 11111111 * WNRZ; "Compare High"
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WNRZ; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WNRZ;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WNRZ; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;
 * SSSSSSSS 11111111 11111111 SSSSSSSS * WNRZ; "Compare High" 
 * RRRRRRRR 00000000 00000000 RRRRRRRR * WNRZ; "Compare Low"
 * HHHHHHHH kkkkkkkk kkkkkkkk HHHHHHHH * WNRZ;  "Compliment"
 * LLLLLLLL KKKKKKKK KKKKKKKK LLLLLLLL * WNRZ;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WNRZ;
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WNRZ; "Validate waveshape here -- search for transitions"
 * oooooooo 11111111 11111111 HHHHHHHH * WNRZ;
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WNRZ; "Compliment"
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WNRZ;
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WNRZ;
 * PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP * WNRZ; "Edge Float"
 * pppppppp pppppppp pppppppp pppppppp * WNRZ; "Edge Data Float"
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WNRZ;
 * pppppppp pppppppp pppppppp pppppppp * WNRZ; "Edge Data Float"
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WNRZ;
 * 11111111 11111111 11111111 11111111 * WNRZ;
 * QQQQQQQQ QQQQQQQQ QQQQQQQQ QQQQQQQQ * WNRZ; "Edge Valid"
 * qqqqqqqq qqqqqqqq qqqqqqqq qqqqqqqq * WNRZ; "Edge Data Valid"
 * 00000000 00000000 00000000 00000000 * WNRZ;
 * QQQQQQQQ QQQQQQQQ QQQQQQQQ QQQQQQQQ * WNRZ; "Edge Valid"
 * qqqqqqqq qqqqqqqq qqqqqqqq qqqqqqqq * WNRZ; "Edge Data Valid"
 $Pat3Rz
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WRZ; < RPT 2 > " 55 - Format RZ/RZC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WRZ;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WRZ;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WRZ; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WRZ;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WRZ; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WRZ; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WRZ;
 * HHHHHHHH kkkkkkkk kkkkkkkk HHHHHHHH * WRZ;  "Compliment"
 * LLLLLLLL KKKKKKKK KKKKKKKK LLLLLLLL * WRZ;
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WRZ; "Validate waveshape here -- search for transitions"
 * oooooooo 11111111 11111111 HHHHHHHH * WRZ;
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * xxxxxxxx 11111111 11111111 xxxxxxxx * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WRZ; "Compliment"
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WRZ;
 $Pat3Ro
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WRO; < RPT 2 > " 72 - Format RO/ROC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WRO;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WRO;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WRO; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WRO;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WRO; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WRO; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WRO;
 * HHHHHHHH kkkkkkkk kkkkkkkk HHHHHHHH * WRO;  "Compliment"
 * LLLLLLLL KKKKKKKK KKKKKKKK LLLLLLLL * WRO;
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WRO; "Validate waveshape here -- search for transitions"
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo 11111111 11111111 HHHHHHHH * WRO;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WRO; "Compliment"
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WRO;
$Pat3Rc
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WRC; < RPT 2 > " 90 - Format RC/RCC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WRC;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WRC;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WRC; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WRC;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WRC; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WRC; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WRC;
 * HHHHHHHH kkkkkkkk kkkkkkkk HHHHHHHH * WRC;  "Compliment"
 * LLLLLLLL KKKKKKKK KKKKKKKK LLLLLLLL * WRC;
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WRC; "Validate waveshape here -- search for transitions"
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo 11111111 11111111 HHHHHHHH * WRC;
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WRC; 
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WRC; "Compliment"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WRC;
 $Pat3Pbz
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WPBZ; < RPT 2 > " 107 - Format PBZ/PBZC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WPBZ;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WPBZ;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WPBZ; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WPBZ;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WPBZ; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WPBZ; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WPBZ;
 * HHHHHHHH kkkkkkkk kkkkkkkk HHHHHHHH * WPBZ;  "Compliment"
 * LLLLLLLL KKKKKKKK KKKKKKKK LLLLLLLL * WPBZ;
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WPBZ; "Validate waveshape here -- search for transitions"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo 11111111 11111111 HHHHHHHH * WPBZ;
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WPBZ;  "Compliment"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WPBZ;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WPBZ;
 $Pat3Pbo
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WPBO; < RPT 2 > " 126 - Format PBO/PBOC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WPBO;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WPBO;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WPBO; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WPBO;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WPBO; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WPBO; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WPBO;
 * HHHHHHHH kkkkkkkk kkkkkkkk HHHHHHHH * WPBO;  "Compliment"
 * LLLLLLLL KKKKKKKK KKKKKKKK LLLLLLLL * WPBO;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WPBO; "Validate waveshape here -- search for transitions"
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo 11111111 11111111 HHHHHHHH * WPBO;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WPBO;  "Compliment"
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WPBO;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WPBO;
 $Pat3Man
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WMAN; < RPT 2 > " 145 - Format MAN/MANC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WMAN;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WMAN;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WMAN; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WMAN;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WMAN; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WMAN; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WMAN;
 * HHHHHHHH kkkkkkkk kkkkkkkk HHHHHHHH * WMAN;  "Compliment"
 * LLLLLLLL KKKKKKKK KKKKKKKK LLLLLLLL * WMAN;
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WMAN; "Validate waveshape here -- search for transitions"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo 11111111 11111111 HHHHHHHH * WMAN;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WMAN;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WMAN; "Compliment"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WMAN;
 $Pat3Pbc
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WPBC; < RPT 2 > " 163 - Format PBC/PBCCC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WPBC;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WPBC;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WPBC; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WPBC;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WPBC; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WPBC; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WPBC;
 * HHHHHHHH kkkkkkkk kkkkkkkk HHHHHHHH * WPBC;  "Compliment"
 * LLLLLLLL KKKKKKKK KKKKKKKK LLLLLLLL * WPBC;
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WPBC; "Validate waveshape here -- search for transitions"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo 11111111 11111111 HHHHHHHH * WPBC;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WPBC;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WPBC;
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WPBC; "Compliment"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WPBC;
 $Pat3Sbc
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WSBC; < RPT 2 > " 181 - Format SBC/SBCC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WSBC;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WSBC;
 * wwwwwwww 00000000 LLLLLLLL 00000000 * WSBC;
 * WWWWWWWW 11111111 HHHHHHHH 11111111 * WSBC;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WSBC; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WSBC;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WSBC; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WSBC; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WSBC;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WSBC; "Validate waveshape here -- search for transitions"
 * oooooooo 11111111 11111111 HHHHHHHH * WSBC;
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WSBC; 
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WSBC; "Compliment"
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WSBC;
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WSBC; 
 $Pat3Sbo
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WSBO; < RPT 2 > " 198 - Format SBO/SBOC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WSBO;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WSBO;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WSBO; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WSBO;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WSBO; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WSBO; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WSBO;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WSBO; "Validate waveshape here -- search for transitions"
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo 11111111 11111111 HHHHHHHH * WSBO;
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WSBO; "Compliment"
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WSBO;
 $Pat3Sbz
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WSBZ; < RPT 2 > " 214 - Format SBZ/SBZC"
 * LLLLLLLL 00000000 LLLLLLLL 00000000 * WSBZ;
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WSBZ;
 * LLLLLLLL KKKKKKKK LLLLLLLL KKKKKKKK * WSBZ; "Compliment"
 * HHHHHHHH kkkkkkkk HHHHHHHH kkkkkkkk * WSBZ;
 * XXXXXXXX 11111111 11111111 XXXXXXXX * WSBZ; "Switch the Bidirection Pins"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WSBZ; 
 * LLLLLLLL 00000000 00000000 LLLLLLLL * WSBZ;
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz 00000000 00000000 LLLLLLLL * WSBZ; "Validate waveshape here -- search for transitions"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo 11111111 11111111 HHHHHHHH * WSBZ;
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * zzzzzzzz KKKKKKKK KKKKKKKK LLLLLLLL * WSBZ; "Compliment"
 * HHHHHHHH 11111111 11111111 HHHHHHHH * WNRZ;"This is used for detecting the first edge in the next vector..."
 * oooooooo kkkkkkkk kkkkkkkk HHHHHHHH * WSBZ;
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WNRZ; < RPT 2 > "Format LOW/HIGH"
 * LLLLLLLL ZZZZZZZZ LLLLLLLL 00000000 * WNRZ;
 * HHHHHHHH OOOOOOOO HHHHHHHH 11111111 * WNRZ;
 * LLLLLLLL ZZZZZZZZ HHHHHHHH 11111111 * WNRZ;
 * HHHHHHHH OOOOOOOO LLLLLLLL 00000000 * WNRZ;
 * zzzzzzzz ZZZZZZZZ 00000000 LLLLLLLL * WNRZ; "Validate waveshape here -- search for transitions"
 * oooooooo OOOOOOOO 11111111 HHHHHHHH * WNRZ;
 $Pat3Clk
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WCLKS; < RPT 2 > " 237 "
 * HHHHHHHH tttttttt LLLLLLLL 00000000 * WCLKS; "CLK"
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WCLKS;
 * LLLLLLLL TTTTTTTT HHHHHHHH 11111111 * WCLKS; "CLKC"
 * LLLLLLLL 00000000 HHHHHHHH 11111111 * WCLKS;
 * oooooooo tttttttt LLLLLLLL 00000000 * WCLKS; "Validate waveshape here -- search for transitions"
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WCLKS;
 * zzzzzzzz TTTTTTTT HHHHHHHH 11111111 * WCLKS; "Validate waveshape here -- search for transitions"
 * LLLLLLLL 00000000 HHHHHHHH 11111111 * WCLKS;
 $Pat3Clk2
 * HHHHHHHH uuuuuuuu LLLLLLLL 00000000 * WCLKS; "CLK2"
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WCLKS;
 * LLLLLLLL UUUUUUUU HHHHHHHH 11111111 * WCLKS; "CLK2C"
 * LLLLLLLL 00000000 HHHHHHHH 11111111 * WCLKS;
 * oooooooo uuuuuuuu LLLLLLLL 00000000 * WCLKS; "Validate waveshape here -- search for transitions"
 * HHHHHHHH 11111111 HHHHHHHH 11111111 * WCLKS;
 * zzzzzzzz UUUUUUUU HHHHHHHH 11111111 * WCLKS; "Validate waveshape here -- search for transitions"
 * 11111111 11111111 11111111 11111111 * WFLTVLD; < RPT 2 >  " 253 - Window Float/Valid"
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WFLTVLD;
 * PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP * WFLTVLD; "Edge Float"
 * FFFFFFFF FFFFFFFF FFFFFFFF FFFFFFFF * WFLTVLD; "Window Float"
 * 00000000 00000000 00000000 00000000 * WFLTVLD;
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WFLTVLD;
 * PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP * WFLTVLD; "Edge Float"
 * FFFFFFFF FFFFFFFF FFFFFFFF FFFFFFFF * WFLTVLD;  "Window Float"
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WFLTVLD; < RPT 2 >  " 261 - Window Float/Valid "
 * 00000000 00000000 00000000 00000000 * WFLTVLD;
 * QQQQQQQQ QQQQQQQQ QQQQQQQQ QQQQQQQQ * WFLTVLD; "Edge Valid"
 * CCCCCCCC CCCCCCCC CCCCCCCC CCCCCCCC * WFLTVLD; "Window Valid"
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WFLTVLD;
 * 11111111 11111111 11111111 11111111 * WFLTVLD;
 * QQQQQQQQ QQQQQQQQ QQQQQQQQ QQQQQQQQ * WFLTVLD; "Edge Valid"
 * CCCCCCCC CCCCCCCC CCCCCCCC CCCCCCCC * WFLTVLD; "Window Valid"
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WFLTVLD;
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WLH; < RPT 2 >  " 270 - Window Low/High"
 * 00000000 00000000 00000000 00000000 * WLH;
 * AAAAAAAA AAAAAAAA AAAAAAAA AAAAAAAA * WLH; "Window Low"
 * 11111111 11111111 11111111 11111111 * WLH;
 * BBBBBBBB BBBBBBBB BBBBBBBB BBBBBBBB * WLH; "Window High"
 * 00000000 00000000 00000000 00000000 * WLH;
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WLH;
 * xxxxxxxx xxxxxxxx xxxxxxxx xxxxxxxx * WDX; < RPT 2 >  " 277 - DriveOff"
 * 00000000 00000000 00000000 00000000 * WDX;
 * QQQQQQQQ QQQQQQQQ QQQQQQQQ QQQQQQQQ * WDX; "Edge Valid"
 * ZZZZZZZZ ZZZZZZZZ ZZZZZZZZ ZZZZZZZZ * WDX;
 * PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP * WDX; "Edge Float"
 * 11111111 11111111 11111111 11111111 * WDX;
 * QQQQQQQQ QQQQQQQQ QQQQQQQQ QQQQQQQQ * WDX; "Edge Valid"
 * ZZZZZZZZ ZZZZZZZZ ZZZZZZZZ ZZZZZZZZ * WDX;
 * AAAAAAAA AAAAAAAA AAAAAAAA AAAAAAAA * WDX; "Drive Low only - no io edge"
 * PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP * WDX; "Edge Float"
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WNRZ;
 * xxxxxxxx 00000000 xxxxxxxx 00000000 * WNRZ;
}
