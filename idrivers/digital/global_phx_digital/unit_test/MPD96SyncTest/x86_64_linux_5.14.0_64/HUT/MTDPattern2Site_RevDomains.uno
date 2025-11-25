Unison:U0.2:S4.3;

MTDPattern MTDPattern2Site_RevDomains {
    DomainGroup DomainGroup1 {
        PeriodRatio = 1;
        Domain DomainMP1 {
            DomainRatio = 8;
        }
        Domain DomainD96 {
            DomainRatio = 16;
        }
    }
}

Domain DomainD96 {
    Type Logic;
    PinList = "P000";
    DataRatio 1 = "P000";
    PinUsage "P000" = D96;
    AliasMap LTXC_DigMap;
    Default WaveformTable WMTD;

    SyncRef { SRM01, SRM02 }

$ST_01 *0*; <RPT 450>
       *0*; [TRIG,]
       *0*; <RPT 5500>
       *0*; [,TRIG]
       *0*;
       *0*;
$SP_01 *0*;

$ST_02 *0*; <RPT 450>
       *0*; [,TRIG]
       *0*; <RPT 5500>
       *0*; [TRIG,]
       *0*;
       *0*;
$SP_02 *0*;
}

Domain DomainMP1 {
    Type Logic;
    PinList = "MP000";
    DataRatio 8 = "MP000";
    PinUsage "MP000" = MP;
    AliasMap LTXC_MPMap;
    Default WaveformTable WMTD;

    SyncRef { SRM03, SRM04, SRM05, SRM06, SRM07, SRM08, SRM09, SRM10, SRM11 }

$ST_01 *00000000*; <RPT 450>
       *00000000*; <RPT 450>

       *00000000*; [,,,,,,,TRIG,]
       *00000000*;

       *00000000*; <RPT 5500>
       *00000000*; <RPT 5500>

       *00000000*; [,,,,,,,,TRIG]
       *00000000*;

       *00000000*;
       *00000000*;

       *00000000*;
       *00000000*;

       *00000000*;
$SP_01 *00000000*;

$ST_02 *00000000*; <RPT 450>
       *00000000*; <RPT 450>

       *00000000*; [,,,,,TRIG,,,]
       *00000000*;

       *00000000*; <RPT 5500>
       *00000000*; <RPT 5500>

       *00000000*; [,,,,,,TRIG,,]
       *00000000*;

       *00000000*;
       *00000000*;

       *00000000*;
       *00000000*;

       *00000000*;
$SP_02 *00000000*;
}











