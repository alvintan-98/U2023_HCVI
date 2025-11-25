 /***** RegSend ******************************************************************************************************************/

 Unison:U1.0c:S5.3;

 MTDPattern Pat3 {
     DomainGroup ABC {
         PeriodRatio = 1;
         Domain A {
             DomainRatio = 5;
         }
         Domain B {
             DomainRatio = 3;
         }
         Domain C {
             DomainRatio = 2;
         }
     }
 }
 Domain A {
 Type Logic;
 PinList = "PinsA";
 PinUsage "PinsA" = GX;
 AliasMap LTXC_MSDMap;
 Default WaveformTable T0;
 CaptureRef CaptRefA = "PinsA";
 SendRef DspRefA = "PinsA";
 RegSendRef RegRefA = "PinsA";


 /*  InPins1 OutPins1   InPins2 OutPins2   InPins3 OutPins3   InPins3 OutPins3*/
 /* -------- --------  -------- --------  -------- --------  -------- -------- */
 /* PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP */
 /* 00000000 00000000  00000000 00000000  00000000 00000000  00000000 00000000 */
 /* 00000111 00000111  11222223 11222223  33334444 33334444  45555566 45555566 */
 /* 02468024 13579135  68024680 79135791  24680246 35791357  80246802 91357913 */
 /* -------- --------  -------- --------  -------- --------  -------- -------- */

 // $Block1  
  * 00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX *;                                          //   1
  * 11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX *; <RPT 5>                                  //   2
  * 00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL *;                                          //   3
  * 11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH *;                                          //   4
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   5
  * 11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV *;                                          //   6
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   7
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   8

 // $Block2  
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          //   9
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 5>                                  //  10
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          //  11
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          //  12
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          //  13
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          //  14
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          //  15
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          //  16

 // $Block3  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  17
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  18
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  19
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  20

 // --- RegSend --------------------------------------------------------------------------------------------------------------------

 // $Block4  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  21
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  22
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  23
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  24

 // $Block4  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  25
  * WWWWWWWW RRRRRRRR  WWWWWWWW RRRRRRRR  WWWWWWWW RRRRRRRR  WWWWWWWW RRRRRRRR *; <NEXT CaptRefA, NEXT RegRefA, RPT 57>    //  26
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  27
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  28

 // $Block5  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <STOP_IDLE>                              //  29
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  30
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  31
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  32

 // ----------------------------------------------------------------------------------------------------------------------------------

 // $Block6  
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          //  33
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 5>                                  //  34
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          //  35
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          //  36
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          //  37
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          //  38
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          //  39
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          //  40

 }


 Domain B {
 Type Logic;
 PinList = "PinsB";
 PinUsage "PinsB" = GX;
 AliasMap LTXC_MSDMap;
 Default WaveformTable T0;
 CaptureRef CaptRefB = "PinsB";
 SendRef DspRefB = "PinsB";
 RegSendRef RegRefB = "PinsB";


 /*  InPins1 OutPins1   InPins2 OutPins2   InPins3 OutPins3   InPins3 OutPins3*/
 /* -------- --------  -------- --------  -------- --------  -------- -------- */
 /* PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP */
 /* 00000000 00000000  00000000 00000000  00000000 00000000  00000000 00000000 */
 /* 00000111 00000111  11222223 11222223  33334444 33334444  45555566 45555566 */
 /* 02468024 13579135  68024680 79135791  24680246 35791357  80246802 91357913 */
 /* -------- --------  -------- --------  -------- --------  -------- -------- */

 // $Block1  
  * 00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX *;                                          //   1
  * 11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX *; <RPT 13>                                 //   2
  * 00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL *;                                          //   3
  * 11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH *;                                          //   4
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   5
  * 11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV *;                                          //   6
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   7
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   8

 // $Block2  
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          //   9
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 13>                                 //  10
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          //  11
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          //  12
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          //  13
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          //  14
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          //  15
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          //  16

 // $Block3  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  17
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  18
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  19
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  20

 // --- RegSend --------------------------------------------------------------------------------------------------------------------

 // $Block4  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  21
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  22
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  23
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  24

 // $Block4  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  25
  * WWWWWWWW RRRRRRRR  WWWWWWWW RRRRRRRR  WWWWWWWW RRRRRRRR  WWWWWWWW RRRRRRRR *; <NEXT CaptRefB, NEXT RegRefB, RPT 97>    //  26
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  27
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  28

 // $Block5  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <STOP_IDLE>                              //  29
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  30
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  31
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  32

 // ----------------------------------------------------------------------------------------------------------------------------------

 // $Block6  
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          //  33
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 13>                                 //  34
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          //  35
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          //  36
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          //  37
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          //  38
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          //  39
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          //  40

 }


 Domain C {
 Type Logic;
 PinList = "PinsC";
 PinUsage "PinsC" = GX;
 AliasMap LTXC_MSDMap;
 Default WaveformTable T0;
 CaptureRef CaptRefC = "PinsC";
 SendRef DspRefC = "PinsC";
 RegSendRef RegRefC = "PinsC";


 /*  InPins1 OutPins1   InPins2 OutPins2   InPins3 OutPins3   InPins3 OutPins3*/
 /* -------- --------  -------- --------  -------- --------  -------- -------- */
 /* PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP */
 /* 00000000 00000000  00000000 00000000  00000000 00000000  00000000 00000000 */
 /* 00000111 00000111  11222223 11222223  33334444 33334444  45555566 45555566 */
 /* 02468024 13579135  68024680 79135791  24680246 35791357  80246802 91357913 */
 /* -------- --------  -------- --------  -------- --------  -------- -------- */

 // $Block1  
  * 00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX *;                                          //   1
  * 11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX *; <RPT 23>                                 //   2
  * 00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL *;                                          //   3
  * 11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH *;                                          //   4
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   5
  * 11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV *;                                          //   6
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   7
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   8

 // $Block2  
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          //   9
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 23>                                 //  10
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          //  11
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          //  12
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          //  13
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          //  14
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          //  15
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          //  16

 // $Block3  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  17
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  18
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  19
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  20

 // --- RegSend --------------------------------------------------------------------------------------------------------------------

 // $Block4  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  21
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  22
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  23
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  24

 // $Block4  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  25
  * WWWWWWWW RRRRRRRR  WWWWWWWW RRRRRRRR  WWWWWWWW RRRRRRRR  WWWWWWWW RRRRRRRR *; <NEXT CaptRefC, NEXT RegRefC, RPT 147>   //  26
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  27
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  28

 // $Block5  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <STOP_IDLE>                              //  29
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  30
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  31
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  32

 // ----------------------------------------------------------------------------------------------------------------------------------

 // $Block6  
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          //  33
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 23>                                 //  34
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          //  35
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          //  36
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          //  37
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          //  38
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          //  39
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          //  40

 }


