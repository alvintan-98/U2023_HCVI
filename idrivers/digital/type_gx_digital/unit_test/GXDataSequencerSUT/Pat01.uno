Unison:U1.0:S4.1;

Pattern Pat01 {
Type Logic;
PinList = "PatternPins";
PinUsage "AllPins" = GX;
AliasMap LTXC_MSDMap; 
Default WaveformTable T0;

        /* PPPP PPPP
           0000 0000
           0000 0000
           0246 1357 */
 
         * 0000 XXXX *;
         * 0000 XXXX *; < JSRI >
         * 1111 XXXX *;
$rpt     * 1111 XXXX *; < RPT 10 >
         * 0000 XXXX *;
         * 0000 XXXX *;
$loop    * 1111 XXXX *; < LOOPA 10 >
         * 1111 XXXX *;
         * 1111 XXXX *;
         * 1111 XXXX *;
         * 1111 XXXX *;
         * 1111 XXXX *;
         * 1111 XXXX *;
         * 1111 XXXX *; < ENDLOOPA >
         * 0000 XXXX *;
         * 0000 XXXX *;
         * 1111 XXXX *;
         * 1111 XXXX *; < STOP_IDLE >

$sub1    * 0000 XXXX *;
         * 0000 XXXX *;
         * 0000 XXXX *;
         * 0000 XXXX *; < RET >

         * 0000 XXXX *; " padding vector as RET can not be part of the last 2 vectors "
         * 0000 XXXX *; " padding vector as RET can not be part of the last 2 vectors "
}