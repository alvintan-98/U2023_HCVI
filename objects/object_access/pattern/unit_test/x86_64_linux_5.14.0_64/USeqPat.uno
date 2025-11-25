Unison:U1.0c:S5.3;
Pattern USeqPat {
Comment = "This is multi-line object comments added to the pattern.
This is where we need to describe OLD and NEW syntax.

 PPPPPPPP PPPPPPPP PPPPPPPP PPPPPPPP
 00000000 00000000 00000000 00000000
 00000000 00111111 11112222 22222233
 01234567 89012345 67890123 45678901
 -------- -------- -----------------
 AllOuts  AllIns   AllBids
 -------- -------- -----------------

";

Type USeq;
PinList = "AllPins";
PinUsage "AllPins" = GX;
AliasMap LTXC_MSDMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX XXXXXXXX*;
USeqPins mspgPins = "AllIns";
USeqPins mspgPins2 = "AllOuts";


$first_vector_label_a
*XXXXXXXX * TS01, mspgPins;  <USEQ 200>   "start of uSequencer"
*11111111 * TS01, mspgPins;				      
*00000000 * TS01, mspgPins;				      
*XXXXXXXX * TS01, mspgPins;				     
*01111111 * TS01, mspgPins;				      
*10111111 * TS01, mspgPins;				     
*11011111 * TS01, mspgPins;				     
*11101111 * TS01, mspgPins;				     
*11110111 * TS01, mspgPins;                                   
*11111011 * TS01, mspgPins; 				     
*11111101 * TS01, mspgPins;				     
*11111110 * TS01, mspgPins; <RPT 100>			     
*XXXXXXXX * TS01, mspgPins; 				     
*11111110 * TS01, mspgPins;				     
*11111101 * TS01, mspgPins; 
*11111011 * TS01, mspgPins;				     
*11110111 * TS01, mspgPins; <ret>			     
*11101111 * TS01, mspgPins;                                   
*11011111 * TS01, mspgPins;				     
*10111111 * TS01, mspgPins;				     
*01111111 * TS01, mspgPins;				     
*XXXXXXXX * TS01, mspgPins;                                   
*10000000 * TS01, mspgPins;				     
*01000000 * TS01, mspgPins;				     
*00100000 * TS01, mspgPins;				     
*00010000 * TS01, mspgPins;				     
*00001000 * TS01, mspgPins; <USEQ_END>    "end of uSequencer 1"
*00000010 * TS01, mspgPins2;  <USEQ 200>   "start of uSequen"
*00000001 * TS01, mspgPins2; 				     
*XXXXXXXX * TS01, mspgPins2;				     
*00000001 * TS01, mspgPins2;				     
*00000010 * TS01, mspgPins2;				     
*00000100 * TS01, mspgPins2; <USEQ_END>				     
*00001000 * TS01, mspgPins; <USEQ 300>				     
*00010000 * TS01, mspgPins;				     
*00100000 * TS01, mspgPins;                                   
*01000000 * TS01, mspgPins; 				     
*10000000 * TS01, mspgPins;				     
*00000001 * TS01, mspgPins;				     
*00000010 * TS01, mspgPins;				     
*00000100 * TS01, mspgPins;				     
*00001000 * TS01, mspgPins;				     
*00010000 * TS01, mspgPins;				     
*00100000 * TS01, mspgPins; 
*01000000 * TS01, mspgPins;                                   
*10000000 * TS01, mspgPins;				     
*00000001 * TS01, mspgPins;				     
*00000010 * TS01, mspgPins;				     
*00000100 * TS01, mspgPins;				     
*00001000 * TS01, mspgPins;				     
*00010000 * TS01, mspgPins;				     
*00100000 * TS01, mspgPins;				     
*01000000 * TS01, mspgPins; <RET>			     
*10000000 * TS01, mspgPins;                                   
*00000001 * TS01, mspgPins;				     
*00000010 * TS01, mspgPins;				     
*00000100 * TS01, mspgPins;				     
*00001000 * TS01, mspgPins;				     
*00010000 * TS01, mspgPins;				     
*00100000 * TS01, mspgPins;				     
*01000000 * TS01, mspgPins; // Fails all pins		     
*10000000 * TS01, mspgPins; <RET>/* Fail all pins */	     
*00000001 * TS01, mspgPins;                                   
*00000010 * TS01, mspgPins;				     
*00000100 * TS01, mspgPins;				     
*00001000 * TS01, mspgPins;				     
*00010000 * TS01, mspgPins; 				     
*00100000 * TS01, mspgPins;				     
*01000000 * TS01, mspgPins;				     
*10000000 * TS01, mspgPins;				     
*00000001 * TS01, mspgPins; <USEQ_END>   "end of uSequencer 2"
}
