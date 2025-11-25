Unison:U0.2:S4.3;

Pattern Pat_SRU_01 {
Type Logic;
PinList = "P000";
PinUsage "P000" = FX;
AliasMap LTXC_DigMap;
Default WaveformTable W0;

SyncRef { SR0, SR1, SR2, SR3, SR4, SR5, SR6, SR7, SR8 }

$label_T

    *0*; [TRIG  ,      ,      ,      ,      ,      ,      ,      ,      ] // 0
    *0*; [      ,TRIG  ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,TRIG  ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,      ,TRIG  ,      ,      ,      ,      ,      ]

    *0*; [      ,      ,      ,      ,TRIG  ,      ,      ,      ,      ] // 4
    *0*; [      ,      ,      ,      ,      ,TRIG  ,      ,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,TRIG  ,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,TRIG  ,      ]

    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ] // 8
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [TRIG  ,TRIG  ,TRIG  ,      ,      ,      ,      ,      ,      ]

    *0*; [      ,      ,      ,TRIG  ,TRIG  ,TRIG  ,TRIG  ,      ,      ] // 12
    *0*; [      ,      ,      ,      ,      ,      ,      ,TRIG  ,TRIG  ]
    *0*; [TRIG  ,      ,TRIG  ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,TRIG  ,      ,TRIG  ,      ,      ,      ,      ,      ]

    *0*; [      ,      ,      ,      ,TRIG  ,      ,TRIG  ,      ,      ] // 16
    *0*; [      ,      ,      ,      ,      ,TRIG  ,      ,TRIG  ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,TRIG  ]
    *0*; [TRIG  ,TRIG  ,TRIG  ,TRIG  ,TRIG  ,TRIG  ,TRIG  ,TRIG  ,TRIG  ]

$label_RT

    *0*; [RESYNC,      ,      ,      ,      ,      ,      ,      ,      ] // 20
    *0*; [      ,TRIG  ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,RESYNC,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,      ,TRIG  ,      ,      ,      ,      ,      ]

    *0*; [      ,      ,      ,      ,RESYNC,      ,      ,      ,      ] // 24
    *0*; [      ,      ,      ,      ,      ,TRIG  ,      ,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,RESYNC,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,TRIG  ,      ]

    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,RESYNC] // 28
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [TRIG  ,RESYNC,TRIG  ,      ,      ,      ,      ,      ,      ]

    *0*; [      ,      ,      ,RESYNC,TRIG  ,RESYNC,TRIG  ,      ,      ] // 32
    *0*; [      ,      ,      ,      ,      ,      ,      ,RESYNC,TRIG  ]
    *0*; [RESYNC,      ,TRIG  ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,RESYNC,      ,TRIG  ,      ,      ,      ,      ,      ]

    *0*; [      ,      ,      ,      ,RESYNC,      ,TRIG  ,      ,      ] // 36
    *0*; [      ,      ,      ,      ,      ,RESYNC,      ,TRIG  ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,RESYNC]
    *0*; [TRIG  ,RESYNC,TRIG  ,RESYNC,TRIG  ,RESYNC,TRIG  ,RESYNC,TRIG  ]

$label_R

    *0*; [RESYNC,      ,      ,      ,      ,      ,      ,      ,      ] // 40
    *0*; [      ,RESYNC,      ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,RESYNC,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,      ,RESYNC,      ,      ,      ,      ,      ]

    *0*; [      ,      ,      ,      ,RESYNC,      ,      ,      ,      ] // 44
    *0*; [      ,      ,      ,      ,      ,RESYNC,      ,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,RESYNC,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,RESYNC,      ]

    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,RESYNC] // 48
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,      ]
    *0*; [RESYNC,RESYNC,RESYNC,      ,      ,      ,      ,      ,      ]

    *0*; [      ,      ,      ,RESYNC,RESYNC,RESYNC,RESYNC,      ,      ] // 52
    *0*; [      ,      ,      ,      ,      ,      ,      ,RESYNC,RESYNC]
    *0*; [RESYNC,      ,RESYNC,      ,      ,      ,      ,      ,      ]
    *0*; [      ,RESYNC,      ,RESYNC,      ,      ,      ,      ,      ]

    *0*; [      ,      ,      ,      ,RESYNC,      ,RESYNC,      ,      ] // 56
    *0*; [      ,      ,      ,      ,      ,RESYNC,      ,RESYNC,      ]
    *0*; [      ,      ,      ,      ,      ,      ,      ,      ,RESYNC]
    *0*; [RESYNC,RESYNC,RESYNC,RESYNC,RESYNC,RESYNC,RESYNC,RESYNC,RESYNC]
}







