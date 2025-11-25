Unison:SyntaxRevision1909.20;
Pattern SubsetPinsEdit2 {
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
Type Logic;

PinList = "AllPins2";
Default SubsetPins = "AllIns2";
SubsetPins SubsetAllBids = "AllBids2";
PinUsage "AllPins2" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable TS01;
Default Vector *XXXXXXXX XXXXXXXX XXXXXXXX*;


$first_vector_label
*c101 111c*; "vector 0" 
*C011 111C*; "vector 1" 
*1101 111C*; "vector 2" 
*C110 111C*; "vector 3" 
*C111 0111*; "vector 4" 
*1111 1011*; "vector 5" 
*1111 1101*; "vector 6" 
*C111 1110*; "vector 7" 
*00000000 LLLLLLLL* TS01, SubsetAllBids; "vector 8" 
*00000001 LLLLLLLH* TS01, SubsetAllBids; "vector 9" 
*00000010 LLLLLLHL* TS01, SubsetAllBids; "vector 10" 
*00000100 LLLLLHLL* TS01, SubsetAllBids; "vector 11" 
*00001000 LLLLHLLL* TS01, SubsetAllBids; "vector 12" 
*00010000 LLLHLLLL* TS01, SubsetAllBids; "vector 13" 
*00100000 LLHLLLLL* TS01, SubsetAllBids; "vector 14" 
*01000000 LHLLLLLL* TS01, SubsetAllBids; "vector 15" 
*1111 1101*; "vector 16" 
*C111 1011*; "vector 17" 
*1111 0111*; "vector 18" 
*C110 1111*; "vector 10" 
*1101 1111*; "vector 20" 
*C011 1111*; "vector 21" 
*0111 1111*; "vector 22" 
*1111 1111*; "vector 23" 
}


