Unison:U1.0:S4.1;
PinType null_pt {
    Type = NullPin;
}

PinType cpmu_pt {
    Type = Norm;
    Direction = Bidirect;
    Mode = NoTerm;
    Mux = False;
}

AdapterBoard my_lb {
    Pin { 
        Name = dig1_2; 
        XCoord = (480,0); 
        Shape = 16; 
        PinType = cpmu_pt;

        Connection[0] {
            TesterCh[1] = 1; 
            TesterCh[2] = 2; 
        }
    }
    Pin { 
        Name = dig3_4; 
        XCoord = (480,0); 
        Shape = 16; 
        PinType = cpmu_pt;

        Connection[0] {
            TesterCh[1] = 3; 
            TesterCh[2] = 4; 
        }
    }	
    MaxSite = 2;
}

PinGroup digPinGroup
{
    Group = Expr { String = "dig1_2+dig3_4"; }
}

TestProg my_test {
    ParamCheck = 1;
    AdapterBoard = my_lb;
}

