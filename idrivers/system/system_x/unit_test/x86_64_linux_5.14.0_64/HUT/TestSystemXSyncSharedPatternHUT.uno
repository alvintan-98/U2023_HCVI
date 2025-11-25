Unison:SyntaxRevision7.000000;
Pattern Pattern1 {
Comment = "";
Type Logic;

PinList = "DPin";
PinUsage "DPin" = FX;
AliasMap LTXC_MSDMap;


$ThroughStart
*0* __NEWVECWFT__;
*1* __NEWVECWFT__;
*0* __NEWVECWFT__; <RPT 100>
$ThroughEnd
*0* __NEWVECWFT__;
$HandshakeStart
*0* __NEWVECWFT__; <COND !GF>
*0* __NEWVECWFT__; <CJMP .>
*1* __NEWVECWFT__;
*0* __NEWVECWFT__; <RPT 100>
$HandshakeEnd
*0* __NEWVECWFT__;
}

