Unison:U0.2:S4.3;

Pattern DIGKap {
Type Kap;
PinList = "AllPins";
PinUsage "AllPins" = FX;
AliasMap WFCompilerAliasMap;
AliasMap LTXC_DigMap = "SInPins+SOutPins";

/* [MX][    FX1   ][              FX2                 ][   FXHS   ] Currently FXHS is FX2 */
/* [            HWM           ][         HDM          ][    HWM   ] HWM or HDM Mode */
/* DDDMDDDDDDDDMMMMDDDDDDDDMMMMDDDDDDDDDDDDDDDDDMMMMMMMDDDDDDDDMMMM DIG or MSD */
/*                             222222233333334422233344             HDM Mode */

/* PPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPPP */
/* 0000000000000000000000000000000000000000000000000000000000000000 */
/* 0000000000111111111122222222223333333333444444444455555555556666 */
/* 0123456789012345678901234567890123456789012345678901234567890123 */

  *00000000xxxxxxxxxxxxxxxx00000000xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0;
  *11111111xxxxxxxxxxxxxxxx11111111xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0; <RPT 9>
  *00000000xxxxxxxxxxxxxxxx00000000xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0;
  *11111111xxxxxxxxxxxxxxxx11111111xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0; <RPT 9>
  *00000000xxxxxxxxxxxxxxxx00000000xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0;
  *11111111xxxxxxxxxxxxxxxx11111111xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0; <RPT 9>
  *00000000xxxxxxxxxxxxxxxx00000000xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0;
  *11111111xxxxxxxxxxxxxxxx11111111xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0; <RPT 9>
  *00000000xxxxxxxxxxxxxxxx00000000xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0;
  *11111111xxxxxxxxxxxxxxxx11111111xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0; <RPT 9>
  *00000000xxxxxxxxxxxxxxxx00000000xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0;
  *11111111xxxxxxxxxxxxxxxx11111111xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0; <RPT 9>
  *00000000xxxxxxxxxxxxxxxx00000000xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0;
  *11111111xxxxxxxxxxxxxxxx11111111xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0; <RPT 9>
  *00000000xxxxxxxxxxxxxxxx00000000xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0;
  *11111111xxxxxxxxxxxxxxxx11111111xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx* W0; <RPT 9>
}

