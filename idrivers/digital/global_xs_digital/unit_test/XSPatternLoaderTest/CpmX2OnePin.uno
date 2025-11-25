Unison:U0.2:S4.3;

Pattern CpmX1Simple {
Type Logic;
PinList = "P00";
PinUsage "P00" = FX;
DataRatio 2 = "P00";
AliasMap CUS_DigMap;

$start
*C1* T0;
*01* T0; <rpt 11>
*01* T0;
*00* T0; 
*01* T0;
*00* T0; 
*01* T0;
*00* T0; 
*01* T0;
*00* T0; 
*00* T0; <LoopA 15>
*00* T0;
*00* T0;
*00* T0;
*00* T0; <EndLoopA>
*01* T0;
*10* T0;
*01* T0;
*01* T0; <LCA 200>
$LoopStartX2
*00* T0;
*00* T0; <SetFlag (F1)>
*00* T0; 
*00* T0; 
*00* T0; 
*00* T0; <COND NZCA>
*00* T0; <CJMP LoopStartX2, CA-->
*00* T0;
*01* T0;
*10* T0; <rpt 11>
*01* T0;
*01* T0;
$lastVector
*00* T0;
}


