Unison:SyntaxRevision6.310000;


__WaveformTable tmg_ALLPIN_Open_T_T1 {
    __Cell "ALLPIN" 0/1 ALLPIN_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_ALLPIN_FIXL_T_T1 {
    __Cell "ALLPIN" 0/1 ALLPIN_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "0ns"; }
        }
    }
}

__WaveformTable tmg_vffunc_T_T1 {
    __Period "10us";
    __Cell "ALLPIN" 0/1 ALLPIN_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "0nS"; }
        }
    }
    __Cell "ALLPIN" D ALLPIN_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "0nS"; @ "0nS"; }
        }
    }
    __Cell "ALLPIN" L/H ALLPIN_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "8uS"; }
        }
    }
    __Cell "ALLPIN" X ALLPIN_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "ALLPIN" Z ALLPIN_Z {
        __Data 3;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "ALLPIN" C ALLPIN_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "8uS"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_01_T_T1 {
    __Cell "dc_01_P01" 0/1 dc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P01" D dc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" 0/1 dc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" D dc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" 0/1 dc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" D dc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" 0/1 dc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" D dc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" 0/1 dc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" D dc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P06" L/H dc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P06" X dc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P06" C dc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" L/H dc_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" X dc_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P07" C dc_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" 0/1 dc_01_P08_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "0nS"; }
        }
    }
    __Cell "dc_01_P08" D dc_01_P08_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "0nS"; @ "0nS"; }
        }
    }
    __Cell "dc_01_P08" L/H dc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" X dc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P08" C dc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P09" 0/1 dc_01_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" D dc_01_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" L/H dc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" X dc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P09" C dc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" 0/1 dc_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" D dc_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" L/H dc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" X dc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P10" C dc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" 0/1 dc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" D dc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" L/H dc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" X dc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P11" C dc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_01_T_DOSC_T1 {
    __Period "dc_01_Rate01";
    __Cell "dc_01_P01" 0/1 dc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P01" D dc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" 0/1 dc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" D dc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" 0/1 dc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" D dc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" 0/1 dc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" D dc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" 0/1 dc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" D dc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P06" L/H dc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P06" X dc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P06" C dc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" L/H dc_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" X dc_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P07" C dc_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" L/H dc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" X dc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P08" C dc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P09" 0/1 dc_01_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" D dc_01_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" L/H dc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" X dc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P09" C dc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" 0/1 dc_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" D dc_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" L/H dc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" X dc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P10" C dc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" 0/1 dc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" D dc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" L/H dc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" X dc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P11" C dc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "WEZ" 0/1 WEZ_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*30/100"; __DriveLow @ "dc_01_Rate01*60/100"; }
        }
    }
    __Cell "WEZ" N WEZ_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*30/100"; __DriveLow @ "dc_01_Rate01*60/100"; }
        }
    }
    __Cell "WEZ" P WEZ_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*30/100"; __DriveLow @ "dc_01_Rate01*60/100"; }
        }
    }
    __Cell "WEZ" L/H WEZ_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "WEZ" X WEZ_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "WEZ" C WEZ_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_01_T_Hiz_T1 {
    __Cell "dc_01_P01" 0/1 dc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P01" D dc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" 0/1 dc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" D dc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" 0/1 dc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" D dc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" 0/1 dc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" D dc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" 0/1 dc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" D dc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P06" L/H dc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P06" X dc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P06" C dc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" L/H dc_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" X dc_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P07" C dc_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" L/H dc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" X dc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P08" C dc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P09" 0/1 dc_01_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" D dc_01_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" L/H dc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" X dc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P09" C dc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" 0/1 dc_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" D dc_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" L/H dc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" X dc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P10" C dc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" 0/1 dc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" D dc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" L/H dc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" X dc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P11" C dc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_01_T_Cal_T1 {
    __Cell "dc_01_P01" 0/1 dc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P01" D dc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" 0/1 dc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" D dc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" 0/1 dc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" D dc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" 0/1 dc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" D dc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" 0/1 dc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" D dc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P06" L/H dc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P06" X dc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P06" C dc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" L/H dc_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" X dc_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P07" C dc_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" L/H dc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" X dc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P08" C dc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P09" 0/1 dc_01_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" D dc_01_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" L/H dc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" X dc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P09" C dc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" 0/1 dc_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" D dc_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" L/H dc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" X dc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P10" C dc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" 0/1 dc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" D dc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" L/H dc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" X dc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P11" C dc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_01_T_Reg_T1 {
    __Cell "dc_01_P01" 0/1 dc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P01" D dc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" 0/1 dc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P02" D dc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" 0/1 dc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P03" D dc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" 0/1 dc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P04" D dc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" 0/1 dc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P05" D dc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P06" L/H dc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P06" X dc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P06" C dc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" L/H dc_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P07" X dc_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P07" C dc_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" L/H dc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P08" X dc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P08" C dc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*90/100"; }
        }
    }
    __Cell "dc_01_P09" 0/1 dc_01_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" D dc_01_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" L/H dc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P09" X dc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P09" C dc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" 0/1 dc_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" D dc_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" L/H dc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P10" X dc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P10" C dc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" 0/1 dc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" D dc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_01_Rate01*0/100"; @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" L/H dc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "dc_01_P11" X dc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_01_P11" C dc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_01_Rate01*0/100"; }
        }
    }
    __Cell "VOUT" L/H VOUT_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "12.5000nS"; }
        }
    }
    __Cell "VOUT" X VOUT_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "VOUT" C VOUT_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "12.5000nS"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_02_T_T1 {
    __Cell "dc_02_P01" 0/1 dc_02_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P01" D dc_02_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P02" 0/1 dc_02_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P02" D dc_02_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P03" 0/1 dc_02_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P03" D dc_02_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P04" 0/1 dc_02_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P04" D dc_02_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P05" 0/1 dc_02_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P05" D dc_02_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P06" L/H dc_02_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P06" X dc_02_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P06" C dc_02_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P07" L/H dc_02_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P07" X dc_02_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P07" C dc_02_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P08" L/H dc_02_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P08" X dc_02_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P08" C dc_02_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P09" 0/1 dc_02_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P09" D dc_02_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P09" L/H dc_02_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P09" X dc_02_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P09" C dc_02_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P10" 0/1 dc_02_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P10" D dc_02_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P10" L/H dc_02_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P10" X dc_02_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P10" C dc_02_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P11" 0/1 dc_02_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P11" D dc_02_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P11" L/H dc_02_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P11" X dc_02_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P11" C dc_02_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P12" 0/1 dc_02_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*20/100"; __DriveLow @ "dc_02_Rate01*70/100"; }
        }
    }
    __Cell "dc_02_P12" N dc_02_P12_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*20/100"; __DriveLow @ "dc_02_Rate01*70/100"; }
        }
    }
    __Cell "dc_02_P12" P dc_02_P12_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*20/100"; __DriveLow @ "dc_02_Rate01*70/100"; }
        }
    }
    __Cell "dc_02_P12" L/H dc_02_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P12" X dc_02_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P12" C dc_02_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_02_T_Cal_T1 {
    __Period "dc_02_Rate01";
    __Cell "dc_02_P01" 0/1 dc_02_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P01" D dc_02_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P02" 0/1 dc_02_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P02" D dc_02_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P03" 0/1 dc_02_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P03" D dc_02_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P04" 0/1 dc_02_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P04" D dc_02_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P05" 0/1 dc_02_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P05" D dc_02_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P06" L/H dc_02_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P06" X dc_02_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P06" C dc_02_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P07" L/H dc_02_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P07" X dc_02_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P07" C dc_02_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P08" L/H dc_02_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P08" X dc_02_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P08" C dc_02_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P09" 0/1 dc_02_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P09" D dc_02_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P09" L/H dc_02_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P09" X dc_02_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P09" C dc_02_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P10" 0/1 dc_02_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P10" D dc_02_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P10" L/H dc_02_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P10" X dc_02_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P10" C dc_02_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P11" 0/1 dc_02_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P11" D dc_02_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*0/100"; @ "dc_02_Rate01*0/100"; }
        }
    }
    __Cell "dc_02_P11" L/H dc_02_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P11" X dc_02_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P11" C dc_02_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P12" 0/1 dc_02_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*20/100"; __DriveLow @ "dc_02_Rate01*70/100"; }
        }
    }
    __Cell "dc_02_P12" N dc_02_P12_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*20/100"; __DriveLow @ "dc_02_Rate01*70/100"; }
        }
    }
    __Cell "dc_02_P12" P dc_02_P12_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_02_Rate01*20/100"; __DriveLow @ "dc_02_Rate01*70/100"; }
        }
    }
    __Cell "dc_02_P12" L/H dc_02_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "dc_02_P12" X dc_02_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_02_P12" C dc_02_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_02_Rate01*90/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_03_T_T1 {
    __Cell "dc_03_P01" 0/1 dc_03_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P01" D dc_03_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P02" 0/1 dc_03_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P02" D dc_03_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P03" 0/1 dc_03_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P03" D dc_03_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P04" 0/1 dc_03_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P04" D dc_03_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P05" 0/1 dc_03_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P05" D dc_03_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P06" L/H dc_03_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P06" X dc_03_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_03_P06" C dc_03_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P07" L/H dc_03_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P07" X dc_03_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_03_P07" C dc_03_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P08" L/H dc_03_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P08" X dc_03_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_03_P08" C dc_03_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P09" 0/1 dc_03_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P09" D dc_03_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P09" L/H dc_03_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P09" X dc_03_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_03_P09" C dc_03_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P10" 0/1 dc_03_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P10" D dc_03_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P10" L/H dc_03_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P10" X dc_03_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_03_P10" C dc_03_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P11" 0/1 dc_03_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P11" D dc_03_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*0/100"; @ "dc_03_Rate01*0/100"; }
        }
    }
    __Cell "dc_03_P11" L/H dc_03_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P11" X dc_03_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_03_P11" C dc_03_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P12" 0/1 dc_03_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*30/100"; __DriveLow @ "dc_03_Rate01*60/100"; }
        }
    }
    __Cell "dc_03_P12" N dc_03_P12_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*30/100"; __DriveLow @ "dc_03_Rate01*60/100"; }
        }
    }
    __Cell "dc_03_P12" P dc_03_P12_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_03_Rate01*30/100"; __DriveLow @ "dc_03_Rate01*60/100"; }
        }
    }
    __Cell "dc_03_P12" L/H dc_03_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "dc_03_P12" X dc_03_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_03_P12" C dc_03_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_03_Rate01*90/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_04_T_T1 {
    __Cell "dc_04_P01" 0/1 dc_04_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P01" D dc_04_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P02" 0/1 dc_04_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P02" D dc_04_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P03" 0/1 dc_04_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P03" D dc_04_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P04" 0/1 dc_04_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P04" D dc_04_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P05" 0/1 dc_04_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P05" D dc_04_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P06" 0/1 dc_04_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*10/100"; __DriveLow @ "dc_04_Rate01*60/100"; }
        }
    }
    __Cell "dc_04_P06" N dc_04_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*10/100"; __DriveLow @ "dc_04_Rate01*60/100"; }
        }
    }
    __Cell "dc_04_P06" P dc_04_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*10/100"; __DriveLow @ "dc_04_Rate01*60/100"; }
        }
    }
    __Cell "dc_04_P07" L/H dc_04_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P07" X dc_04_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P07" C dc_04_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P08" L/H dc_04_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P08" X dc_04_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P08" C dc_04_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P09" L/H dc_04_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P09" X dc_04_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P09" C dc_04_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P10" 0/1 dc_04_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P10" D dc_04_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P10" L/H dc_04_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P10" X dc_04_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P10" C dc_04_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P11" 0/1 dc_04_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P11" D dc_04_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P11" L/H dc_04_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P11" X dc_04_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P11" C dc_04_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P12" 0/1 dc_04_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P12" D dc_04_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_04_Rate01*0/100"; @ "dc_04_Rate01*0/100"; }
        }
    }
    __Cell "dc_04_P12" L/H dc_04_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "dc_04_P12" X dc_04_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P12" C dc_04_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_04_Rate01*98/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_06_T_T1 {
    __Period "dc_06_Rate01";
    __Cell "dc_05_P01" 0/1 dc_05_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*0/10"; }
        }
    }
    __Cell "dc_05_P01" D dc_05_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*0/10"; @ "dc_06_Rate01*0/10"; }
        }
    }
    __Cell "dc_05_P02" 0/1 dc_05_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P02" D dc_05_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P03" 0/1 dc_05_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P03" D dc_05_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P04" 0/1 dc_05_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P04" D dc_05_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P05" 0/1 dc_05_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P05" D dc_05_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P06" 0/1 dc_05_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P06" D dc_05_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P07" L/H dc_05_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P07" X dc_05_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P07" C dc_05_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P08" L/H dc_05_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P08" X dc_05_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P08" C dc_05_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P09" L/H dc_05_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P09" X dc_05_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P09" C dc_05_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P10" 0/1 dc_05_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P10" D dc_05_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P10" L/H dc_05_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P10" X dc_05_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P10" C dc_05_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P11" 0/1 dc_05_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P11" D dc_05_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P11" L/H dc_05_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P11" X dc_05_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P11" C dc_05_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P12" 0/1 dc_05_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P12" D dc_05_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; @ "dc_06_Rate01*2/10"; }
        }
    }
    __Cell "dc_05_P12" L/H dc_05_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P12" X dc_05_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P12" C dc_05_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P13" 0/1 dc_05_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; __DriveLow @ "dc_06_Rate01*7/10"; }
        }
    }
    __Cell "dc_05_P13" N dc_05_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; __DriveLow @ "dc_06_Rate01*7/10"; }
        }
    }
    __Cell "dc_05_P13" P dc_05_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate01*2/10"; __DriveLow @ "dc_06_Rate01*7/10"; }
        }
    }
    __Cell "dc_05_P13" L/H dc_05_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "dc_05_P13" X dc_05_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P13" C dc_05_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate01*8/10"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_07_T_T1 {
    __Period "dc_07_Rate01";
    __Cell "dc_06_P01" 0/1 dc_06_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P01" D dc_06_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P02" 0/1 dc_06_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P02" D dc_06_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P03" 0/1 dc_06_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P03" D dc_06_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P04" 0/1 dc_06_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P04" D dc_06_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P05" 0/1 dc_06_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P05" D dc_06_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P06" 0/1 dc_06_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; __DriveLow @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P06" N dc_06_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; __DriveLow @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P06" P dc_06_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; __DriveLow @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P07" L/H dc_06_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P07" X dc_06_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P07" C dc_06_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P08" L/H dc_06_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P08" X dc_06_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P08" C dc_06_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P09" L/H dc_06_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P09" X dc_06_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P09" C dc_06_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P10" 0/1 dc_06_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P10" D dc_06_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P10" L/H dc_06_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P10" X dc_06_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P10" C dc_06_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P11" 0/1 dc_06_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P11" D dc_06_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P11" L/H dc_06_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P11" X dc_06_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P11" C dc_06_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P12" 0/1 dc_06_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P12" D dc_06_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate01*0/100"; @ "dc_07_Rate01*0/100"; }
        }
    }
    __Cell "dc_06_P12" L/H dc_06_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "dc_06_P12" X dc_06_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P12" C dc_06_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate01*90/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
    __Cell "VOUT" X VOUT {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_membist_01_T_T1 {
    __Period "membist_01_Rate01";
    __Cell "membist_01_P01" 0/1 membist_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P01" D membist_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P02" 0/1 membist_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P02" D membist_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P03" 0/1 membist_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P03" D membist_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P04" 0/1 membist_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P04" D membist_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P05" 0/1 membist_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P05" D membist_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P06" 0/1 membist_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; __DriveLow @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P06" N membist_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; __DriveLow @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P06" P membist_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; __DriveLow @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P07" L/H/X membist_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P07" C membist_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P08" L/H/X membist_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P08" C membist_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P09" L/H/X membist_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P09" C membist_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P10" 0/1 membist_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P10" D membist_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P10" L/H/X membist_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P10" C membist_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P11" 0/1 membist_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P11" D membist_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P11" L/H/X membist_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P11" C membist_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P12" 0/1 membist_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P12" D membist_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P12" L/H/X membist_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P12" C membist_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P13" 0/1 membist_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; __DriveLow @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P13" N membist_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; __DriveLow @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P13" P membist_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate01*0/100"; __DriveLow @ "membist_01_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P13" L/H/X membist_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P13" C membist_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate01*55/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_membist_02_T_T1 {
    __Cell "membist_01_P01" 0/1 membist_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P01" D membist_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P02" 0/1 membist_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P02" D membist_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P03" 0/1 membist_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P03" D membist_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P04" 0/1 membist_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P04" D membist_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P05" 0/1 membist_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P05" D membist_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P06" 0/1 membist_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; __DriveLow @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P06" N membist_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; __DriveLow @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P06" P membist_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; __DriveLow @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P07" L/H membist_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P07" X membist_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P07" C membist_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P08" L/H membist_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P08" X membist_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P08" C membist_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P09" L/H membist_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P09" X membist_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P09" C membist_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P10" 0/1 membist_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P10" D membist_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P10" L/H membist_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P10" X membist_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P10" C membist_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P11" 0/1 membist_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P11" D membist_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P11" L/H membist_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P11" X membist_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P11" C membist_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P12" 0/1 membist_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P12" D membist_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P12" L/H membist_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P12" X membist_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P12" C membist_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P13" 0/1 membist_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; __DriveLow @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P13" N membist_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; __DriveLow @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P13" P membist_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate01*0/100"; __DriveLow @ "membist_02_Rate01*0/100"; }
        }
    }
    __Cell "membist_01_P13" L/H membist_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "membist_01_P13" X membist_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P13" C membist_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate01*55/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_scan_02_T_T1 {
    __Period "scan_02_Rate01";
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P01" D scan_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P02" D scan_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P03" D scan_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P04" D scan_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P05" D scan_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveLow @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveLow @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveLow @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P07" L/H/X scan_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P07" C scan_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P08" L/H/X scan_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P08" C scan_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P09" L/H/X scan_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P09" C scan_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P10" D scan_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P10" L/H/X scan_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P10" C scan_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P11" D scan_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P11" L/H/X scan_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P11" C scan_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P12" D scan_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P12" L/H/X scan_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P12" C scan_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveHigh @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveHigh @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveHigh @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" L/H/X scan_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P13" C scan_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "0ns"; }
        }
    }
}

__WaveformTable tmg_scan_02_T_T1_Scan {
    __Period "scan_02_Rate01";
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P01" D scan_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P02" D scan_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P03" D scan_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P04" D scan_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P05" D scan_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveLow @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveLow @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveLow @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P07" L/H/X scan_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P07" C scan_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P08" L/H/X scan_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P08" C scan_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P09" L/H/X scan_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P09" C scan_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P10" D scan_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P10" L/H/X scan_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P10" C scan_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P11" D scan_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P11" L/H/X scan_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P11" C scan_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P12" D scan_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*0/50"; @ "scan_02_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P12" L/H/X scan_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P12" C scan_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveHigh @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveHigh @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate01*39/50"; __DriveHigh @ "scan_02_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" L/H/X scan_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P13" C scan_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate01*38/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}





__WaveformTable tmg_scan_03_T_T1 {
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P01" D scan_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P02" D scan_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P03" D scan_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P04" D scan_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P05" D scan_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*39/50"; __DriveLow @ "scan_03_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*39/50"; __DriveLow @ "scan_03_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*39/50"; __DriveLow @ "scan_03_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P07" L/H scan_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P07" X scan_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P07" C scan_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P08" L/H scan_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P08" X scan_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P08" C scan_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P09" L/H scan_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P09" X scan_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P09" C scan_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P10" D scan_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P10" L/H scan_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P10" X scan_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P10" C scan_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P11" D scan_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P11" L/H scan_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P11" X scan_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P11" C scan_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P12" D scan_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*0/50"; @ "scan_03_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P12" L/H scan_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P12" X scan_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P12" C scan_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*39/50"; __DriveHigh @ "scan_03_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*39/50"; __DriveHigh @ "scan_03_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate01*39/50"; __DriveHigh @ "scan_03_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" L/H scan_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P13" X scan_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P13" C scan_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate01*38/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_scan_04_T_T1 {
    __Period "scan_04_Rate01";
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P01" D scan_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P02" D scan_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P03" D scan_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P04" D scan_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P05" D scan_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*39/50"; __DriveLow @ "scan_04_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*39/50"; __DriveLow @ "scan_04_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*39/50"; __DriveLow @ "scan_04_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P07" L/H/X scan_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P07" C scan_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P08" L/H/X scan_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P08" C scan_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P09" L/H/X scan_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P09" C scan_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P10" D scan_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P10" L/H/X scan_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P10" C scan_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P11" D scan_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P11" L/H/X scan_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P11" C scan_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P12" D scan_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*0/50"; @ "scan_04_Rate01*0/50"; }
        }
    }
    __Cell "scan_01_P12" L/H/X scan_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P12" C scan_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*39/50"; __DriveHigh @ "scan_04_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*39/50"; __DriveHigh @ "scan_04_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate01*39/50"; __DriveHigh @ "scan_04_Rate01*49/50"; }
        }
    }
    __Cell "scan_01_P13" L/H/X scan_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "scan_01_P13" C scan_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate01*38/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_usrfnc_01_T_T1 {
    __Period "usrfnc_01_Rate01";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*20/50"; @ "usrfnc_01_Rate01*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*15/50"; @ "usrfnc_01_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*0/50"; @ "usrfnc_01_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*5/50"; @ "usrfnc_01_Rate01*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*10/50"; @ "usrfnc_01_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*10/50"; @ "usrfnc_01_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate01*15/50"; @ "usrfnc_01_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate01*35/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_usrfnc_02_T_T1 {
    __Period "usrfnc_02_Rate01";
    __Cell "usrfnc_02_P01" 0/1 usrfnc_02_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P01" D usrfnc_02_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P02" 0/1 usrfnc_02_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P02" D usrfnc_02_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P03" 0/1 usrfnc_02_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P03" D usrfnc_02_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P04" 0/1 usrfnc_02_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P04" D usrfnc_02_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P05" 0/1 usrfnc_02_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P05" D usrfnc_02_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P06" L/H usrfnc_02_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P06" X usrfnc_02_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P06" C usrfnc_02_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P07" L/H usrfnc_02_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P07" X usrfnc_02_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P07" C usrfnc_02_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P08" L/H usrfnc_02_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P08" X usrfnc_02_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P08" C usrfnc_02_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P09" 0/1 usrfnc_02_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P09" D usrfnc_02_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P09" L/H usrfnc_02_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P09" X usrfnc_02_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P09" C usrfnc_02_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P10" 0/1 usrfnc_02_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P10" D usrfnc_02_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P10" L/H usrfnc_02_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P10" X usrfnc_02_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P10" C usrfnc_02_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P11" 0/1 usrfnc_02_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P11" D usrfnc_02_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate01*0/50"; @ "usrfnc_02_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_02_P11" L/H usrfnc_02_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "usrfnc_02_P11" X usrfnc_02_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P11" C usrfnc_02_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate01*48/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
    __Cell "VOUT" X VOUT {
        __Data 2;
        __Drive {
            __EntryState __DriveOff;
            __Waveform { @ "0ns"; }
        }
    }
}

__WaveformTable tmg_usrfnc_03_T_T1 {
    __Period "usrfnc_03_Rate01";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*20/50"; @ "usrfnc_03_Rate01*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*15/50"; @ "usrfnc_03_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*0/50"; @ "usrfnc_03_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*5/50"; @ "usrfnc_03_Rate01*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*10/50"; @ "usrfnc_03_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*10/50"; @ "usrfnc_03_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate01*15/50"; @ "usrfnc_03_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate01*35/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_usrfnc_04_T_T1 {
    __Period "usrfnc_04_Rate01";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*20/50"; @ "usrfnc_04_Rate01*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*15/50"; @ "usrfnc_04_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*0/50"; @ "usrfnc_04_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*5/50"; @ "usrfnc_04_Rate01*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*10/50"; @ "usrfnc_04_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*10/50"; @ "usrfnc_04_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate01*15/50"; @ "usrfnc_04_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate01*35/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}

__WaveformTable tmg_dc_08_T_T1 {
}

__WaveformTable tmg_membist_03_T_T1 {
}
__WaveformTable tmg_dc_06_T_T2 {
    __Period "dc_06_Rate02";
    __Cell "dc_05_P01" 0/1 dc_05_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*0/100"; }
        }
    }
    __Cell "dc_05_P01" D dc_05_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*0/100"; @ "dc_06_Rate02*0/100"; }
        }
    }
    __Cell "dc_05_P02" 0/1 dc_05_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P02" D dc_05_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P03" 0/1 dc_05_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P03" D dc_05_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P04" 0/1 dc_05_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P04" D dc_05_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P05" 0/1 dc_05_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P05" D dc_05_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P06" 0/1 dc_05_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P06" D dc_05_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P07" L/H dc_05_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P07" X dc_05_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P07" C dc_05_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P08" L/H dc_05_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P08" X dc_05_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P08" C dc_05_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P09" L/H dc_05_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P09" X dc_05_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P09" C dc_05_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P10" 0/1 dc_05_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P10" D dc_05_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P10" L/H dc_05_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P10" X dc_05_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P10" C dc_05_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P11" 0/1 dc_05_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P11" D dc_05_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P11" L/H dc_05_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P11" X dc_05_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P11" C dc_05_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P12" 0/1 dc_05_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P12" D dc_05_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; @ "dc_06_Rate02*20/100"; }
        }
    }
    __Cell "dc_05_P12" L/H dc_05_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P12" X dc_05_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P12" C dc_05_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P13" 0/1 dc_05_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; __DriveLow @ "dc_06_Rate02*70/100"; }
        }
    }
    __Cell "dc_05_P13" N dc_05_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; __DriveLow @ "dc_06_Rate02*70/100"; }
        }
    }
    __Cell "dc_05_P13" P dc_05_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_06_Rate02*20/100"; __DriveLow @ "dc_06_Rate02*70/100"; }
        }
    }
    __Cell "dc_05_P13" L/H dc_05_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "dc_05_P13" X dc_05_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_05_P13" C dc_05_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_06_Rate02*80/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_dc_07_T_T2 {
    __Period "dc_07_Rate02";
    __Cell "dc_06_P01" 0/1 dc_06_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P01" D dc_06_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P02" 0/1 dc_06_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P02" D dc_06_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P03" 0/1 dc_06_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P03" D dc_06_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P04" 0/1 dc_06_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P04" D dc_06_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P05" 0/1 dc_06_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P05" D dc_06_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P06" 0/1 dc_06_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*5/100"; __DriveLow @ "dc_07_Rate02*9/100"; }
        }
    }
    __Cell "dc_06_P06" N dc_06_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*5/100"; __DriveLow @ "dc_07_Rate02*9/100"; }
        }
    }
    __Cell "dc_06_P06" P dc_06_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*5/100"; __DriveLow @ "dc_07_Rate02*9/100"; }
        }
    }
    __Cell "dc_06_P07" L/H dc_06_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P07" X dc_06_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P07" C dc_06_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P08" L/H dc_06_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P08" X dc_06_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P08" C dc_06_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P09" L/H dc_06_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P09" X dc_06_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P09" C dc_06_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P10" 0/1 dc_06_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P10" D dc_06_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P10" L/H dc_06_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P10" X dc_06_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P10" C dc_06_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P11" 0/1 dc_06_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P11" D dc_06_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P11" L/H dc_06_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P11" X dc_06_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P11" C dc_06_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P12" 0/1 dc_06_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P12" D dc_06_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate02*0/100"; @ "dc_07_Rate02*0/100"; }
        }
    }
    __Cell "dc_06_P12" L/H dc_06_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "dc_06_P12" X dc_06_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P12" C dc_06_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate02*90/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_membist_01_T_T2 {
    __Period "membist_01_Rate02";
    __Cell "membist_01_P01" 0/1 membist_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P01" D membist_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P02" 0/1 membist_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P02" D membist_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P03" 0/1 membist_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P03" D membist_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P04" 0/1 membist_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P04" D membist_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P05" 0/1 membist_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P05" D membist_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P06" 0/1 membist_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*60/100"; __DriveLow @ "membist_01_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P06" N membist_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*60/100"; __DriveLow @ "membist_01_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P06" P membist_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*60/100"; __DriveLow @ "membist_01_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P07" L/H/X membist_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P07" C membist_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P08" L/H/X membist_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P08" C membist_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P09" L/H/X membist_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P09" C membist_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P10" 0/1 membist_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P10" D membist_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P10" L/H/X membist_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P10" C membist_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P11" 0/1 membist_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P11" D membist_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P11" L/H/X membist_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P11" C membist_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P12" 0/1 membist_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P12" D membist_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*0/100"; @ "membist_01_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P12" L/H/X membist_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P12" C membist_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P13" 0/1 membist_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*60/100"; __DriveLow @ "membist_01_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P13" N membist_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*60/100"; __DriveLow @ "membist_01_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P13" P membist_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate02*60/100"; __DriveLow @ "membist_01_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P13" L/H/X membist_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P13" C membist_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate02*55/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_membist_02_T_T2 {
    __Cell "membist_01_P01" 0/1 membist_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P01" D membist_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P02" 0/1 membist_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P02" D membist_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P03" 0/1 membist_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P03" D membist_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P04" 0/1 membist_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P04" D membist_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P05" 0/1 membist_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P05" D membist_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P06" 0/1 membist_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*60/100"; __DriveLow @ "membist_02_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P06" N membist_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*60/100"; __DriveLow @ "membist_02_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P06" P membist_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*60/100"; __DriveLow @ "membist_02_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P07" L/H membist_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P07" X membist_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P07" C membist_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P08" L/H membist_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P08" X membist_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P08" C membist_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P09" L/H membist_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P09" X membist_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P09" C membist_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P10" 0/1 membist_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P10" D membist_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P10" L/H membist_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P10" X membist_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P10" C membist_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P11" 0/1 membist_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P11" D membist_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P11" L/H membist_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P11" X membist_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P11" C membist_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P12" 0/1 membist_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P12" D membist_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*0/100"; @ "membist_02_Rate02*0/100"; }
        }
    }
    __Cell "membist_01_P12" L/H membist_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P12" X membist_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P12" C membist_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P13" 0/1 membist_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*60/100"; __DriveLow @ "membist_02_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P13" N membist_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*60/100"; __DriveLow @ "membist_02_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P13" P membist_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate02*60/100"; __DriveLow @ "membist_02_Rate02*90/100"; }
        }
    }
    __Cell "membist_01_P13" L/H membist_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "membist_01_P13" X membist_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P13" C membist_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate02*55/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_scan_01_T_T2 {
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P01" D scan_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P02" D scan_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P03" D scan_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P04" D scan_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P05" D scan_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*39/50"; __DriveLow @ "scan_01_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*39/50"; __DriveLow @ "scan_01_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*39/50"; __DriveLow @ "scan_01_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P07" L/H scan_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P07" X scan_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P07" C scan_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P08" L/H scan_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P08" X scan_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P08" C scan_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P09" L/H scan_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P09" X scan_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P09" C scan_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P10" D scan_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P10" L/H scan_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P10" X scan_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P10" C scan_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P11" D scan_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P11" L/H scan_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P11" X scan_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P11" C scan_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P12" D scan_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*0/50"; @ "scan_01_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P12" L/H scan_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P12" X scan_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P12" C scan_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*39/50"; __DriveHigh @ "scan_01_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*39/50"; __DriveHigh @ "scan_01_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate02*39/50"; __DriveHigh @ "scan_01_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P13" L/H scan_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P13" X scan_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P13" C scan_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate02*38/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_scan_02_T_T2 {
    __Period "scan_02_Rate02";
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*39/50"; __DriveLow @ "scan_02_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*39/50"; __DriveLow @ "scan_02_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*39/50"; __DriveLow @ "scan_02_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P07" L/H/X scan_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P08" L/H/X scan_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P09" L/H/X scan_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P10" L/H/X scan_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P11" L/H/X scan_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*0/50"; }
        }
    }
    __Cell "scan_01_P12" L/H/X scan_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate02*38/50"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*39/50"; __DriveHigh @ "scan_02_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*39/50"; __DriveHigh @ "scan_02_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate02*39/50"; __DriveHigh @ "scan_02_Rate02*49/50"; }
        }
    }
    __Cell "scan_01_P13" L/H/X scan_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate02*38/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_scan_03_T_T2 {
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P01" D scan_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P02" D scan_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P03" D scan_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P04" D scan_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P05" D scan_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*239/300"; __DriveLow @ "scan_03_Rate02*249/300"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*239/300"; __DriveLow @ "scan_03_Rate02*249/300"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*239/300"; __DriveLow @ "scan_03_Rate02*249/300"; }
        }
    }
    __Cell "scan_01_P07" L/H scan_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P07" X scan_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P07" C scan_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P08" L/H scan_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P08" X scan_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P08" C scan_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P09" L/H scan_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P09" X scan_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P09" C scan_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P10" D scan_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P10" L/H scan_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P10" X scan_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P10" C scan_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P11" D scan_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P11" L/H scan_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P11" X scan_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P11" C scan_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P12" D scan_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*0/300"; @ "scan_03_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P12" L/H scan_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P12" X scan_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P12" C scan_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*239/300"; __DriveHigh @ "scan_03_Rate02*249/300"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*239/300"; __DriveHigh @ "scan_03_Rate02*249/300"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate02*239/300"; __DriveHigh @ "scan_03_Rate02*249/300"; }
        }
    }
    __Cell "scan_01_P13" L/H scan_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "scan_01_P13" X scan_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P13" C scan_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate02*238/300"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_scan_04_T_T2 {
    __Period "scan_04_Rate02";
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*238/300"; __DriveLow @ "scan_04_Rate02*248/300"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*238/300"; __DriveLow @ "scan_04_Rate02*248/300"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*238/300"; __DriveLow @ "scan_04_Rate02*248/300"; }
        }
    }
    __Cell "scan_01_P07" L/H/X scan_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate02*235/300"; }
        }
    }
    __Cell "scan_01_P08" L/H/X scan_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate02*235/300"; }
        }
    }
    __Cell "scan_01_P09" L/H/X scan_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate02*235/300"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P10" L/H/X scan_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate02*235/300"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P11" L/H/X scan_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate02*235/300"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*0/300"; }
        }
    }
    __Cell "scan_01_P12" L/H/X scan_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate02*235/300"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*238/300"; __DriveHigh @ "scan_04_Rate02*248/300"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*238/300"; __DriveHigh @ "scan_04_Rate02*248/300"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate02*238/300"; __DriveHigh @ "scan_04_Rate02*248/300"; }
        }
    }
    __Cell "scan_01_P13" L/H/X scan_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate02*235/300"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_01_T_T2 {
    __Period "usrfnc_01_Rate02";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*20/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*20/10000"; @ "usrfnc_01_Rate02*20/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*15/10000"; @ "usrfnc_01_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*0/10000"; @ "usrfnc_01_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*5/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*5/10000"; @ "usrfnc_01_Rate02*5/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*10/10000"; @ "usrfnc_01_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*10/10000"; @ "usrfnc_01_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate02*15/10000"; @ "usrfnc_01_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate02*35/10000"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_02_T_T2 {
    __Period "usrfnc_02_Rate02";
    __Cell "usrfnc_02_P01" 0/1 usrfnc_02_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P01" D usrfnc_02_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P02" 0/1 usrfnc_02_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P02" D usrfnc_02_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P03" 0/1 usrfnc_02_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P03" D usrfnc_02_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P04" 0/1 usrfnc_02_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P04" D usrfnc_02_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P05" 0/1 usrfnc_02_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P05" D usrfnc_02_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P06" L/H usrfnc_02_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P06" X usrfnc_02_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P06" C usrfnc_02_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P07" L/H usrfnc_02_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P07" X usrfnc_02_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P07" C usrfnc_02_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P08" L/H usrfnc_02_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P08" X usrfnc_02_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P08" C usrfnc_02_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P09" 0/1 usrfnc_02_P09_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P09" D usrfnc_02_P09_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P09" L/H usrfnc_02_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P09" X usrfnc_02_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P09" C usrfnc_02_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P10" 0/1 usrfnc_02_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P10" D usrfnc_02_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P10" L/H usrfnc_02_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P10" X usrfnc_02_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P10" C usrfnc_02_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P11" 0/1 usrfnc_02_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P11" D usrfnc_02_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_02_Rate02*0/10000"; @ "usrfnc_02_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_02_P11" L/H usrfnc_02_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_02_P11" X usrfnc_02_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_02_P11" C usrfnc_02_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_02_Rate02*40/10000"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
    __Cell "VOUT" X VOUT {
        __Data 2;
        __Drive {
            __EntryState __DriveOff;
            __Waveform { @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_03_T_T2 {
    __Period "usrfnc_03_Rate02";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*20/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*20/10000"; @ "usrfnc_03_Rate02*20/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*15/10000"; @ "usrfnc_03_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*0/10000"; @ "usrfnc_03_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*5/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*5/10000"; @ "usrfnc_03_Rate02*5/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*10/10000"; @ "usrfnc_03_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*10/10000"; @ "usrfnc_03_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate02*15/10000"; @ "usrfnc_03_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate02*35/10000"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_04_T_T2 {
    __Period "usrfnc_04_Rate02";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*20/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*20/10000"; @ "usrfnc_04_Rate02*20/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*15/10000"; @ "usrfnc_04_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*0/10000"; @ "usrfnc_04_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*5/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*5/10000"; @ "usrfnc_04_Rate02*5/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*10/10000"; @ "usrfnc_04_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*10/10000"; @ "usrfnc_04_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate02*15/10000"; @ "usrfnc_04_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate02*35/10000"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_dc_07_T_T3 {
    __Period "dc_07_Rate03";
    __Cell "dc_06_P01" 0/1 dc_06_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P01" D dc_06_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P02" 0/1 dc_06_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P02" D dc_06_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P03" 0/1 dc_06_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P03" D dc_06_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P04" 0/1 dc_06_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P04" D dc_06_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P05" 0/1 dc_06_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P05" D dc_06_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P06" 0/1 dc_06_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*5/100"; __DriveLow @ "dc_07_Rate03*15/100"; }
        }
    }
    __Cell "dc_06_P06" N dc_06_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*5/100"; __DriveLow @ "dc_07_Rate03*15/100"; }
        }
    }
    __Cell "dc_06_P06" P dc_06_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*5/100"; __DriveLow @ "dc_07_Rate03*15/100"; }
        }
    }
    __Cell "dc_06_P07" L/H dc_06_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P07" X dc_06_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P07" C dc_06_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P08" L/H dc_06_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P08" X dc_06_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P08" C dc_06_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P09" L/H dc_06_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P09" X dc_06_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P09" C dc_06_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P10" 0/1 dc_06_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P10" D dc_06_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P10" L/H dc_06_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P10" X dc_06_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P10" C dc_06_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P11" 0/1 dc_06_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P11" D dc_06_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P11" L/H dc_06_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P11" X dc_06_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P11" C dc_06_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P12" 0/1 dc_06_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P12" D dc_06_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate03*0/100"; @ "dc_07_Rate03*0/100"; }
        }
    }
    __Cell "dc_06_P12" L/H dc_06_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "dc_06_P12" X dc_06_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P12" C dc_06_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate03*90/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_membist_01_T_T3 {
    __Period "membist_01_Rate03";
    __Cell "membist_01_P01" 0/1 membist_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P01" D membist_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P02" 0/1 membist_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P02" D membist_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P03" 0/1 membist_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P03" D membist_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P04" 0/1 membist_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P04" D membist_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P05" 0/1 membist_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P05" D membist_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P06" 0/1 membist_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*60/100"; __DriveLow @ "membist_01_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P06" N membist_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*60/100"; __DriveLow @ "membist_01_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P06" P membist_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*60/100"; __DriveLow @ "membist_01_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P07" L/H/X membist_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P07" C membist_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P08" L/H/X membist_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P08" C membist_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P09" L/H/X membist_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P09" C membist_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P10" 0/1 membist_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P10" D membist_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P10" L/H/X membist_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P10" C membist_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P11" 0/1 membist_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P11" D membist_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P11" L/H/X membist_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P11" C membist_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P12" 0/1 membist_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P12" D membist_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*0/100"; @ "membist_01_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P12" L/H/X membist_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P12" C membist_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P13" 0/1 membist_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*60/100"; __DriveLow @ "membist_01_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P13" N membist_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*60/100"; __DriveLow @ "membist_01_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P13" P membist_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_01_Rate03*60/100"; __DriveLow @ "membist_01_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P13" L/H/X membist_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P13" C membist_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_01_Rate03*55/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_membist_02_T_T3 {
    __Cell "membist_01_P01" 0/1 membist_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P01" D membist_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P02" 0/1 membist_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P02" D membist_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P03" 0/1 membist_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P03" D membist_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P04" 0/1 membist_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P04" D membist_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P05" 0/1 membist_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P05" D membist_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P06" 0/1 membist_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*60/100"; __DriveLow @ "membist_02_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P06" N membist_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*60/100"; __DriveLow @ "membist_02_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P06" P membist_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*60/100"; __DriveLow @ "membist_02_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P07" L/H membist_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P07" X membist_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P07" C membist_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P08" L/H membist_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P08" X membist_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P08" C membist_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P09" L/H membist_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P09" X membist_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P09" C membist_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P10" 0/1 membist_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P10" D membist_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P10" L/H membist_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P10" X membist_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P10" C membist_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P11" 0/1 membist_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P11" D membist_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P11" L/H membist_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P11" X membist_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P11" C membist_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P12" 0/1 membist_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P12" D membist_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*0/100"; @ "membist_02_Rate03*0/100"; }
        }
    }
    __Cell "membist_01_P12" L/H membist_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P12" X membist_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P12" C membist_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P13" 0/1 membist_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*60/100"; __DriveLow @ "membist_02_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P13" N membist_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*60/100"; __DriveLow @ "membist_02_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P13" P membist_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate03*60/100"; __DriveLow @ "membist_02_Rate03*90/100"; }
        }
    }
    __Cell "membist_01_P13" L/H membist_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "membist_01_P13" X membist_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P13" C membist_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate03*55/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_scan_01_T_T3 {
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P01" D scan_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P02" D scan_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P03" D scan_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P04" D scan_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P05" D scan_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*39/100"; __DriveLow @ "scan_01_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*39/100"; __DriveLow @ "scan_01_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*39/100"; __DriveLow @ "scan_01_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P07" L/H scan_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P07" X scan_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P07" C scan_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P08" L/H scan_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P08" X scan_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P08" C scan_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P09" L/H scan_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P09" X scan_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P09" C scan_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P10" D scan_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P10" L/H scan_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P10" X scan_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P10" C scan_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P11" D scan_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P11" L/H scan_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P11" X scan_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P11" C scan_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P12" D scan_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*0/100"; @ "scan_01_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P12" L/H scan_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P12" X scan_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P12" C scan_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*39/100"; __DriveHigh @ "scan_01_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*39/100"; __DriveHigh @ "scan_01_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_01_Rate03*39/100"; __DriveHigh @ "scan_01_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P13" L/H scan_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P13" X scan_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P13" C scan_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_01_Rate03*38/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_scan_02_T_T3 {
    __Period "scan_02_Rate03";
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*39/100"; __DriveLow @ "scan_02_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*39/100"; __DriveLow @ "scan_02_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*39/100"; __DriveLow @ "scan_02_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P07" L/H/X scan_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P08" L/H/X scan_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P09" L/H/X scan_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P10" L/H/X scan_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P11" L/H/X scan_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P12" L/H/X scan_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*39/100"; __DriveHigh @ "scan_02_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*39/100"; __DriveHigh @ "scan_02_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_02_Rate03*39/100"; __DriveHigh @ "scan_02_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P13" L/H/X scan_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_02_Rate03*38/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_scan_03_T_T3 {
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P01" D scan_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P02" D scan_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P03" D scan_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P04" D scan_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P05" D scan_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*39/100"; __DriveLow @ "scan_03_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*39/100"; __DriveLow @ "scan_03_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*39/100"; __DriveLow @ "scan_03_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P07" L/H scan_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P07" X scan_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P07" C scan_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P08" L/H scan_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P08" X scan_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P08" C scan_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P09" L/H scan_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P09" X scan_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P09" C scan_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P10" D scan_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P10" L/H scan_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P10" X scan_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P10" C scan_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P11" D scan_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P11" L/H scan_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P11" X scan_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P11" C scan_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P12" D scan_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*0/100"; @ "scan_03_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P12" L/H scan_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P12" X scan_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P12" C scan_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*39/100"; __DriveHigh @ "scan_03_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*39/100"; __DriveHigh @ "scan_03_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_03_Rate03*39/100"; __DriveHigh @ "scan_03_Rate03*49/100"; }
        }
    }
    __Cell "scan_01_P13" L/H scan_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P13" X scan_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "scan_01_P13" C scan_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_03_Rate03*38/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_scan_04_T_T3 {
    __Period "scan_04_Rate03";
    __Cell "scan_01_P01" 0/1 scan_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P02" 0/1 scan_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P03" 0/1 scan_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P04" 0/1 scan_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P05" 0/1 scan_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P06" 0/1 scan_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*39/100"; __DriveLow @ "scan_04_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P06" N scan_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*39/100"; __DriveLow @ "scan_04_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P06" P scan_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*39/100"; __DriveLow @ "scan_04_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P07" L/H/X scan_01_P07_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P08" L/H/X scan_01_P08_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P09" L/H/X scan_01_P09_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P10" 0/1 scan_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P10" L/H/X scan_01_P10_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P11" 0/1 scan_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P11" L/H/X scan_01_P11_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P12" 0/1 scan_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*0/100"; }
        }
    }
    __Cell "scan_01_P12" L/H/X scan_01_P12_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate03*38/100"; }
        }
    }
    __Cell "scan_01_P13" 0/1 scan_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*39/100"; __DriveHigh @ "scan_04_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P13" N scan_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*39/100"; __DriveHigh @ "scan_04_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P13" P scan_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "scan_04_Rate03*39/100"; __DriveHigh @ "scan_04_Rate03*89/100"; }
        }
    }
    __Cell "scan_01_P13" L/H/X scan_01_P13_LH {
        __Data 0/1/2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "scan_04_Rate03*38/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_01_T_T3 {
    __Period "usrfnc_01_Rate03";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*20/50"; @ "usrfnc_01_Rate03*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*15/50"; @ "usrfnc_01_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*0/50"; @ "usrfnc_01_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*5/50"; @ "usrfnc_01_Rate03*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*10/50"; @ "usrfnc_01_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*10/50"; @ "usrfnc_01_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate03*15/50"; @ "usrfnc_01_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate03*35/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_03_T_T3 {
    __Period "usrfnc_03_Rate03";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*20/50"; @ "usrfnc_03_Rate03*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*15/50"; @ "usrfnc_03_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*0/50"; @ "usrfnc_03_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*5/50"; @ "usrfnc_03_Rate03*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*10/50"; @ "usrfnc_03_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*10/50"; @ "usrfnc_03_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*40/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_03_Rate03*15/50"; @ "usrfnc_03_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_03_Rate03*35/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_04_T_T3 {
    __Period "usrfnc_04_Rate03";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*20/50"; @ "usrfnc_04_Rate03*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*15/50"; @ "usrfnc_04_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*30/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*30/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*0/50"; @ "usrfnc_04_Rate03*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*5/50"; @ "usrfnc_04_Rate03*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*10/50"; @ "usrfnc_04_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*30/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*30/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*10/50"; @ "usrfnc_04_Rate03*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate03*15/50"; @ "usrfnc_04_Rate03*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate03*45/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_dc_07_T_T4 {
    __Period "dc_07_Rate04";
    __Cell "dc_06_P01" 0/1 dc_06_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P01" D dc_06_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P02" 0/1 dc_06_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P02" D dc_06_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P03" 0/1 dc_06_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P03" D dc_06_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P04" 0/1 dc_06_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P04" D dc_06_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P05" 0/1 dc_06_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P05" D dc_06_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P06" 0/1 dc_06_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*5/100"; __DriveLow @ "dc_07_Rate04*9/100"; }
        }
    }
    __Cell "dc_06_P06" N dc_06_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*5/100"; __DriveLow @ "dc_07_Rate04*9/100"; }
        }
    }
    __Cell "dc_06_P06" P dc_06_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*5/100"; __DriveLow @ "dc_07_Rate04*9/100"; }
        }
    }
    __Cell "dc_06_P07" L/H dc_06_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P07" X dc_06_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P07" C dc_06_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P08" L/H dc_06_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P08" X dc_06_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P08" C dc_06_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P09" L/H dc_06_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P09" X dc_06_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P09" C dc_06_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P10" 0/1 dc_06_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P10" D dc_06_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P10" L/H dc_06_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P10" X dc_06_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P10" C dc_06_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P11" 0/1 dc_06_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P11" D dc_06_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P11" L/H dc_06_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P11" X dc_06_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P11" C dc_06_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P12" 0/1 dc_06_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P12" D dc_06_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate04*0/100"; @ "dc_07_Rate04*0/100"; }
        }
    }
    __Cell "dc_06_P12" L/H dc_06_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "dc_06_P12" X dc_06_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P12" C dc_06_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate04*90/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
    __Cell "VOUT" X VOUT {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_membist_02_T_T4 {
    __Cell "membist_01_P01" 0/1 membist_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P01" D membist_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P02" 0/1 membist_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P02" D membist_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P03" 0/1 membist_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P03" D membist_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P04" 0/1 membist_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P04" D membist_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P05" 0/1 membist_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P05" D membist_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P06" 0/1 membist_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*60/10000"; __DriveLow @ "membist_02_Rate04*90/10000"; }
        }
    }
    __Cell "membist_01_P06" N membist_01_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*60/10000"; __DriveLow @ "membist_02_Rate04*90/10000"; }
        }
    }
    __Cell "membist_01_P06" P membist_01_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*60/10000"; __DriveLow @ "membist_02_Rate04*90/10000"; }
        }
    }
    __Cell "membist_01_P07" L/H membist_01_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P07" X membist_01_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P07" C membist_01_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P08" L/H membist_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P08" X membist_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P08" C membist_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P09" L/H membist_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P09" X membist_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P09" C membist_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P10" 0/1 membist_01_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P10" D membist_01_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P10" L/H membist_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P10" X membist_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P10" C membist_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P11" 0/1 membist_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P11" D membist_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P11" L/H membist_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P11" X membist_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P11" C membist_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P12" 0/1 membist_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P12" D membist_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*0/10000"; @ "membist_02_Rate04*0/10000"; }
        }
    }
    __Cell "membist_01_P12" L/H membist_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P12" X membist_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P12" C membist_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P13" 0/1 membist_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*60/10000"; __DriveLow @ "membist_02_Rate04*90/10000"; }
        }
    }
    __Cell "membist_01_P13" N membist_01_P13_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*60/10000"; __DriveLow @ "membist_02_Rate04*90/10000"; }
        }
    }
    __Cell "membist_01_P13" P membist_01_P13_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "membist_02_Rate04*60/10000"; __DriveLow @ "membist_02_Rate04*90/10000"; }
        }
    }
    __Cell "membist_01_P13" L/H membist_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "membist_01_P13" X membist_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "membist_01_P13" C membist_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "membist_02_Rate04*55/10000"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_01_T_T4 {
    __Period "usrfnc_01_Rate04";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*20/50"; @ "usrfnc_01_Rate04*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*15/50"; @ "usrfnc_01_Rate04*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*0/50"; @ "usrfnc_01_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*5/50"; @ "usrfnc_01_Rate04*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*10/50"; @ "usrfnc_01_Rate04*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*10/50"; @ "usrfnc_01_Rate04*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_01_Rate04*15/50"; @ "usrfnc_01_Rate04*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_01_Rate04*35/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_04_T_T4 {
    __Period "usrfnc_04_Rate04";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*20/50"; @ "usrfnc_04_Rate04*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*15/50"; @ "usrfnc_04_Rate04*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*25/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*0/50"; @ "usrfnc_04_Rate04*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*5/50"; @ "usrfnc_04_Rate04*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*10/50"; @ "usrfnc_04_Rate04*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*10/50"; @ "usrfnc_04_Rate04*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*40/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate04*15/50"; @ "usrfnc_04_Rate04*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*35/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate04*35/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_dc_07_T_T5 {
    __Period "dc_07_Rate05";
    __Cell "dc_06_P01" 0/1 dc_06_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P01" D dc_06_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P02" 0/1 dc_06_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P02" D dc_06_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P03" 0/1 dc_06_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P03" D dc_06_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P04" 0/1 dc_06_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P04" D dc_06_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P05" 0/1 dc_06_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P05" D dc_06_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P06" 0/1 dc_06_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*5/100"; __DriveLow @ "dc_07_Rate05*35/100"; }
        }
    }
    __Cell "dc_06_P06" N dc_06_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*5/100"; __DriveLow @ "dc_07_Rate05*35/100"; }
        }
    }
    __Cell "dc_06_P06" P dc_06_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*5/100"; __DriveLow @ "dc_07_Rate05*35/100"; }
        }
    }
    __Cell "dc_06_P07" L/H dc_06_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P07" X dc_06_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P07" C dc_06_P07_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P08" L/H dc_06_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P08" X dc_06_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P08" C dc_06_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P09" L/H dc_06_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P09" X dc_06_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P09" C dc_06_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P10" 0/1 dc_06_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P10" D dc_06_P10_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P10" L/H dc_06_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P10" X dc_06_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P10" C dc_06_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P11" 0/1 dc_06_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P11" D dc_06_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P11" L/H dc_06_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P11" X dc_06_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P11" C dc_06_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P12" 0/1 dc_06_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P12" D dc_06_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "dc_07_Rate05*0/100"; @ "dc_07_Rate05*0/100"; }
        }
    }
    __Cell "dc_06_P12" L/H dc_06_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "dc_06_P12" X dc_06_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_06_P12" C dc_06_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_07_Rate05*90/100"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
    __Cell "VOUT" X VOUT {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_usrfnc_04_T_T5 {
    __Period "usrfnc_04_Rate05";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*20/50"; @ "usrfnc_04_Rate05*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*15/50"; @ "usrfnc_04_Rate05*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*25/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*35/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*25/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*25/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*0/50"; @ "usrfnc_04_Rate05*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*35/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*5/50"; @ "usrfnc_04_Rate05*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*40/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*10/50"; @ "usrfnc_04_Rate05*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*30/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*30/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*10/50"; @ "usrfnc_04_Rate05*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*40/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_04_Rate05*15/50"; @ "usrfnc_04_Rate05*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*35/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_04_Rate05*35/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
    }
}
__WaveformTable tmg_dc_05_T_T1 {
    __Period "dc_05_Rate01";
    __Cell "dc_04_P01" 0/1 dc_04_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P01" X dc_04_P01_01_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P02" 0/1 dc_04_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P02" X dc_04_P02_01_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P03" 0/1 dc_04_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P03" X dc_04_P03_01_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P04" 0/1 dc_04_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P04" X dc_04_P04_01_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P05" 0/1 dc_04_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P05" X dc_04_P05_01_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P06" 0/1 dc_04_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*10/50"; __DriveLow @ "dc_05_Rate01*30/50"; }
        }
    }
    __Cell "dc_04_P06" X dc_04_P06_01_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*10/50"; __DriveLow @ "dc_05_Rate01*30/50"; }
        }
    }
    __Cell "dc_04_P06" N dc_04_P06_N {
        __Data 6;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*10/50"; __DriveLow @ "dc_05_Rate01*30/50"; }
        }
    }
    __Cell "dc_04_P06" P dc_04_P06_P {
        __Data 7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*10/50"; __DriveLow @ "dc_05_Rate01*30/50"; }
        }
    }
    __Cell "dc_04_P07" L/H dc_04_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate01*49/50"; }
        }
    }
    __Cell "dc_04_P07" X dc_04_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P08" L/H dc_04_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate01*49/50"; }
        }
    }
    __Cell "dc_04_P08" X dc_04_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P09" L/H dc_04_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate01*49/50"; }
        }
    }
    __Cell "dc_04_P09" X dc_04_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P10" 0/1 dc_04_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P10" L/H dc_04_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate01*49/50"; }
        }
    }
    __Cell "dc_04_P10" X dc_04_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P11" 0/1 dc_04_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P11" L/H dc_04_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate01*49/50"; }
        }
    }
    __Cell "dc_04_P11" X dc_04_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P12" 0/1 dc_04_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate01*0/50"; }
        }
    }
    __Cell "dc_04_P12" L/H dc_04_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate01*49/50"; }
        }
    }
    __Cell "dc_04_P12" X dc_04_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "0ns"; }
        }
    }
}


__WaveformTable tmg_dc_05_T_T2 {
    __Period "dc_05_Rate02*1.2+4us";
    __Cell "dc_04_P01" 0/1 dc_04_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P01" X dc_04_P01_01X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P02" 0/1 dc_04_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P02" X dc_04_P02_01X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P03" 0/1 dc_04_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P03" X dc_04_P03_01X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P04" 0/1 dc_04_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P04" X dc_04_P04_01X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P05" 0/1 dc_04_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P05" X dc_04_P05_01X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P06" 0/1 dc_04_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P06" X dc_04_P06_01X {
        __Data 2;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P07" L/H dc_04_P07_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate02*100/5000"; }
        }
    }
    __Cell "dc_04_P07" X dc_04_P07_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P08" L/H dc_04_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate02*100/5000"; }
        }
    }
    __Cell "dc_04_P08" X dc_04_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P09" L/H dc_04_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate02*100/5000"; }
        }
    }
    __Cell "dc_04_P09" X dc_04_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P10" 0/1 dc_04_P10_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P10" L/H dc_04_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate02*100/5000"; }
        }
    }
    __Cell "dc_04_P10" X dc_04_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P11" 0/1 dc_04_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P11" L/H dc_04_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate02*100/5000"; }
        }
    }
    __Cell "dc_04_P11" X dc_04_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "dc_04_P12" 0/1 dc_04_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "dc_05_Rate02*0/5000"; }
        }
    }
    __Cell "dc_04_P12" L/H dc_04_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "dc_05_Rate02*100/5000"; }
        }
    }
    __Cell "dc_04_P12" X dc_04_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC_TRIGGER_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "0ns"; }
        }
    }
}



__WaveformTable tmg_usrfnc_05_T_T1 {
    __Period "usrfnc_05_Rate01";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*20/50"; @ "usrfnc_05_Rate01*20/50"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*15/50"; @ "usrfnc_05_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*25/50"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*0/50"; @ "usrfnc_05_Rate01*0/50"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*5/50"; @ "usrfnc_05_Rate01*5/50"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*10/50"; @ "usrfnc_05_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*10/50"; @ "usrfnc_05_Rate01*10/50"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*40/50"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate01*15/50"; @ "usrfnc_05_Rate01*15/50"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*35/50"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate01*35/50"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
}


__WaveformTable tmg_usrfnc_05_T_T2 {
    __Period "usrfnc_05_Rate02";
    __Cell "usrfnc_01_P01" 0/1 usrfnc_01_P01_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P01" D usrfnc_01_P01_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P02" 0/1 usrfnc_01_P02_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P02" D usrfnc_01_P02_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P03" 0/1 usrfnc_01_P03_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P03" D usrfnc_01_P03_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P04" 0/1 usrfnc_01_P04_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P04" D usrfnc_01_P04_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P05" 0/1 usrfnc_01_P05_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P05" D usrfnc_01_P05_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" 0/1 usrfnc_01_P06_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*20/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" D usrfnc_01_P06_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*20/10000"; @ "usrfnc_05_Rate02*20/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" L/H usrfnc_01_P06_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P06" X usrfnc_01_P06_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P06" C usrfnc_01_P06_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P07" 0/1 usrfnc_01_P07_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P07" D usrfnc_01_P07_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*15/10000"; @ "usrfnc_05_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P08" L/H usrfnc_01_P08_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P08" X usrfnc_01_P08_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P08" C usrfnc_01_P08_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P09" L/H usrfnc_01_P09_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P09" X usrfnc_01_P09_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P09" C usrfnc_01_P09_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P10" L/H usrfnc_01_P10_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P10" X usrfnc_01_P10_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P10" C usrfnc_01_P10_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" 0/1 usrfnc_01_P11_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" D usrfnc_01_P11_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" L/H usrfnc_01_P11_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P11" X usrfnc_01_P11_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P11" C usrfnc_01_P11_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*25/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" 0/1 usrfnc_01_P12_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" D usrfnc_01_P12_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*0/10000"; @ "usrfnc_05_Rate02*0/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" L/H usrfnc_01_P12_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P12" X usrfnc_01_P12_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P12" C usrfnc_01_P12_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" 0/1 usrfnc_01_P13_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*5/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" D usrfnc_01_P13_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*5/10000"; @ "usrfnc_05_Rate02*5/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" L/H usrfnc_01_P13_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P13" X usrfnc_01_P13_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P13" C usrfnc_01_P13_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" 0/1 usrfnc_01_P14_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" D usrfnc_01_P14_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*10/10000"; @ "usrfnc_05_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" L/H usrfnc_01_P14_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P14" X usrfnc_01_P14_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P14" C usrfnc_01_P14_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" 0/1 usrfnc_01_P15_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" D usrfnc_01_P15_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*10/10000"; @ "usrfnc_05_Rate02*10/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" L/H usrfnc_01_P15_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P15" X usrfnc_01_P15_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P15" C usrfnc_01_P15_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*40/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" 0/1 usrfnc_01_P16_01 {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" D usrfnc_01_P16_D {
        __Data 6 __Serial;
        __Drive {
            __Waveform { __DriveData @ "usrfnc_05_Rate02*15/10000"; @ "usrfnc_05_Rate02*15/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" L/H usrfnc_01_P16_LH {
        __Data 0/1;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*35/10000"; }
        }
    }
    __Cell "usrfnc_01_P16" X usrfnc_01_P16_X {
        __Data 2;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
    __Cell "usrfnc_01_P16" C usrfnc_01_P16_C {
        __Data 3 __Serial;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { __CompareData @ "usrfnc_05_Rate02*35/10000"; }
        }
    }
    __Cell "SYNC_TRIGGER" 0/1 SYNC {
        __Data 6/7;
        __Drive {
            __Waveform { __DriveOff @ "0ns"; }
        }
        __Compare {
            __Waveform { }
        }
    }
}
