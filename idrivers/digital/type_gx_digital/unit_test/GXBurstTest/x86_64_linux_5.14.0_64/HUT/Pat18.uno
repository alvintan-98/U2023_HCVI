Unison:U1.0c:S5.3;
Pattern Pat18 {
Type Logic;
PinList = "P002+P004+P003+P005";
PinUsage  "P002+P004+P003+P005" = GX;
AliasMap LTXC_DigMap;
Default WaveformTable T0;
		     
*00 LL* ; "fails none"
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ; "fails none"
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*10 LL* ; "fails P003 on cycle 16"
*00 LL* ; 
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ; "fails none"
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*01 LL* ; "fails P005 on cycle 32"
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*11 LL* ; "fails P003 and P005 on cycle 41"
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ; "fails none"
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
*00 LL* ;
*11 HH* ;
}
