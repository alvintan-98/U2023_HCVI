Unison:SyntaxRevision6.430000;
Pattern SWITCH_SPEED_LNA_RX {
Mode MixedSignal;
AliasMap "DefaultAliasMap"; 
Type Generic;

PinList = "P00+P01"; 
Default TimeSet TQS_BURST_100MHz_TimeSet;


$START
*10*;
*00*; <LC1 1000> "Initialize UTP Loop Counter" 
*00*; <FLAG(GF OFF)>
*00*; <COND !GF>
*00*; <CJMP .>
*00*; <COND NZC1>
$LABEL_1
*01*; <RPT 10000> "STANDBY mode for 100us" 
*11*; <RPT 9998> "RX mode for 100us" 
*11*; <CJMP LABEL_1,DC1> "Jump to LABEL_1 if C1 is not 0" 
*00*; <STOP> "Halt pattern" 
}
