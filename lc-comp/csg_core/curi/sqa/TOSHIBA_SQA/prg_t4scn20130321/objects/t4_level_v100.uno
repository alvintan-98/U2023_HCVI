Unison:SyntaxRevision6.310000;


__Levels ALLPIN_0V_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "3ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "ALLPIN"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "0V"; }
    	Vol = __Expression { __String = "0V"; }
    	Voh = __Expression { __String = "0V"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Levels ccm_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "3ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "ALLPIN"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "0V"; }
    	Vol = __Expression { __String = "-1V"; }
    	Voh = __Expression { __String = "-0.1V"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "SYNC_TRIGGER"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "0V"; }
    }
}
__Levels ccp_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "3ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "ALLPIN"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "0V"; }
    	Vol = __Expression { __String = "0.1V"; }
    	Voh = __Expression { __String = "1V"; }
    	Vref = __Expression { __String = "2V"; }
    }
}
__Levels dc_01_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    	Vol = __Expression { __String = "VIH_VNAND/2"; }
    	Voh = __Expression { __String = "VIH_VNAND/2"; }
    	Delay = __Expression { __String = "3ms"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    	Vol = __Expression { __String = "VIH_ANA/2"; }
    	Voh = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2"; }
    	Voh = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2"; }
    	Voh = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2"; }
    	Voh = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2"; }
    	Voh = __Expression { __String = "VIH_ANA/2"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2"; }
    	Voh = __Expression { __String = "VIH_HOST/2"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_NAND/2"; }
    	Voh = __Expression { __String = "VIH_NAND/2"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2"; }
    	Voh = __Expression { __String = "VIH_HOST/2"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2"; }
    	Voh = __Expression { __String = "VIH_NAND/2"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2"; }
    	Voh = __Expression { __String = "VIH_TEST/2"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    	Delay = __Expression { __String = "1ms"; }
    }
}
__Levels dc_01_L_Reg {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[15] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "VOUT"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "vddc/2"; }
    	Voh = __Expression { __String = "vddc/2"; }
    	Vref = __Expression { __String = "0V"; }
    }
}
__Levels dc_01_L_VIHL18 {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    	Delay = __Expression { __String = "3ms"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_HOST*0.35"; }
    	Vih = __Expression { __String = "VIH_HOST*0.65"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_NAND*0.2"; }
    	Vih = __Expression { __String = "VIH_NAND*0.8"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_HOST*0.35"; }
    	Vih = __Expression { __String = "VIH_HOST*0.65"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_NAND*0.2"; }
    	Vih = __Expression { __String = "VIH_NAND*0.8"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    	Delay = __Expression { __String = "1ms"; }
    }
}
__Levels dc_01_L_VIHL33 {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_HOST*0.25"; }
    	Vih = __Expression { __String = "VIH_HOST*0.625"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_NAND*0.2"; }
    	Vih = __Expression { __String = "VIH_NAND*0.8"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_HOST*0.25"; }
    	Vih = __Expression { __String = "VIH_HOST*0.625"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_NAND*0.2"; }
    	Vih = __Expression { __String = "VIH_NAND*0.8"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
}
__Levels dc_01_L_VIHLDDDR400 {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_VREF-0.115V"; }
    	Vih = __Expression { __String = "VIH_VREF+0.115V"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_VREF-0.115V"; }
    	Vih = __Expression { __String = "VIH_VREF+0.115V"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_VREF-0.115V"; }
    	Vih = __Expression { __String = "VIH_VREF+0.115V"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "VIH_VREF-0.115V"; }
    	Vih = __Expression { __String = "VIH_VREF+0.115V"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
}
__Levels dc_01_L_Hiz {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_01_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
}
__Levels dc_02_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[15] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_02_P12"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    	Delay = __Expression { __String = "2ms"; }
    }
}
__Levels dc_03_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[15] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_03_P12"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
}
__Levels dc_04_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	ExecSeq = __Expression { __String = "0"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	ExecSeq = __Expression { __String = "0"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	ExecSeq = __Expression { __String = "0"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	ExecSeq = __Expression { __String = "0"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "3ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[15] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_04_P12"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[16] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "SYNC_TRIGGER"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2"; }
    	Voh = __Expression { __String = "VIH_TEST/2"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    	Delay = __Expression { __String = "2ms"; }
    }
}
__Levels dc_05_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[15] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P12"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[16] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_05_P13"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
}
__Levels dc_06_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    	Delay = __Expression { __String = "3ms"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[15] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "dc_06_P12"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    	Delay = __Expression { __String = "2ms"; }
    }
}
__Levels membist_01_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "1ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "3ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[15] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P12"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[16] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "membist_01_P13"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[17] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[18] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[19] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[20] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
}
__Levels scan_01_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST+0.5V"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[15] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P12"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[16] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "scan_01_P13"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
}
__Levels usrfnc_01_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    	Delay = __Expression { __String = "2ms"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[15] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P12"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[16] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P13"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[17] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P14"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[18] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P15"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
    __Column[19] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_01_P16"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    	Delay = __Expression { __String = "2ms"; }
    }
}
__Levels usrfnc_02_L {
    __Column[0] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS3"; }
    	__ForceValue = __Expression { __String = "vnand33"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[1] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS1"; }
    	__ForceValue = __Expression { __String = "vccq"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[2] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS2"; }
    	__ForceValue = __Expression { __String = "vddc"; }
    	Delay = __Expression { __String = "0s"; }
    }
    __Column[3] {
    	__LevelsColumnType = __VIType;
    	__Group = __Expression { __String = "VS4"; }
    	__ForceValue = __Expression { __String = "0V"; }
    	Delay = __Expression { __String = "5ms"; }
    }
    __Column[4] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P01"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_ANA"; }
    }
    __Column[5] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P02"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    }
    __Column[6] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P03"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    }
    __Column[7] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P04"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    }
    __Column[8] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P05"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_VNAND"; }
    }
    __Column[9] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P06"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_ANA/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_ANA/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_ANA/2"; }
    }
    __Column[10] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P07"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[11] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P08"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[12] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P09"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_HOST"; }
    	Vol = __Expression { __String = "VIH_HOST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_HOST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_HOST/2"; }
    }
    __Column[13] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P10"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_NAND"; }
    	Vol = __Expression { __String = "VIH_NAND/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_NAND/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_NAND/2"; }
    }
    __Column[14] {
    	__LevelsColumnType = __DigitalType;
    	__Group = __Expression { __String = "usrfnc_02_P11"; }
    	ExecSeq = __Expression { __String = "1"; }
    	Vil = __Expression { __String = "0.000V"; }
    	Vih = __Expression { __String = "VIH_TEST"; }
    	Vol = __Expression { __String = "VIH_TEST/2-0.1V"; }
    	Voh = __Expression { __String = "VIH_TEST/2+0.1V"; }
    	Vref = __Expression { __String = "VIH_TEST/2"; }
    }
}
__Levels membist_02_L {
}

__Levels scan_02_L {
}
