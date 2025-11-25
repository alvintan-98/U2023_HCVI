Unison:SyntaxRevision2023.1;

__WaveformTable WaveformTableEverythingIsSameInOther_AB {
    __Comment = "A WaveformTable object comment in AB";
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_MPFormats = __Expression { __String = "P04 + P05"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_MPMap = __Expression { __String = "P04 + P05"; __Type = PIN; }
    __T0 = __Expression { __String = "100ns"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "50nS"; __Type = ANY_REAL; }
    __C1 = __Expression { __String = "75nS"; __Type = ANY_REAL; }
    __C2 = __Expression { __String = "25nS"; __Type = ANY_REAL; }
    __Row WTR0 {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "P00 + P01 + P02 + P03"; __Type = PIN; }
        __Drive {
            __EventNames { Entry, D1, D2 }
            __Events {
                __UnknownPrevious,
                __DriveOn = __Expression { __String = "10ns"; __Type = s; },
                __DriveData = __Expression { __String = "20ns"; __Type = s; }
            }
        }
        __Compare {
            __EventNames { Entry, C1, C2 }
            __Events {
                __UnknownPrevious,
                __DriveOff = __Expression { __String = "10nS"; __Type = s; },
                __CompareData = __Expression { __String = "80nS"; __Type = s; }
            }
        }
        __SubRow WTR0_0 {
            __Pins = __Expression { __String = "P00"; __Type = PIN; }
            __Drive {
                __Events {
                    __UnknownPrevious,
                    __DriveOn = __Expression { __String = "30nS"; __Type = s; },
                    __DriveData = __Expression { __String = "40nS"; __Type = s; }
                }
            }
            __Compare {
                __Events {
                    __UnknownPrevious,
                    __DriveOff = __Expression { __String = "30nS"; __Type = s; },
                    __CompareData = __Expression { __String = "90nS"; __Type = s; }
                }
            }
        }
    }
    __Row WTR1 {
        __Alias = c, C;
        __Pins = __Expression { __String = "P00 + P01 + P02 + P03"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive RZ {
            __Expression { __String = "0nS"; __Type = s; },
            __Expression { __String = "50ns"; __Type = s; }
        }
        __SubRow WTR1_0 {
            __Pins = __Expression { __String = "P00"; __Type = PIN; }
            __Drive RZ {
                __Expression { __String = "10nS"; __Type = s; },
                __Expression { __String = "50ns"; __Type = s; }
            }
        }
    }
    __Row WTR2 {
        __Alias = 6, 7, 8, 9, M;
        __Pins = __Expression { __String = "P08 + P09"; __Type = PIN; }
        __IOType = IOBidirect;
        __Compare Edge2 {
            ,
            __Expression { __String = "15ns"; __Type = s; },
            __Expression { __String = "30ns"; __Type = s; }
        }
        __SubRow WTR2_0 {
            __Pins = __Expression { __String = "P09"; __Type = PIN; }
            __Compare Edge2 {
                __Expression { __String = "0ns"; __Type = s; },
                ,
                __Expression { __String = "30ns"; __Type = s; }
            }
        }
    }
    __Row WTR3 {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "P08"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive RZ {
            ,
            __Expression { __String = "44nS"; __Type = s; }
        }
    }
    __Row WTR4 {
        __Alias = 2, 3;
        __Pins = __Expression { __String = "P08"; __Type = PIN; }
        __IOType = IOUnidirect;
        __Drive Low {
        }
    }
}
__WaveformTable InheritedStuff {
    __FormatSet LTXC_Formats;
    __FormatSet LTXC_MPFormats = __Expression { __String = "P04 + P05"; __Type = PIN; }
    __AliasMap LTXC_DigMap;
    __AliasMap LTXC_MPMap = __Expression { __String = "P04 + P05"; __Type = PIN; }
    __T0 = __Expression { __String = "110ns"; __Type = ANY_REAL; }
    __C0 = __Expression { __String = "50ns"; __Type = ANY_REAL; }
    __C1 = __Expression { __String = "50ns"; __Type = ANY_REAL; }
    __C2 = __Expression { __String = "50ns"; __Type = ANY_REAL; }
    __C3 = __Expression { __String = "50ns"; __Type = ANY_REAL; }
    __Inherit WaveformTableEverythingIsSameInOther_AB.WTR0;
}

__FormatSet Copy_LTXC_Formats {
    __Format NRZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData }
    }
    __Format RZ_changed {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveLow }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow }
    }
    __Format RO {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveHigh }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveHigh }
    }
    __Format Low {
        __Type = Drive;
        __NumData = 0;
        __EventNames              { Entry, On, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveLow }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveLow }
    }
    __Format High {
        __Type = Drive;
        __NumData = 0;
        __EventNames              { Entry, On, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveHigh }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveHigh }
    }
    __Format NRZC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveDataNot }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveDataNot }
    }
    __Format RZC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, , __DriveDataNot, __DriveLow }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveLow }
    }
    __Format ROC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, , __DriveDataNot, __DriveHigh }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveHigh }
    }
    __Format CLK {
        __Type = Drive;
        __NumData = 0;
        __EventNames              { Entry, On, High, Low }
        __IOVariation IOUnidirect { __DriveOn, , __DriveHigh, __DriveLow }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveLow }
    }
    __Format CLKC {
        __Type = Drive;
        __NumData = 0;
        __EventNames              { Entry, On, Low, High }
        __IOVariation IOUnidirect { __DriveOn, , __DriveLow, __DriveHigh }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveLow, __DriveHigh }
    }
    __Format CLK2 {
        __Type = Drive;
        __NumData = 0;
        __EventNames              { Entry, High, Low, High2, Low2 }
        __IOVariation IOUnidirect { __DriveOn, __DriveHigh, __DriveLow, __DriveHigh, __DriveLow }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveHigh, __DriveLow, __DriveHigh, __DriveLow }
    }
    __Format CLK2C {
        __Type = Drive;
        __NumData = 0;
        __EventNames              { Entry, Low, High, Low2, High2 }
        __IOVariation IOUnidirect { __DriveOn, __DriveLow, __DriveHigh, __DriveLow, __DriveHigh }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveLow, __DriveHigh, __DriveLow, __DriveHigh }
    }
    __Format MAN {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, , __DriveDataNot, __DriveData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData }
    }
    __Format MANC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveDataNot }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot }
    }
    __Format RC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveDataNot }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot }
    }
    __Format RCC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, , __DriveDataNot, __DriveData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData }
    }
    __Format PBC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Precede, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveDataNot, __DriveData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData }
    }
    __Format PBCC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Precede, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveDataNot }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot }
    }
    __Format PBO {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Precede, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveHigh, __DriveData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveData }
    }
    __Format PBOC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Precede, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveHigh, __DriveDataNot }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveDataNot }
    }
    __Format PBZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Precede, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveLow, __DriveData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveLow, __DriveData }
    }
    __Format PBZC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, On, Precede, Data }
        __IOVariation IOUnidirect { __DriveOn, , __DriveLow, __DriveDataNot }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveLow, __DriveDataNot }
    }
    __Format SBC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, Precede, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, __DriveDataNot, __DriveData, __DriveDataNot }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveDataNot }
    }
    __Format SBCC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, Precede, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, __DriveData, __DriveDataNot, __DriveData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveData, __DriveDataNot, __DriveData }
    }
    __Format SBO {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, Precede, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, __DriveHigh, __DriveData, __DriveHigh }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveHigh, __DriveData, __DriveHigh }
    }
    __Format SBOC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, Precede, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, __DriveHigh, __DriveDataNot, __DriveHigh }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveHigh, __DriveDataNot, __DriveHigh }
    }
    __Format SBZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, Precede, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, __DriveLow, __DriveData, __DriveLow }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveLow, __DriveData, __DriveLow }
    }
    __Format SBZC {
        __Type = Drive;
        __NumData = 1;
        __EventNames              { Entry, Precede, Data, Return }
        __IOVariation IOUnidirect { __DriveOn, __DriveLow, __DriveDataNot, __DriveLow }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveLow, __DriveDataNot, __DriveLow }
    }
    __Format Edge {
        __Type = Compare;
        __NumData = 1;
        __EventNames              { Entry, Off, Data }
        __IOVariation IOUnidirect { __DriveOff, , __CompareData }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareData }
    }
    __Format EdgeN {
        __Type = Compare;
        __NumData = 1;
        __EventNames              { Entry, Off, Data }
        __IOVariation IOUnidirect { __DriveOff, , __CompareDataNot }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareDataNot }
    }
    __Format Mask {
        __Type = Compare;
        __NumData = 0;
        __EventNames              { Entry, Off }
        __IOVariation IOUnidirect { __DriveOff,  }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff }
    }
    __Format EdgeFloat {
        __Type = Compare;
        __NumData = 0;
        __EventNames              { Entry, Off, Data }
        __IOVariation IOUnidirect { __DriveOff, , __CompareFloat }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareFloat }
    }
    __Format EdgeValid {
        __Type = Compare;
        __NumData = 0;
        __EventNames              { Entry, Off, Data }
        __IOVariation IOUnidirect { __DriveOff, , __CompareValid }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareValid }
    }
    __Format Window {
        __Type = Compare;
        __NumData = 1;
        __EventNames              { Entry, Off, Data, Return }
        __IOVariation IOUnidirect { __DriveOff, , __CompareOpenData, __CompareClose }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareOpenData, __CompareClose }
    }
    __Format WindowN {
        __Type = Compare;
        __NumData = 1;
        __EventNames              { Entry, Off, Data, Return }
        __IOVariation IOUnidirect { __DriveOff, , __CompareOpenLow, __CompareClose }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareOpenLow, __CompareClose }
    }
    __Format Window3N {
        __Type = Compare;
        __NumData = 1;
        __EventNames              { Entry, Off, Data, Return }
        __IOVariation IOUnidirect { __DriveOff, , __CompareOpenHigh, __CompareClose }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareOpenHigh, __CompareClose }
    }
    __Format Window4N {
        __Type = Compare;
        __NumData = 1;
        __EventNames              { Entry, Off, Data, Return }
        __IOVariation IOUnidirect { __DriveOff, , __CompareOpenFloat, __CompareClose }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareOpenFloat, __CompareClose }
    }
    __Format Window5N {
        __Type = Compare;
        __NumData = 1;
        __EventNames              { Entry, Off, Data, Return }
        __IOVariation IOUnidirect { __DriveOff, , __CompareOpenValid, __CompareClose }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareOpenValid, __CompareClose }
    }
    __Format EdgeLow {
        __Type = Compare;
        __NumData = 0;
        __EventNames              { Entry, Off, Data }
        __IOVariation IOUnidirect { __DriveOff, , __CompareLow }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareLow }
    }
    __Format EdgeHigh {
        __Type = Compare;
        __NumData = 0;
        __EventNames              { Entry, Off, Data }
        __IOVariation IOUnidirect { __DriveOff, , __CompareHigh }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareHigh }
    }
    __Format NRZ2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames              { Entry, On, Data, Data2 }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveData2 }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveData2 }
    }
    __Format NRZ2N {
        __Type = Drive;
        __NumData = 2;
        __EventNames              { Entry, On, Data, Data2 }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveData2Not }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveData2Not }
    }
    __Format RZ2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames              { Entry, Data, Return, Data2, Return2 }
        __IOVariation IOUnidirect { __DriveOn, __DriveData, __DriveLow, __DriveData2, __DriveLow }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveData, __DriveLow, __DriveData2, __DriveLow }
    }
    __Format RO2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames              { Entry, Data, Return, Data2, Return2 }
        __IOVariation IOUnidirect { __DriveOn, __DriveData, __DriveHigh, __DriveData2, __DriveHigh }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveData, __DriveHigh, __DriveData2, __DriveHigh }
    }
    __Format RC2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames              { Entry, Data, Return, Data2, Return2 }
        __IOVariation IOUnidirect { __DriveOn, __DriveData, __DriveDataNot, __DriveData2, __DriveData2Not }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveData, __DriveDataNot, __DriveData2, __DriveData2Not }
    }
    __Format PBC2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames              { Entry, Precede, Data, Precede2, Data2 }
        __IOVariation IOUnidirect { __DriveOn, __DriveDataNot, __DriveData, __DriveData2Not, __DriveData2 }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveData2Not, __DriveData2 }
    }
    __Format Edge2 {
        __Type = Compare;
        __NumData = 2;
        __EventNames              { Entry, Off, Data, Data2 }
        __IOVariation IOUnidirect { __DriveOff, , __CompareData, __CompareData2 }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareData, __CompareData2 }
    }
    __Format Edge2N {
        __Type = Compare;
        __NumData = 2;
        __EventNames              { Entry, Off, Data, Data2 }
        __IOVariation IOUnidirect { __DriveOff, , __CompareData, __CompareData2Not }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareData, __CompareData2Not }
    }
    __Format Window2 {
        __Type = Compare;
        __NumData = 2;
        __EventNames              { Entry, Off, Data, Return, Data2, Return2 }
        __IOVariation IOUnidirect { __DriveOff, , __CompareOpenData, __CompareClose, __CompareOpenData2, __CompareClose }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareOpenData, __CompareClose, __CompareOpenData2, __CompareClose }
    }
    __Format NRZ3 {
        __Type = Drive;
        __NumData = 3;
        __EventNames              { Entry, On, Data, Data2, Data3 }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveData2, __DriveData3 }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveData2, __DriveData3 }
    }
    __Format NRZ3N {
        __Type = Drive;
        __NumData = 3;
        __EventNames              { Entry, On, Data, Data2, Data3 }
        __IOVariation IOUnidirect { __DriveOn, , __DriveData, __DriveData2, __DriveData3Not }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOn, __DriveData, __DriveData2, __DriveData3Not }
    }
    __Format Edge3 {
        __Type = Compare;
        __NumData = 3;
        __EventNames              { Entry, Off, Data, Data2, Data3 }
        __IOVariation IOUnidirect { __DriveOff, , __CompareData, __CompareData2, __CompareData3 }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareData, __CompareData2, __CompareData3 }
    }
    __Format Edge3N {
        __Type = Compare;
        __NumData = 3;
        __EventNames              { Entry, Off, Data, Data2, Data3 }
        __IOVariation IOUnidirect { __DriveOff, , __CompareData, __CompareData2, __CompareData3Not }
        __IOVariation IOBidirect  { __UnknownPrevious, __DriveOff, __CompareData, __CompareData2, __CompareData3Not }
    }
}
