Unison:U1.0c:S5.3;

 MTDPattern n1pat00 {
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
 PinList = "pinsA";
 PinUsage "pinsA" = FX;
 AliasMap LTXC_MSDMap;
 Default WaveformTable T0;
 CaptureRef CaptRefA = "OutPinsA";
 SendRef DspRefA = "InPinsA";
 RegSendRef RegRefA = "InPinsA";


 /* InPins1A OutPins1A InPins2A OutPins2A InPins3A OutPins3A InPins4A OutPins4A */
 /* -------- --------  -------- --------  -------- --------  -------- -------- */
 /* PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP */
 /* 00000000 00000000  00000000 00000000  00000000 00000000  00000000 00000000 */
 /* 00000111 00000111  11222223 11222223  33334444 33334444  45555566 45555566 */
 /* 02468024 13579135  68024680 79135791  24680246 35791357  80246802 91357913 */
 /* -------- --------  -------- --------  -------- --------  -------- -------- */

 $Block1  
  * 00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX *;                                          //   1
  * 11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX *; <RPT 5>                                  //   2
  * 00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL *;                                          //   3
  * 11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH *;                                          //   4
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   5
  * 11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV *;                                          //   6
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   7
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   8

 $Block2  
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          //   9
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 5>                                  //  10
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          //  11
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          //  12
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          //  13
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          //  14
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          //  15
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          //  16

 $BeginLoop
 $Block3  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  17
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  18
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  19
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <COND F1>                                //  20

 $Block4  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  21
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  22
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  23
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; // <CJMP EndLoop>                        //  24

 $Block5  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  25
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  26
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  27
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  28

 $Block6  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  29
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  30
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  31
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JSRI>                                   //  32

 // --- Cpu Loop Section  ---------------------------------------------------------------------------------------------------------

 $Block7  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  33
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  34
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  35
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  36

// $Block8  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; // <LOOP_CPU>                            //  37
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  38
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  39
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  40

 $Block9  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  41
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  42
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  43
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; // <ENDLOOP_CPU>                         //  44

 $Block10 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  45
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  46
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  47
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP BeginLoop>                          //  48

 $EndLoop
 $Block11 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  49
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  50
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  51
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  52

 $Block12 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <STOP_IDLE>                              //  53
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  54
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  55
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  56

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $Nop
 $Block13 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  //  57
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 237>                                //  58
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  59
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  60

 $Block14 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 //  61
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  62
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  63
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    //  64

 $Block15 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  65
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  66
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  67
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP Nop>                                //  68

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $RegSendSub1
 $Block16 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  //  69
  * WWWWWWWW VVVVVVVV  WWWWWWWW VVVVVVVV  WWWWWWWW VVVVVVVV  WWWWWWWW VVVVVVVV *; <NEXT CaptRefA, NEXT RegRefA, RPT 57>  //  70
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  71
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  72

 $Block17 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 //  73
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  74
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  75
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    //  76

 $Block18 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  77
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  78
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  79
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP RegSendSub1>                        //  80

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $DspSendSub1
 $Block19 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <SELECT 0>                               //  81
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 237>                                //  82
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  83
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  84

 $Block20 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  //  85
  * SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV *; <NEXT CaptRefA, NEXT DspRefA, RPT 57>  //  86
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  87
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  88

 $Block21 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 //  89
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  90
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  91
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    //  92

 $Block22 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  93
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  //  94
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  95
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP DspSendSub1>                        //  96

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $DspSendSub2
 $Block23 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <SELECT 1>                               //  97
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 237>                                //  98
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  99
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 100

 $Block24 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  // 101
  * SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV *; <NEXT CaptRefA, NEXT DspRefA, RPT 57>  // 102
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 103
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 104

 $Block25 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 // 105
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  // 106
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 107
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    // 108

 $Block26 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 109
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  // 110
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 111
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP DspSendSub2>                        // 112

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $DspSendSub3
 $Block27 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <SELECT 2>                               // 113
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 237>                                // 114
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 115
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 116

 $Block28 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  // 117
  * SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV *; <NEXT CaptRefA, NEXT DspRefA, RPT 57>  // 118
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 119
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 120

 $Block29 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 // 121
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  // 122
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 123
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    // 124

 $Block30 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 125
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 3>                                  // 126
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 127
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP DspSendSub3>                        // 128

 // ----------------------------------------------------------------------------------------------------------------------------------

 $Block31 
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          // 129
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 5>                                  // 130
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          // 131
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          // 132
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          // 133
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          // 134
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          // 135
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          // 136

 }


 Domain B {
 Type Logic;
 PinList = "pinsB";
 PinUsage "pinsB" = FX;
 AliasMap LTXC_MSDMap;
 Default WaveformTable T0;
 CaptureRef CaptRefB = "OutPinsB";
 SendRef DspRefB = "InPinsB";
 RegSendRef RegRefB = "InPinsB";


 /* InPins1B OutPins1B InPins2B OutPins2B InPins3B OutPins3B InPins4B OutPins4B */
 /* -------- --------  -------- --------  -------- --------  -------- -------- */
 /* PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP */
 /* 00000000 00000000  00000000 00000000  00000000 00000000  00000000 00000000 */
 /* 00000111 00000111  11222223 11222223  33334444 33334444  45555566 45555566 */
 /* 02468024 13579135  68024680 79135791  24680246 35791357  80246802 91357913 */
 /* -------- --------  -------- --------  -------- --------  -------- -------- */

 $Block1  
  * 00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX *;                                          //   1
  * 11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX *; <RPT 13>                                 //   2
  * 00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL *;                                          //   3
  * 11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH *;                                          //   4
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   5
  * 11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV *;                                          //   6
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   7
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   8

 $Block2  
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          //   9
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 13>                                 //  10
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          //  11
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          //  12
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          //  13
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          //  14
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          //  15
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          //  16

 $BeginLoop
 $Block3  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  17
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  18
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  19
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <COND F1>                                //  20

 $Block4  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  21
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  22
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  23
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; // <CJMP EndLoop>                        //  24

 $Block5  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  25
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  26
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  27
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  28

 $Block6  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  29
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  30
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  31
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JSRI>                                   //  32

 // --- Cpu Loop Section  ---------------------------------------------------------------------------------------------------------

 $Block7  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  33
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  34
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  35
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  36

// $Block8  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; // <LOOP_CPU>                            //  37
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  38
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  39
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  40

 $Block9  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  41
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  42
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  43
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; // <ENDLOOP_CPU>                         //  44

 $Block10 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  45
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  46
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  47
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP BeginLoop>                          //  48

 $EndLoop
 $Block11 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  49
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  50
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  51
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  52

 $Block12 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <STOP_IDLE>                              //  53
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  54
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  55
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  56

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $Nop
 $Block13 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  //  57
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 397>                                //  58
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  59
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  60

 $Block14 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 //  61
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  62
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  63
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    //  64

 $Block15 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  65
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  66
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  67
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP Nop>                                //  68

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $RegSendSub1
 $Block16 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  //  69
  * WWWWWWWW VVVVVVVV  WWWWWWWW VVVVVVVV  WWWWWWWW VVVVVVVV  WWWWWWWW VVVVVVVV *; <NEXT CaptRefB, NEXT RegRefB, RPT 97>  //  70
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  71
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  72

 $Block17 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 //  73
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  74
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  75
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    //  76

 $Block18 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  77
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  78
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  79
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP RegSendSub1>                        //  80

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $DspSendSub1
 $Block19 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <SELECT 0>                               //  81
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 397>                                //  82
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  83
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  84

 $Block20 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  //  85
  * SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV *; <NEXT CaptRefB, NEXT DspRefB, RPT 97>  //  86
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  87
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  88

 $Block21 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 //  89
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  90
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  91
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    //  92

 $Block22 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  93
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  //  94
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  95
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP DspSendSub1>                        //  96

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $DspSendSub2
 $Block23 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <SELECT 1>                               //  97
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 397>                                //  98
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  99
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 100

 $Block24 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  // 101
  * SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV *; <NEXT CaptRefB, NEXT DspRefB, RPT 97>  // 102
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 103
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 104

 $Block25 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 // 105
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  // 106
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 107
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    // 108

 $Block26 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 109
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  // 110
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 111
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP DspSendSub2>                        // 112

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $DspSendSub3
 $Block27 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <SELECT 2>                               // 113
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 397>                                // 114
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 115
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 116

 $Block28 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  // 117
  * SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV *; <NEXT CaptRefB, NEXT DspRefB, RPT 97>  // 118
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 119
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 120

 $Block29 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 // 121
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  // 122
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 123
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    // 124

 $Block30 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 125
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 7>                                  // 126
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 127
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP DspSendSub3>                        // 128

 // ----------------------------------------------------------------------------------------------------------------------------------

 $Block31 
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          // 129
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 13>                                 // 130
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          // 131
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          // 132
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          // 133
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          // 134
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          // 135
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          // 136

 }


 Domain C {
 Type Logic;
 PinList = "pinsC";
 PinUsage "pinsC" = FX;
 AliasMap LTXC_MSDMap;
 Default WaveformTable T0;
 CaptureRef CaptRefC = "OutPinsC";
 SendRef DspRefC = "InPinsC";
 RegSendRef RegRefC = "InPinsC";


 /* InPins1C OutPins1C InPins2C OutPins2C InPins3C OutPins3C InPins4C OutPins4C */
 /* -------- --------  -------- --------  -------- --------  -------- -------- */
 /* PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP  PPPPPPPP PPPPPPPP */
 /* 00000000 00000000  00000000 00000000  00000000 00000000  00000000 00000000 */
 /* 00000111 00000111  11222223 11222223  33334444 33334444  45555566 45555566 */
 /* 02468024 13579135  68024680 79135791  24680246 35791357  80246802 91357913 */
 /* -------- --------  -------- --------  -------- --------  -------- -------- */

 $Block1  
  * 00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX  00000000 XXXXXXXX *;                                          //   1
  * 11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX  11111111 XXXXXXXX *; <RPT 23>                                 //   2
  * 00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL  00000000 LLLLLLLL *;                                          //   3
  * 11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH  11111111 HHHHHHHH *;                                          //   4
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   5
  * 11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV  11111111 VVVVVVVV *;                                          //   6
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   7
  * 00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV  00000000 VVVVVVVV *;                                          //   8

 $Block2  
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          //   9
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 23>                                 //  10
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          //  11
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          //  12
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          //  13
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          //  14
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          //  15
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          //  16

 $BeginLoop
 $Block3  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  17
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  18
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  19
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <COND F1>                                //  20

 $Block4  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  21
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  22
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  23
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; // <CJMP EndLoop>                        //  24

 $Block5  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  25
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  26
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  27
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  28

 $Block6  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  29
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  30
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  31
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JSRI>                                   //  32

 // --- Cpu Loop Section  ---------------------------------------------------------------------------------------------------------

 $Block7  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  33
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  34
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  35
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  36

// $Block8  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; // <LOOP_CPU>                            //  37
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  38
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  39
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  40

 $Block9  
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  41
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  42
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  43
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; // <ENDLOOP_CPU>                         //  44

 $Block10 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  45
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  46
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  47
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP BeginLoop>                          //  48

 $EndLoop
 $Block11 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  49
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  50
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  51
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  52

 $Block12 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <STOP_IDLE>                              //  53
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  54
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  55
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  56

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $Nop
 $Block13 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  //  57
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 597>                                //  58
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  59
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  60

 $Block14 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 //  61
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  62
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  63
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    //  64

 $Block15 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  65
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  66
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  67
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP Nop>                                //  68

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $RegSendSub1
 $Block16 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  //  69
  * WWWWWWWW VVVVVVVV  WWWWWWWW VVVVVVVV  WWWWWWWW VVVVVVVV  WWWWWWWW VVVVVVVV *; <NEXT CaptRefC, NEXT RegRefC, RPT 147> //  70
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  71
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  72

 $Block17 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 //  73
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  74
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  75
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    //  76

 $Block18 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  77
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  78
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  79
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP RegSendSub1>                        //  80

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $DspSendSub1
 $Block19 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <SELECT 0>                               //  81
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 597>                                //  82
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  83
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  84

 $Block20 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  //  85
  * SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV *; <NEXT CaptRefC, NEXT DspRefC, RPT 147> //  86
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  87
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  88

 $Block21 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 //  89
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  90
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  91
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    //  92

 $Block22 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  93
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 //  94
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  95
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP DspSendSub1>                        //  96

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $DspSendSub2
 $Block23 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <SELECT 1>                               //  97
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 597>                                //  98
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          //  99
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 100

 $Block24 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  // 101
  * SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV *; <NEXT CaptRefC, NEXT DspRefC, RPT 147> // 102
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 103
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 104

 $Block25 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 // 105
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 // 106
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 107
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    // 108

 $Block26 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 109
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 // 110
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 111
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP DspSendSub2>                        // 112

 // --- Sub -----------------------------------------------------------------------------------------------------------------------

 $DspSendSub3
 $Block27 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <SELECT 2>                               // 113
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 597>                                // 114
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 115
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 116

 $Block28 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_ON>                                  // 117
  * SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV  SSSSSSSS VVVVVVVV *; <NEXT CaptRefC, NEXT DspRefC, RPT 147> // 118
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 119
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 120

 $Block29 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <TC_OFF>                                 // 121
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 // 122
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 123
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RET>                                    // 124

 $Block30 
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 125
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <RPT 12>                                 // 126
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *;                                          // 127
  * XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX  XXXXXXXX XXXXXXXX *; <JMP DspSendSub3>                        // 128

 // ----------------------------------------------------------------------------------------------------------------------------------

 $Block31 
  * 00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH  00000001 LLLLLLLH *;                                          // 129
  * 00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL  00000010 LLLLLLHL *; <RPT 23>                                 // 130
  * 00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL  00000100 LLLLLHLL *;                                          // 131
  * 00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL  00001000 LLLLHLLL *;                                          // 132
  * 00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL  00010000 LLLHLLLL *;                                          // 133
  * 00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL  00100000 LLHLLLLL *;                                          // 134
  * 01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL  01000000 LHLLLLLL *;                                          // 135
  * 10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL  10000000 HLLLLLLL *;                                          // 136

 }


