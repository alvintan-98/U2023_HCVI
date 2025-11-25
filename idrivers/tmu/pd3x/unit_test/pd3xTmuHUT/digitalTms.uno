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
    *XXXX0 XXXX*;  $EndRFPinTrig    

/////////////////////////////////////////////////////    
$PatRFCpu

    *00000 LLLL* ; <RPT 4>
    *00000 LLLL* ; <RPT 4>
    *00000 LLLL* ; 
    *00000 LLLL* ; 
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
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
    *00000 LLLL* ; 
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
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
    
$EndRFCpu    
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
$PatCounterWrapsAround

    *00000 LLLL* ; <RPT 4>
    *00000 LLLL* ; <RPT 4>
    *00000 LLLL* ; 
    *00000 LLLL* ; 
    *00000 LLLL* ; <LOOP_CPU>
    *00000 LLLL* ; <RPT 999>
    *00000 LLLL* ; <RPT 500>
    *00000 LLLL* ; <RPT 500>
    *00000 LLLL* ; <RPT 500>
    *XXXX0 XXXX* ; <RPT 500>
    *XXXX0 XXXX* ; <RPT 500>
    *XXXX0 XXXX* ; <RPT 500>
    *XXXX0 XXXX* ; <RPT 500>
    *11110 HHHH* ; <RPT 500>
    *11110 HHHH* ; <RPT 500>
    *11110 HHHH* ; <RPT 500>
    *XXXX0 XXXX* ; <RPT 998>
    *XXXX0 VVVV* ; 
    *XXXX0 XXXX* ; 
    *XXXX0 XXXX* ; <ENDLOOP_CPU>
    *XXXX0 XXXX* ; 
    *XXXX0 XXXX* ; 
    *XXXX0 XXXX* ;  
    *XXXX0 XXXX* ;
    *XXXX0 XXXX* ;
/////////////////////////////////////////////////////
    
$EndPatCounterWrapsAround    
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ;
    *00000 LLLL* ; <STOP_IDLE>

/////////////////////////////////////////////////////
    *11110 LLHH* ;
$StartFuncComparePass
    *00000 LLLL* ;  
    *00010 LLLH* ; 
    *00100 LLHL* ;  <FAIL_OFF>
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
    *11010 HHLH* ;  <FAIL_ON>
    *11100 HHHL* ;  
    *11110 HHHH* ; 
$EndFuncComparePass
    *00000 LLLL* ; <STOP_IDLE>

    *11110 LLHH* ;
$StartFuncCompareFail
    *00000 LLLL* ;  
    *00010 LLLX* ; 
    *00100 HLHL* ;  //FAIL
    *00110 LHHH* ;  //FAIL
    *01000 LLHH* ;  //FAIL
    *01010 LHLH* ; <FAIL_OFF>
    *01100 LHHL* ; 
    *01110 LHHH* ;  
    *10000 HLLL* ;
    *10010 HLLH* ;  
    *10100 HLHL* ;
    *10110 HLHH* ;
    *11000 HHLL* ;
    *11010 HHLH* ;  
    *11100 HHHL* ;
    *11110 HHHH* ;  <FAIL_ON>
$EndFuncCompareFail
    *00000 LLLL* ; <STOP_IDLE>

    *11110 LLHH* ;
$StartFuncCompareMasked
    *00000 LXXX* ; 
    *00010 LXXX* ;
    *00100 LXXX* ;
    *00110 LXXX* ; <FAIL_OFF>  
    *01000 LXHX* ; // FAIL with TMU 
    *01010 LXXL* ; // FAIL with TMU
    *01100 LXLH* ; // FAIL with TMU
    *01110 LXXX* ; <FAIL_ON> 
    *10000 HXXX* ;
    *10010 HXXX* ;
    *10100 HXXX* ;
    *10110 HXXX* ;
    *11000 HXXX* ;
    *11010 HXXX* ;
    *11100 HXXX* ;
    *11110 HXXX* ; 
$EndFuncCompareMasked
    *00000 XXXX* ; <STOP_IDLE>
$StartFunctional
    *00000 XXXX* ;
    *00000 LLLL* ;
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
    *11110 HHHH* ;
    *00000 LLLL* ;
    *00000 XXXX* ;
$EndFunctional
    *00000 XXXX* ; <STOP_IDLE> 

}
    
