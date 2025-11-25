Unison:SyntaxRevision7.000000;
Pattern ModifyRptLoopDSPPat {
Comment = "";
Type Logic;

PinList = "P00 + P02 + P04 + P06 + P08 + P10 + P12 + P14 + P16 + P18 + P20 + P22 + P24 + P26 + P28 + P30 + P01 + P03 + P05 + P07 + P09 + P11 + P13 + P15 + P17 + P19 + P21 + P23 + P25 + P27 + P29 + P31";
PinUsage "AllPins" = D96;
AliasMap LTXC_DigMap;
Default WaveformTable W0;

SendRef SendRef1 = "SendPins";
CaptureRef CapRef1 = "CapturePins";


$start_modify_repeat_dsp_send     * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 LLLLLLLL LLLLLLLL *;
                                  * 01010101 01010101 LHLHLHLH LHLHLHLH *;
                                  * 10101010 10101010 HLHLHLHL HLHLHLHL *;
                                  * 11111111 11111111 HHHHHHHH HHHHHHHH *;
                                  * 00000000 00000000 LLLLLLLL LLLLLLLL *;
                                  * 00000000 00000001 LLLLLLLL LLLLLLLH *;
                                  * 00000000 00000010 LLLLLLLL LLLLLLHL *;
                                  * 00000000 00000100 LLLLLLLL LLLLLHLL *;
                                  * 00000000 00001000 LLLLLLLL LLLLHLLL *;
                                  * 00000000 00010000 LLLLLLLL LLLHLLLL *;
                                  * 00000000 00100000 LLLLLLLL LLHLLLLL *;
                                  * 00000000 01000000 LLLLLLLL LHLLLLLL *;
                                  * 00000000 10000000 LLLLLLLL HLLLLLLL *;
                                  * 00000001 00000000 LLLLLLLH LLLLLLLL *;
                                  * 00000010 00000000 LLLLLLHL LLLLLLLL *;
                                  * 00000100 00000000 LLLLLHLL LLLLLLLL *;
                                  * 00001000 00000000 LLLLHLLL LLLLLLLL *;
                                  * 00010000 00000000 LLLHLLLL LLLLLLLL *;
                                  * 00100000 00000000 LLHLLLLL LLLLLLLL *;
                                  * 01000000 00000000 LHLLLLLL LLLLLLLL *;
                                  * 10000000 00000000 HLLLLLLL LLLLLLLL *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *; < SELECT 0 >
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *; < RPT SendPipeline >
                                  * 00000000 00000000 LLLLLLLH XXXXXXXX *; < NEXT SendRef1 >
$dsp_send_repeat                  * 00000000 00000000 LLLLLLHL XXXXXXXX *; < RPT 4, NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLLHH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLHLL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLHLH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLHHL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLHHH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHLLL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHLLH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHLHL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHLHH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHHLL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHHLH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHHHL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHHHH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
$stop_modify_repeat_dsp_send      * 00000000 00000000 XXXXXXXX XXXXXXXX *;


$start_modify_loop_dsp_send       * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 LLLLLLLL LLLLLLLL *;
                                  * 01010101 01010101 LHLHLHLH LHLHLHLH *;
                                  * 10101010 10101010 HLHLHLHL HLHLHLHL *;
                                  * 11111111 11111111 HHHHHHHH HHHHHHHH *;
                                  * 00000000 00000000 LLLLLLLL LLLLLLLL *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *; < SELECT 0 >
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *; < RPT SendPipeline >
$dsp_send_loop                    * 00000000 00000000 XXXXXXXX XXXXXXXX *; < LOOPA 4>
                                  * 00000000 00000000 LLLLLLLH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLLHL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLLHH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLHLL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLHLH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLHHL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLLHHH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHLLL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHLLH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHLHL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHLHH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHHLL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHHLH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHHHL XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 LLLLHHHH XXXXXXXX *; < NEXT SendRef1 >
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *; < ENDLOOPA >       "DPIN requires a blank vector prior to an ENDLOOP instruction"
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
$stop_modify_loop_dsp_send        * 00000000 00000000 XXXXXXXX XXXXXXXX *;



$start_modify_repeat_dsp_capture  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 LLLLLLLL LLLLLLLL *;
                                  * 01010101 01010101 LHLHLHLH LHLHLHLH *;
                                  * 10101010 10101010 HLHLHLHL HLHLHLHL *;
                                  * 11111111 11111111 HHHHHHHH HHHHHHHH *;
                                  * 00000000 00000000 LLLLLLLL LLLLLLLL *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000001 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
$dsp_capture_repeat               * 00000010 00000000 LLLLLLLL XXXXXXXX *; < RPT 4, NEXT CapRef1 >
                                  * 00000011 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000100 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000101 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000110 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000111 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001000 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001001 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001010 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001011 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001100 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001101 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001110 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001111 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
$stop_modify_repeat_dsp_capture   * 00000000 00000000 XXXXXXXX XXXXXXXX *;



$start_modify_loop_dsp_capture    * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 LLLLLLLL LLLLLLLL *;
                                  * 01010101 01010101 LHLHLHLH LHLHLHLH *;
                                  * 10101010 10101010 HLHLHLHL HLHLHLHL *;
                                  * 11111111 11111111 HHHHHHHH HHHHHHHH *;
                                  * 00000000 00000000 LLLLLLLL LLLLLLLL *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
$dsp_capture_loop                 * 00000001 00000000 LLLLLLLL XXXXXXXX *; < LOOPA 4, NEXT CapRef1 >
                                  * 00000010 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000011 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000100 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000101 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000110 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000111 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001000 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001001 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001010 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001011 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001100 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001101 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001110 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00001111 00000000 LLLLLLLL XXXXXXXX *; < NEXT CapRef1 >
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *; < ENDLOOPA >       "DPIN requires a blank vector prior to an ENDLOOP instruction"
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
                                  * 00000000 00000000 XXXXXXXX XXXXXXXX *;
$stop_modify_loop_dsp_capture     * 00000000 00000000 XXXXXXXX XXXXXXXX *;

}









