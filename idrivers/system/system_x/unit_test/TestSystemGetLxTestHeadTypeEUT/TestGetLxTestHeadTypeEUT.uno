Unison:SyntaxRevision7.000000;

__PinType digital {
	__Type = DigitalPin;
}

__AdapterBoard AdapterBoard {
	__Pin { __Name = dig; __XCoord = (0,0); __Shape = 0; __PinType = digital; 
		__Connection[0] { __Instrument { "FX1,FXHV,FX2" }; __SlotChannel[1] = Slot16.DP_0; }
	}
}

__TestProg TestProg {
	__AdapterBoard = AdapterBoard;
}

