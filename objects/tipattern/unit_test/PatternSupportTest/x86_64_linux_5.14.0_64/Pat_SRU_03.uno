Unison:U0.2:S4.3;

MTDPattern Pat_SRU_03 {
    DomainGroup DG1 {
        PeriodRatio = 5;
        Domain DR8 {
	    DomainRatio = 8;
	}
        Domain DR4 {
	    DomainRatio = 4;
        }
    }
}	

Domain DR8 {

Type Logic;
PinList = "P000";
PinUsage "P000" = FX;
AliasMap LTXC_DigMap;
Default WaveformTable W0;

SyncRef { SR0_DR8, SR1_DR8, SR2_DR8, SR3_DR8, SR4_DR8, SR5_DR8, SR6_DUP, SR7_DR8, SR8_DR8 }

    *0*; [       ,        ,        ,        ,        ,        ,        ,        ,      ] // frame 1
    *0*; [       ,TRIG    ,        ,        ,        ,        ,        ,        ,      ] // frame 2
    *0*; [       ,        ,        ,        ,        ,        ,        ,        ,      ] // frame 3
    *0*; [       ,        ,RESYNC  ,        ,        ,        ,        ,        ,      ] // frame 4
}

Domain DR4 {

Type Logic;
PinList = "P001";
PinUsage "P001" = FX;
AliasMap LTXC_DigMap;
Default WaveformTable W0;

SyncRef { SR0_DR4, SR1_DR4, SR2_DR4, SR3_DR4, SR4_DR4, SR5_DR4, SR6_DUP, SR7_DR4, SR8_DR4 }

    *0*; [       ,        ,        ,TRIG    ,        ,        ,        ,        ,      ] // frame 1
    *0*; [       ,        ,        ,        ,        ,        ,        ,        ,      ]
    *0*; [       ,        ,        ,        ,        ,        ,        ,        ,      ] // frame 2
    *0*; [       ,        ,        ,        ,        ,        ,        ,RESYNC  ,      ]
    *0*; [       ,        ,        ,        ,        ,        ,        ,        ,      ] // frame 3
    *0*; [       ,        ,        ,        ,        ,        ,        ,        ,      ]
    *0*; [       ,        ,        ,        ,        ,        ,        ,        ,      ] // frame 4
    *0*; [       ,        ,        ,        ,        ,        ,        ,        ,      ]
}
