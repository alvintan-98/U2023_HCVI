Unison:U1.0c:S5.3;

Pattern digitalTms {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable W0;

SyncRef { SyncRowPat1, SyncRowPat2 }

/*   Even Odd  */
/*   ---- ---- */
/*   PPPP PPPP */
/*   0000 0000 */
/*   0246 1357 */

/////////////////////////////////////////////////////
$Pat1
    *0000 LLLL* ; 
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ; <LOOP_CPU>
    *0001 LLLH* ;
    *0010 LLHL* ;
    *0011 LLHH* ;
    *0100 LHLL* ;
    *0101 LHLH* ;
    *0110 LHHL* ;
    *0111 LHHH* ;
    *1000 HLLL* ;
    *1001 HLLH* ;
    *1010 HLHL* ;
    *1011 HLHH* ;
    *1100 HHLL* ;
    *1101 HHLH* ;
    *1110 HHHL* ;
    *1111 HHHH* ; <ENDLOOP_CPU>
/////////////////////////////////////////////////////    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;   
$EndSA
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

/////////////////////////////////////////////////////
$Pat2
    *0000 LLLL* ; 
    *0000 LLLL* ;
    *0000 HLLL* ;  // Fail Cycle
    *0000 LLLL* ; <LOOPA 1000>
    *0001 LLLH* ;
    *0010 LLHL* ;
    *0011 LLHH* ;
    *0100 LHLL* ;
    *0101 LHLH* ;
    *0110 LHHL* ;
    *0111 LHHH* ;
    *1000 HLLL* ;
    *1001 HLLH* ;
    *1010 HLHL* ;
    *1011 HLHH* ;
    *1100 HHLL* ;
    *1101 HHLH* ;
    *1110 HHHL* ;
    *1111 HHHH* ; <ENDLOOPA>
/////////////////////////////////////////////////////    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;

    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
$EndPat2
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;   

/////////////////////////////////////////////////////
$Pat3
    *0000 LLLL* ; 
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ; <LOOP_CPU>
    *0001 LLLH* ;
    *0010 LLHL* ;
    *0011 LLHH* ;
    *0100 LHLL* ;
    *0101 LHLH* ;
    *0110 LHHL* ;
    *0111 LHHH* ;
    *1000 HLLL* ;
    *1001 HLLH* ;
    *1010 HLHL* ;
    *1011 HLHH* ;
    *1100 HHLL* ;
    *1101 HHLH* ;
    *1110 HHHL* ;
    *1111 HHHH* ; <ENDLOOP_CPU>
/////////////////////////////////////////////////////    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
$EndPat3
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;   
    

/////////////////////////////////////////////////////
$Pat4
    *0000 LLLL* ; 
    *0000 LLLL* ;
   
    *0000 0000* ; 
    *0000 0000* ; <LOOP_CPU>
    *0001 0001* ;
    *0010 0010* ;
    *0011 0011* ;
    *0100 0100* ;
    *0101 0101* ;
    *0110 0110* ;
    *0111 0111* ;
    *1000 1000* ;
    *1001 1001* ;
    *1010 1010* ;
    *1011 1011* ;
    *1100 1100* ;
    *1101 1101* ;
    *1110 1110* ;
    *1111 1111* ; <ENDLOOP_CPU>

/////////////////////////////////////////////////////    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
$EndPat4
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;   
    

/////////////////////////////////////////////////////
$PatRF
    *0000 LLLL* ; <RPT 10>
    *0000 LLLL* ; <LOOPA 1000>
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *1111 HHHH* ;
    *1111 HHHH* ;
    *1111 HHHH* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ; <ENDLOOPA>

/////////////////////////////////////////////////////    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
$EndRF
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
/////////////////////////////////////////////////////    
$PatRFTrig

    *0000 LLLL* ; <RPT 40>
    *0000 LLLL* ; [TRIG,  ]
    *0000 LLLL* ; <RPT 40>
    *0000 LLLL* ; 
    *0000 LLLL* ; <LOOP_CPU>
    *0000 LLLL* ; 
    *0000 LLLL* ;
    *0000 LLLL* ;
    *XXXX XXXX* ; //[TRIG,  ]
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *1111 HHHH* ;
    *1111 HHHH* ;
    *XXXX XXXX* ; <ENDLOOP_CPU>

/////////////////////////////////////////////////////
    *0000 LLLL* ; <RPT 40>
    *0000 LLLL* ; [, TRIG]
    *0000 LLLL* ; <RPT 40>
    *0000 LLLL* ; 
    *0000 LLLL* ; <LOOP_CPU>
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *XXXX XXXX* ; //[, TRIG]
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *1111 HHHH* ;
    *1111 HHHH* ;
    *1111 HHHH* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ; <ENDLOOP_CPU>    
    *XXXX XXXX* ;
    *XXXX XXXX* ;
$EndRFTrig    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    
/////////////////////////////////////////////////////    
$PatRFCpu

    *0000 LLLL* ; <RPT 4>
    *0000 LLLL* ; <RPT 4>
    *0000 LLLL* ; 
    *0000 LLLL* ; 
    *0000 LLLL* ; <LOOP_CPU>
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *1111 HHHH* ;
    *1111 HHHH* ;
    *1111 HHHH* ;
    *XXXX XXXX* ;
    *XXXX XXXX* ; <ENDLOOP_CPU>
    *XXXX XXXX* ;
    *XXXX XXXX* ;
    *0000 LLLL* ; 
    *XXXX XXXX* ;
    *XXXX XXXX* ;
/////////////////////////////////////////////////////


    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
$EndRFCpu    
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    *0000 LLLL* ;
    
$LAST
    *0000 LLLL* ; 
}
