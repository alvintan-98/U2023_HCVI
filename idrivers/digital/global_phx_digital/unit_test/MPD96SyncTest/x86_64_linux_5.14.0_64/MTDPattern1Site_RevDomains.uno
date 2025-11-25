Unison:U1.0c:S5.3;

MTDPattern MTDPattern1Site_RevDomains {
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
    PinList = "P030";
    DataRatio 1 = "P030";
    PinUsage "P030" = D96;
    AliasMap LTXC_DigMap;
    Default WaveformTable WMTD;

    SyncRef { SRM01 }

    *0*; <RPT 450>
    *0*; [TRIG]
    *0*; <RPT 5500>
    *0*;
    *0*;
    *0*;
    *0*;
}

Domain DomainMP1 {
    Type Logic;
    PinList = "MP000";
    DataRatio 8 = "MP000";
    PinUsage "MP000" = MP;
    AliasMap LTXC_MPMap;
    Default WaveformTable WMTD;

    SyncRef { SRM02, SRM03, SRM04, SRM05, SRM06, SRM07, SRM08, SRM09 }

    *00000000*; <RPT 450>
    *00000000*; <RPT 450>

    *00000000*;
    *00000000*;

    *00000000*; <RPT 5500>
    *00000000*; <RPT 5500>

    *00000000*; [    ,    ,    ,    ,    ,    ,    ,TRIG]
    *00000000*;

    *00000000*;
    *00000000*;

    *00000000*;
    *00000000*;

    *00000000*;
    *00000000*;
}
