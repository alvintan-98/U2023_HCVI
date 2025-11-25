Unison:U0.2:S4.3;

Pattern PatSupportSimpleSubr {
Type Logic;
PinList = "AllPins";
PinUsage "AllPins" = FX;
AliasMap AliasMapCom;
Default WaveformTable W0;

$start

*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*;       		" 0"
*ZoSN ZoSN ZoSN ZoSN ZoSN ZoSN ZoSN ZoSN*;  	 		" 1"
*zOZo zOZo zOZo zOZo zOZo zOZo zOZo zOZo*; <RPT 10> 		" 2"
*NnzO NnzO NnzO NnzO NnzO NnzO NnzO NnzO*;			" 3"
*osNn osNn osNn osNn osNn osNn osNn osNn*;			" 4"
*OSos OSos OSos OSos OSos OSos OSos OSos*; <RPT 20>		" 5"
*nZOS nZOS nZOS nZOS nZOS nZOS nZOS nZOS*;			" 6"
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*; <Jsr subp1>		" 7"
*SNsz SNsz SNsz SNsz SNsz SNsz SNsz SNsz*;			" 8"
*ZoSN ZoSN ZoSN ZoSN ZoSN ZoSN ZoSN ZoSN*;   			" 9"
*zOZo zOZo zOZo zOZo zOZo zOZo zOZo zOZo*; <Jsr sub_simpe2>	"10"
*NnzO NnzO NnzO NnzO NnzO NnzO NnzO NnzO*;			"11"
*osNn osNn osNn osNn osNn osNn osNn osNn*; <jsr sub_simpe2>	"12"
*OSos OSos OSos OSos OSos OSos OSos OSos*; <jsr subp1>		"13"
*nZOS nZOS nZOS nZOS nZOS nZOS nZOS nZOS*;			"14"
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*;			"15"
*SNsz SNsz SNsz SNsz SNsz SNsz SNsz SNsz*;			"16"
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ*; <RPT 26>		"17"
*ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ ZZZZ*; <RPT 10>		"18"
$LAST	
*xxxx xxxx xxxx xxxx xxxx xxxx xxxx xxxx*;  <Stop>      	"19"

Subroutine subp1() {
"------------------------------------------------------- "
"  Subroutine subp1()  // same name as subr in PatSupportSubrParams  "
"------------------------------------------------------- "
*nZOS nZOS nZOS nZOS nZOS nZOS nZOS nZOS*;
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*; 
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*;
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*; 
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*;
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*;
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*;
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*;
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*;
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*;
}

Subroutine sub_simpe2() {
"------------------------------------------------------- "
"  Subroutine sub_simpe2()                                      "
"------------------------------------------------------- "
*sznZ sznZ sznZ sznZ sznZ sznZ sznZ sznZ*;
*SNsz SNsz SNsz SNsz SNsz SNsz SNsz SNsz*; <RPT 3>
*SNsz SNsz SNsz SNsz SNsz SNsz SNsz SNsz*; <RPT 4>
*sZOS nZOS nZOS nZOS nZOS nZOS nZOS nZOS*;
}

}






 





