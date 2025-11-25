Unison:U0.2:S4.3;

Pattern Pat_SRU_02 {
Type Logic;
PinList = "P000";
PinUsage "P000" = FX;
AliasMap LTXC_DigMap;
Default WaveformTable W0;

SyncRef { SR0, SR1, SR2, SR3, SR4, SR5, SR6, SR7, SR8 }

    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,TRIG  ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,RESYNC,      ,      ,      ,      ,      ,      ]
}
