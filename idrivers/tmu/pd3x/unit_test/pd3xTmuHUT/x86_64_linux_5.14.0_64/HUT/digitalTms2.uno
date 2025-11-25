Unison:U1.0c:S5.3;

Pattern digitalTms {
Type Logic;
PinList = "AllPins";
PinUsage "DrivePins" = GX;
PinUsage "DrivePins" = D96;
PinUsage "MeasPins" = PD;
AliasMap DigMap;
Default WaveformTable W0;

SyncRef { SyncRowPat1, SyncRowPat2 }

/*   Drv   Meas */
/*   ----- ---- */
/*   DDDDT CCCC */
/*   0000R 0000 */
/*   1234G 1234 */

/////////////////////////////////////////////////////
$PatRF
    *00000 LLLL* ; <RPT 10>
    *00000 LLLL* ; <LOOPA 1000>
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *11110 HHHH* ;
    *11110 HHHH* ;
    *11110 HHHH* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ; <ENDLOOPA>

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
    
$EndRF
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
$PatRFTrig

    *00000 LLLL* ; <RPT 40>
    *00000 LLLL* ; [TRIG,  ]
    *00000 LLLL* ; <RPT 40>
    *00000 LLLL* ; 
    *00000 LLLL* ; <LOOP_CPU>
    *00000 LLLL* ; 
    *00000 LLLL* ;
    *00000 LLLL* ;
    *XXXX0 XXXX* ; //[TRIG,  ]
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *11110 HHHH* ;
    *11110 HHHH* ;
    *XXXX0 XXXX* ; <ENDLOOP_CPU>

/////////////////////////////////////////////////////
    *00000 LLLL* ; <RPT 40>
    *00000 LLLL* ; [, TRIG]
    *00000 LLLL* ; <RPT 40>
    *00000 LLLL* ; 
    *00000 LLLL* ; <LOOP_CPU>
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *XXXX0 XXXX* ; //[, TRIG]
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *11110 HHHH* ;
    *11110 HHHH* ;
    *11110 HHHH* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ; <ENDLOOP_CPU>    
    *XXXX0 XXXX*;
    *XXXX0 XXXX*;    
$EndRFTrig    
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

//////////////////////////////////////////////////////    
$PatRFPinTrig

    *00000 LLLL* ; <RPT 40>
    *00000 LLLL* ; 
    *00000 LLLL* ; <RPT 40>
    *00000 LLLL* ; 
    *00000 LLLL* ; <LOOP_CPU>
    *00000 LLLL* ; 
    *00000 LLLL* ;
    *00000 LLLL* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *11110 HHHH* ;
    *11110 HHHH* ;
    *XXXX0 XXXX* ; <ENDLOOP_CPU>

/////////////////////////////////////////////////////
    *00000 LLLL* ; <RPT 40>
    *00000 LLLL* ;
    *00000 LLLL* ; <RPT 40>
    *00001 LLLL* ; 
    *00000 LLLL* ; <LOOP_CPU>
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *XXXX0 XXXX* ; 
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *11110 HHHH* ;
    *11110 HHHH* ;
    *11110 HHHH* ;
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ; <ENDLOOP_CPU>    
    *XXXX0 XXXX*;
    *XXXX0 XXXX*;  
$EndRFPinTrig
    *00000 LLLL* ;    
}

