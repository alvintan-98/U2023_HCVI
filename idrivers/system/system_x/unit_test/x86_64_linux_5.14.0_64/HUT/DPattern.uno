Unison:SyntaxRevision1909.2;
Pattern DPattern {
Type Logic;

PinList = "P00+P01"; 
PinUsage "P00+P01" = FX; 
AliasMap LTXC_DigMap;

Default WaveformTable TimeSet_0;

$SP
*01*;
*10*;
*01*; //[TRIG]
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*;
*01*;
*10*; <JMP SP>
*01*; 
*10*; <STOP_IDLE>
}
