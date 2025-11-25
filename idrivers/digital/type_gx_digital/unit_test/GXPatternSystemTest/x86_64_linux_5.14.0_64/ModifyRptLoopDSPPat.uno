Unison:U1.0:S4.1;
Pattern ModifyRptLoopDSPPat {
Type Logic;
PinList = "DIG1Pins"; 
PinUsage "DIG1Pins" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;

SendRef SendRef1 = "SendPins";
CaptureRef CapRef1 = "CapturePins";


                                  /* -------- -------- */
                                  /* PPPPPPPP PPPPPPPP */
                                  /* 00000000 00000000 */
                                  /* 00000111 00000111 */
                                  /* 02468024 13579135 */


$start_modify_repeat_dsp_send     * 00000000 XXXXXXXX *;
                                  * 00000000 LLLLLLLL *;
                                  * 01010101 LHLHLHLH *;
                                  * 10101010 HLHLHLHL *;
                                  * 11111111 HHHHHHHH *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000001 LLLLLLLH *;
                                  * 00000010 LLLLLLHL *;
                                  * 00000100 LLLLLHLL *;
                                  * 00001000 LLLLHLLL *;
                                  * 00010000 LLLHLLLL *;
                                  * 00100000 LLHLLLLL *;
                                  * 01000000 LHLLLLLL *;
                                  * 10000000 HLLLLLLL *;
                                  * 00000000 XXXXXXXX *; < SELECT 0 >
                                  * 00000000 XXXXXXXX *; < RPT SendPipeline >
                                  * SSSSSSSS LLLLLLLH *; < NEXT SendRef1 >
$dsp_send_repeat                  * SSSSSSSS LLLLLLHL *; < RPT 4, NEXT SendRef1 >
                                  * SSSSSSSS LLLLLLHH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLLHLL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLLHLH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLLHHL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLLHHH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHLLL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHLLH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHLHL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHLHH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHHLL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHHLH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHHHL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHHHH *; < NEXT SendRef1 >
                                  * 00000000 XXXXXXXX *;
                                  * 00000000 XXXXXXXX *;
$stop_modify_repeat_dsp_send      * 00000000 XXXXXXXX *;
					             
					             
					             
$start_modify_loop_dsp_send       * 00000000 XXXXXXXX *;
                                  * 00000000 LLLLLLLL *;
                                  * 01010101 LHLHLHLH *;
                                  * 10101010 HLHLHLHL *;
                                  * 11111111 HHHHHHHH *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 XXXXXXXX *; < SELECT 0 >
                                  * 00000000 XXXXXXXX *; < RPT SendPipeline >
$dsp_send_loop                    * SSSSSSSS LLLLLLLH *; < LOOPA 4,NEXT SendRef1 >
                                  * SSSSSSSS LLLLLLHL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLLLHH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLLHLL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLLHLH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLLHHL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLLHHH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHLLL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHLLH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHLHL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHLHH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHHLL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHHLH *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHHHL *; < NEXT SendRef1 >
                                  * SSSSSSSS LLLLHHHH *; < ENDLOOPA, NEXT SendRef1 >
                                  * 00000000 XXXXXXXX *;
                                  * 00000000 XXXXXXXX *;
$stop_modify_loop_dsp_send        * 00000000 XXXXXXXX *;
					             
					             
					             
$start_modify_repeat_dsp_capture  * 00000000 XXXXXXXX *;
                                  * 00000000 LLLLLLLL *;
                                  * 01010101 LHLHLHLH *;
                                  * 10101010 HLHLHLHL *;
                                  * 11111111 HHHHHHHH *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 XXXXXXXX *;
                                  * 00000001 VVVVVVVV *; < NEXT CapRef1 >
$dsp_capture_repeat               * 00000010 VVVVVVVV *; < RPT 4, NEXT CapRef1 >
                                  * 00000011 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000100 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000101 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000110 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000111 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001000 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001001 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001010 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001011 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001100 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001101 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001110 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001111 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000000 XXXXXXXX *;
                                  * 00000000 XXXXXXXX *;
$stop_modify_repeat_dsp_capture   * 00000000 XXXXXXXX *;
					             
					             
					             
$start_modify_loop_dsp_capture    * 00000000 XXXXXXXX *;
                                  * 00000000 LLLLLLLL *;
                                  * 01010101 LHLHLHLH *;
                                  * 10101010 HLHLHLHL *;
                                  * 11111111 HHHHHHHH *;
                                  * 00000000 LLLLLLLL *;
                                  * 00000000 XXXXXXXX *;
$dsp_capture_loop                 * 00000001 VVVVVVVV *; < LOOPA 4, NEXT CapRef1 >
                                  * 00000010 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000011 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000100 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000101 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000110 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00000111 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001000 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001001 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001010 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001011 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001100 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001101 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001110 VVVVVVVV *; < NEXT CapRef1 >
                                  * 00001111 VVVVVVVV *; < ENDLOOPA, NEXT CapRef1 >
                                  * 00000000 XXXXXXXX *;
                                  * 00000000 XXXXXXXX *;
$stop_modify_loop_dsp_capture     * 00000000 XXXXXXXX *;

}
