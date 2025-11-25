Unison:U1.0:S3.6; /* 5.7 */

__PinType null_pt {
    __Type = NullPin;
}
__PinType my_pt {
    __Type = DigitalPin;
    __Direction = Bidirect;
}
__AdapterBoard my_lb {
	//	Pin { Name = pin11; XCoord = (480,0); Shape = 16; PinType = my_pt;
	//        Connection[0] { TesterCh[1] = P11_HW11; TesterCh[2] = P11_HW14; }
	//    }
	//	Pin { Name = pin12; XCoord = (480,0); Shape = 16; PinType = my_pt;
	//        Connection[0] { TesterCh[1] = P12_HW12; TesterCh[2] = P12_HW13; }
	//    }
	__MaxSite = 2;
}
__PinGroup pin1
{
//        Group = Expr { String = "pin11+pin12"; }
}
__TestProg my_test {
    __ParamCheck = 1;
        __AdapterBoard = my_lb;
}
