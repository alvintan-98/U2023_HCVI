Unison:SyntaxRevision6.310000;

__FormatSet FormatSet_1 {
    __Format Low {
        __Type = Drive;
        __NumData = 0;
        __EventNames             { Entry, On, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveLow,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveLow, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveLow,  }
    }
    __Format High {
        __Type = Drive;
        __NumData = 0;
        __EventNames             { Entry, On, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveHigh,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveHigh,  }
    }
    __Format NRZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData,  }
    }
    __Format NRZC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveDataNot,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveDataNot,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveDataNot,  }
    }
    __Format RZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveLow, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveLow,  }
    }
    __Format RZC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveDataNot, __DriveLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveLow,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveLow, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveDataNot, __DriveLow,  }
    }
    __Format RO {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveHigh,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveHigh, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveHigh,  }
    }
    __Format ROC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveDataNot, __DriveHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveHigh,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveHigh, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveDataNot, __DriveHigh,  }
    }
    __Format CLK {
        __Type = Drive;
        __NumData = 0;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveHigh, __DriveLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveLow,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveLow, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveHigh, __DriveLow,  }
    }
    __Format CLKC {
        __Type = Drive;
        __NumData = 0;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveLow, __DriveHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveLow, __DriveHigh,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveLow, __DriveHigh, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveLow, __DriveHigh,  }
    }
    __Format CLK2 {
        __Type = Drive;
        __NumData = 0;
        __EventNames             { Entry, High, Low, High2, Low2, Off }
        __IOVariation IONone     { __DriveOn, __DriveHigh, __DriveLow, __DriveHigh, __DriveLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveHigh, __DriveLow, __DriveHigh, __DriveLow,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveHigh, __DriveLow, __DriveHigh, __DriveLow, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveHigh, __DriveLow, __DriveHigh, __DriveLow,  }
    }
    __Format CLK2C {
        __Type = Drive;
        __NumData = 0;
        __EventNames             { Entry, Low, High, Low2, High2, Off }
        __IOVariation IONone     { __DriveOn, __DriveLow, __DriveHigh, __DriveLow, __DriveHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveLow, __DriveHigh, __DriveLow, __DriveHigh,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveLow, __DriveHigh, __DriveLow, __DriveHigh, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveLow, __DriveHigh, __DriveLow, __DriveHigh,  }
    }
    __Format MAN {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveDataNot, __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveDataNot, __DriveData,  }
    }
    __Format MANC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveDataNot,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveDataNot,  }
    }
    __Format RC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveDataNot,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveDataNot,  }
    }
    __Format RCC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, , __DriveDataNot, __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveDataNot, __DriveData,  }
    }
    __Format PBC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Precede, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveDataNot, __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveDataNot, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveDataNot, __DriveData,  }
    }
    __Format PBCC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Precede, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveDataNot,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveDataNot, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveDataNot,  }
    }
    __Format PBO {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Precede, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveHigh, __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveHigh, __DriveData,  }
    }
    __Format PBOC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Precede, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveHigh, __DriveDataNot,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveDataNot,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveHigh, __DriveDataNot, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveHigh, __DriveDataNot,  }
    }
    __Format PBZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Precede, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveLow, __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveLow, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveLow, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveLow, __DriveData,  }
    }
    __Format PBZC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, On, Precede, Data, Off }
        __IOVariation IONone     { __DriveOn, , __DriveLow, __DriveDataNot,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveLow, __DriveDataNot,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveLow, __DriveDataNot, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveLow, __DriveDataNot,  }
    }
    __Format SBC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, Precede, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, __DriveDataNot, __DriveData, __DriveDataNot,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveDataNot,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveDataNot, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveDataNot, __DriveData, __DriveDataNot,  }
    }
    __Format SBCC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, Precede, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, __DriveData, __DriveDataNot, __DriveData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveData, __DriveDataNot, __DriveData,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveData, __DriveDataNot, __DriveData, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveData, __DriveDataNot, __DriveData,  }
    }
    __Format SBO {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, Precede, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, __DriveHigh, __DriveData, __DriveHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveHigh, __DriveData, __DriveHigh,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveHigh, __DriveData, __DriveHigh, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveHigh, __DriveData, __DriveHigh,  }
    }
    __Format SBOC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, Precede, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, __DriveHigh, __DriveDataNot, __DriveHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveHigh, __DriveDataNot, __DriveHigh,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveHigh, __DriveDataNot, __DriveHigh, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveHigh, __DriveDataNot, __DriveHigh,  }
    }
    __Format SBZ {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, Precede, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, __DriveLow, __DriveData, __DriveLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveLow, __DriveData, __DriveLow,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveLow, __DriveData, __DriveLow, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveLow, __DriveData, __DriveLow,  }
    }
    __Format SBZC {
        __Type = Drive;
        __NumData = 1;
        __EventNames             { Entry, Precede, Data, Return, Off }
        __IOVariation IONone     { __DriveOn, __DriveLow, __DriveDataNot, __DriveLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveLow, __DriveDataNot, __DriveLow,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveLow, __DriveDataNot, __DriveLow, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveLow, __DriveDataNot, __DriveLow,  }
    }
    __Format Mask {
        __Type = Compare;
        __NumData = 0;
        __EventNames             { Entry, Off, On }
        __IOVariation IONone     { __DriveOff, ,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff,  }
        __IOVariation IOInput    { __DriveOff, ,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __DriveOn }
    }
    __Format Edge {
        __Type = Compare;
        __NumData = 1;
        __EventNames             { Entry, Off, Data, On }
        __IOVariation IONone     { __DriveOff, , __CompareData,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareData,  }
        __IOVariation IOInput    { __DriveOff, , __CompareData,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __CompareData, __DriveOn }
    }
    __Format Window {
        __Type = Compare;
        __NumData = 1;
        __EventNames             { Entry, Off, Data, Return, On }
        __IOVariation IONone     { __DriveOff, , __CompareOpenData, __CompareClose,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareOpenData, __CompareClose,  }
        __IOVariation IOInput    { __DriveOff, , __CompareOpenData, __CompareClose,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __CompareOpenData, __CompareClose, __DriveOn }
    }
    __Format NRZ2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames             { Entry, On, Data, Data2, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveData2,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveData2,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveOn, __DriveData, __DriveData2, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveData2,  }
    }
    __Format RZ2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames             { Entry, Data, Return, Data2, Return2, Off }
        __IOVariation IONone     { __DriveOn, __DriveData, __DriveLow, __DriveData2, __DriveLow,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveData, __DriveLow, __DriveData2, __DriveLow,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveData, __DriveLow, __DriveData2, __DriveLow, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveData, __DriveLow, __DriveData2, __DriveLow,  }
    }
    __Format RO2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames             { Entry, Data, Return, Data2, Return2, Off }
        __IOVariation IONone     { __DriveOn, __DriveData, __DriveHigh, __DriveData2, __DriveHigh,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveData, __DriveHigh, __DriveData2, __DriveHigh,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveData, __DriveHigh, __DriveData2, __DriveHigh, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveData, __DriveHigh, __DriveData2, __DriveHigh,  }
    }
    __Format RC2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames             { Entry, Data, Return, Data2, Return2, Off }
        __IOVariation IONone     { __DriveOn, __DriveData, __DriveDataNot, __DriveData2, __DriveData2Not,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveData, __DriveDataNot, __DriveData2, __DriveData2Not,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveData, __DriveDataNot, __DriveData2, __DriveData2Not, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveData, __DriveDataNot, __DriveData2, __DriveData2Not,  }
    }
    __Format PBC2 {
        __Type = Drive;
        __NumData = 2;
        __EventNames             { Entry, Precede, Data, Precede2, Data2, Off }
        __IOVariation IONone     { __DriveOn, __DriveDataNot, __DriveData, __DriveData2Not, __DriveData2,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveData2Not, __DriveData2,  }
        __IOVariation IOInput    { __UnknownPrevious, __DriveDataNot, __DriveData, __DriveData2Not, __DriveData2, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, __DriveDataNot, __DriveData, __DriveData2Not, __DriveData2,  }
    }
    __Format Edge2 {
        __Type = Compare;
        __NumData = 2;
        __EventNames             { Entry, Off, Data, Data2, On }
        __IOVariation IONone     { __DriveOff, , __CompareData, __CompareData2,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareData, __CompareData2,  }
        __IOVariation IOInput    { __DriveOff, , __CompareData, __CompareData2,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __CompareData, __CompareData2, __DriveOn }
    }
    __Format Window2 {
        __Type = Compare;
        __NumData = 2;
        __EventNames             { Entry, Off, Data, Return, Data2, Return2, On }
        __IOVariation IONone     { __DriveOff, , __CompareOpenData, __CompareClose, __CompareOpenData2, __CompareClose,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareOpenData, __CompareClose, __CompareOpenData2, __CompareClose,  }
        __IOVariation IOInput    { __DriveOff, , __CompareOpenData, __CompareClose, __CompareOpenData2, __CompareClose,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __CompareOpenData, __CompareClose, __CompareOpenData2, __CompareClose, __DriveOn }
    }
    __Format NRZ3 {
        __Type = Drive;
        __NumData = 3;
        __EventNames             { Entry, On, Data, Data2, Data3, Off }
        __IOVariation IONone     { __DriveOn, , __DriveData, __DriveData2, __DriveData3,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOn, __DriveData, __DriveData2, __DriveData3,  }
        __IOVariation IOInput    { __UnknownPrevious, , __DriveData, __DriveData2, __DriveData3, __DriveOff }
        __IOVariation IOOutput   { __DriveOn, , __DriveData, __DriveData2, __DriveData3,  }
    }
    __Format Edge3 {
        __Type = Compare;
        __NumData = 3;
        __EventNames             { Entry, Off, Data, Data2, Data3, On }
        __IOVariation IONone     { __DriveOff, , __CompareData, __CompareData2, __CompareData3,  }
        __IOVariation IOBidirect { __UnknownPrevious, __DriveOff, __CompareData, __CompareData2, __CompareData3,  }
        __IOVariation IOInput    { __DriveOff, , __CompareData, __CompareData2, __CompareData3,  }
        __IOVariation IOOutput   { __UnknownPrevious, __DriveOff, __CompareData, __CompareData2, __CompareData3, __DriveOn }
    }
}
