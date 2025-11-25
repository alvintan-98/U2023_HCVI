Unison:U1.0c:S5.3;

Pattern digitalTms {
Type Logic;
PinList = "AllPins";
PinUsage "DrivePins" = GX;
PinUsage "DrivePins" = D96;
PinUsage "MeasPins" = PD;
AliasMap DigMap;
Default WaveformTable W0;

/*   Drv   Meas */
/*   ----- ---- */
/*   DDDDT CCCC */
/*   0000R 0000 */
/*   1234G 1234 */

/////////////////////////////////////////////////////
$Begin0
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;

    *XXXX0 XXXX* ; <LOOP_CPU>
    *00000 XXXX* ;
    *XXXX0 XXXX* ;
    *10000 XXXX* ; 
    *XXXX0 XXXX* ;
    *11000 XXXX* ;
    *XXXX0 XXXX* ;
    *X1100 XXXX* ;
    *XXXX0 XXXX* ;
    *X1110 XXXX* ;
    *XXXX0 XXXX* ;
    *X1110 XXXX* ;
    *XXXX0 XXXX* ;
    *XX110 XXXX* ;
    *XXXX0 XXXX* ;
    *XX110 XXXX* ;
    *XXXX0 XXXX* ;
    *XX110 XXXX* ;
    *XXXX0 XXXX* ;
    *XXX10 XXXX* ;
    *XXXX0 XXXX* ;
    *XXX10 XXXX* ;
    *XXXX0 XXXX* ;
    *XXX10 XXXX* ; 
    *XXXX0 XXXX* ; <ENDLOOP_CPU>

/////////////////////////////////////////////////////    
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
$End0    
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;

/////////////////////////////////////////////////////
$Pat1
    *00000 LLLL* ; 
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ; <LOOP_CPU>
    *00010 LLLH* ;
    *00100 LLHL* ;
    *00110 LLHH* ;
    *01000 LHLL* ;
    *01010 LHLH* ;
    *01100 LHHL* ;
    *01110 LHHH* ;
    *10000 HLLL* ;
    *10010 HLLH* ;
    *10100 HLHL* ;
    *10110 HLHH* ;
    *11000 HHLL* ;
    *11010 HHLH* ;
    *11100 HHHL* ;
    *11110 HHHH* ; <ENDLOOP_CPU>
/////////////////////////////////////////////////////    
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;

    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 XXXX* ; <FAIL_OFF> 
    *00000 XXXX* ;

    *00000 LLLL* ; <LOOP_CPU>
    *00010 LLLH* ;
    *00100 LLHL* ;
    *00110 LLHH* ;
    *01000 LHLL* ;
    *01010 LHLH* ;
    *01100 LHHL* ;
    *01110 LHHH* ;
    *10000 HLLL* ;
    *10010 HLLH* ;
    *10100 HLHL* ;
    *10110 HLHH* ;
    *11000 HHLL* ;
    *11010 HHLH* ;
    *11100 HHHL* ;
    *11110 HHHH* ; <ENDLOOP_CPU>

    *00000 XXXX* ; <FAIL_ON>
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;

    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;

    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;

    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;   
$EndSA
 	
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;


/////////////////////////////////////////////////////
$Pat4
    *00000 LLLL* ; 
    *00000 LLLL* ;
    *00000 LLLL* ; 
    *00000 LLLL* ; <LOOP_CPU>
    *00010 LLLH* ;
    *00100 LLHL* ;
    *00110 LLHH* ;
    *01000 LHLL* ;
    *01010 LHLH* ;
    *01100 LHHL* ;
    *01110 LHHH* ;
    *10000 HLLL* ;
    *10010 HLLH* ;
    *10100 HLHL* ;
    *10110 HLHH* ;
    *11000 HHLL* ;
    *11010 HHLH* ;
    *11100 HHHL* ;
    *11110 HHHH* ; <ENDLOOP_CPU>
 
/////////////////////////////////////////////////////    
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
$EndPat4
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;   
}
