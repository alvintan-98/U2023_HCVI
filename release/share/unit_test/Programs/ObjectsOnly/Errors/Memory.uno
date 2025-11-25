Unison:SyntaxRevision1909.3;

__MemoryDescriptor MD1 {
    __Bus X {
        __BusType Address;
        __Pin P16, P17, P18, P19, P20, P21;
    }
    __Bus Y {
        __BusType Address;
        __BusType Address;
        __Pin P24, P25, P26, P27, P28;
        __Pin P24, P25, P26, P27, P28;
    }
    __Bus Q {
        __BusType Output;
        __Pin P00, P01, P02, P03, P04, P05, P06, P07, P08, P09, P10, P11, P12, P13, P14, P15;
    }
    __DUTLatency = __Expression { __String = "0"; __Type = INTEGER; }
    __DUTLatency = __Expression { __String = "0"; __Type = INTEGER; }
    __TotalFails = __Expression { __String = "1024"; __Type = INTEGER; }
    __TotalFails = __Expression { __String = "1024"; __Type = INTEGER; }
    __XYLookup {
        __Row 1 {
            __XAxis = __Expression { __String = "#*20+32"; __Mode = Output; }
            __XAxis = __Expression { __String = "#*20+32"; __Mode = Output; }
            __YAxis = __Expression { __String = "#*40+32"; __Mode = Output; }
            __YAxis = __Expression { __String = "#*40+32"; __Mode = Output; }
            __ZAxis = __Expression { __String = "#*60+32"; __Mode = Output; }
            __ZAxis = __Expression { __String = "#*60+32"; __Mode = Output; }
            __DAAxis = __Expression { __String = "#*80+32"; __Mode = Output; }
            __DAAxis = __Expression { __String = "#*80+32"; __Mode = Output; }
        }
    }
    __DefaultView = __Logical;
    __DataAddress {
        __NumberAddress = 4;
        __Bit 0 = Q0;
        __Bit 0 = Q0;
        __Bit 1 = Q0;
        __Bit 2 = Q2;
        __Bit 3 = Q3;
        __Bit 4 = Q4;
        __Bit 5 = Q5;
        __Bit 6 = Q6;
        __Bit 7 = Q7;
        __Bit 8 = Q8;
        __Bit 9 = Q9;
        __Bit 10 = Q10;
        __Bit 11 = Q11;
        __Bit 12 = Q12;
        __Bit 13 = Q13;
        __Bit 14 = Q14;
        __Bit 15 = Q15;
    }
    __DataAddress {
        __NumberAddress = 4;
        __Bit 0 = Q0;
        __Bit 0 = Q0;
        __Bit 1 = Q0;
        __Bit 2 = Q2;
        __Bit 3 = Q3;
        __Bit 4 = Q4;
        __Bit 5 = Q5;
        __Bit 6 = Q6;
        __Bit 7 = Q7;
        __Bit 8 = Q8;
        __Bit 9 = Q9;
        __Bit 10 = Q10;
        __Bit 11 = Q11;
        __Bit 12 = Q12;
        __Bit 13 = Q13;
        __Bit 14 = Q14;
        __Bit 15 = Q15;
    }
    __AddressTransform {
        __Row {
            __NumberAddress = 8;
            __Bit 0 = X0;
            __Bit 0 = X0;
            __Bit 1 = X1;
            __Bit 2 = X2;
            __Bit 3 = X3;
            __Bit 4 = X4;
            __Bit 5 = X5;
            __Bit 6 = DA0;
            __Bit 7 = DA1;
        }
        __Column {
            __NumberAddress = 7;
            __Bit 0 = Y0;
            __Bit 1 = Y1;
            __Bit 2 = Y2;
            __Bit 3 = Y3;
            __Bit 4 = Y4;
            __Bit 5 = DA2;
            __Bit 6 = DA3;
            __Bit 6 = X0;
        }
    }
    __Sector {
        __Size = 128:128;
        __Size = 128:128;  
        __Origin = 128:0;
        __Origin = 128:0;
        __NumberRow = 8;
        __NumberRow = 8;
        __NumberColumn = 6;
        __NumberColumn = 6;
    }
    __Sector {
        __Size = 256:128;
        __Origin = 0:0;
        __NumberRow = 7;
        __NumberColumn = 8;
    }
    __RedundantCell {
        __Size = 8:128;
        __Size = 8:128;
        __Area = 0:0 , 256:256;
        __Area = 0:0 , 256:256;
        __Modulo = 8:128;
        __Modulo = 8:128;
        __Display = TopRow;
        __Display = TopRow;
    }
    __RedundantCell {
        __Size = 8:256;
        __Area = 0:0 , 256:256;
        __Modulo = 8:256;
        __Display = TopRow;
    }
}
__MemoryBitMap GBM1 {
    __NumberRow = 512;
    __NumberColumn = 128;
    __Global {
        __Destination = 0:0;
        __Flip = Complete;
        __Rotation = Right90;
    }
    __Global {
        __Destination = 128:0;
        __Flip = Complete;
    }
    __Global {
        __Destination = 256:0;
        __Flip = Complete;
    }
    __Global {
        __Destination = 384:0;
        __Rotation = Right90;
    }
}
