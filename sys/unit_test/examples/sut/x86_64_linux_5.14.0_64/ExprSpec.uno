Unison:U1.0:S3.5; /* 5.7 */
__Spec expr_spec {
    __Category Cat {
        Param0.Min = "1V";
        Param1.Min = "Param0 * 2";
        Param2.Min = "5 * Param1";
        Arr1.Min = "SimpleArray(10,10)";
        Arr2.Min = "SimpleArray(10,10)";
        Var1.Min = "2";
        Arr3.Min = "Array(Arr1,Arr2)";
        Arr4.Min = "SimpleArray(10,10V)";
        Arr5.Min = "SimpleArray(10,1V)";
        Arr6.Min = "Array(Arr4,Arr5)";
    }
    __ParamGlobals {
            Param0 { __Type = V; }
            Param1 { __Type = V; }
            Param2 { __Type = V; }
            Arr1 { __Type = SCALAR[INTEGER]; }
            Arr2 { __Type = SCALAR[INTEGER]; }
            Var1 { __Type = SCALAR; }
            Arr3 { __Type = SCALAR[INTEGER][INTEGER]; }
            Arr4 { __Type = V[INTEGER]; }
            Arr5 { __Type = V[INTEGER]; }
            Arr6 { __Type = V[INTEGER][INTEGER]; }
    }
}
__Mask expr_mask {
    Param0 = Min;
    Param1 = Min;
    Param2 = Min;
    Arr1 = Min;
    Arr2 = Min;
    Var1 = Min;
    Arr3 = Min;
    Arr4 = Min;
    Arr5 = Min;
    Arr6 = Min;
}
__AdapterBoard myadapter {
	__Pin { __Name = AD1; __XCoord = (0,0); __Shape = 0; __PinType = input; 
		__Connection[0] { __Instrument { "DPIN96" }; __SlotChannel[1] = Slot0.DP_1; }
	}
}
__PinType input {
    __Type = DigitalPin;
    __Direction = Input;
    __Mux = __False;
}
__OperatorVariable Myopvar1 {
    __Comment = "";
    __Expression = __Expression { __String = "'hello'"; }
    __UserMode = Production;
}
__OperatorVariable MyopvarArr {
    __Comment = "";
    __Expression = __Expression { __String = "Array(1,2,3,4,5)"; }
    __UserMode = Production;
}
