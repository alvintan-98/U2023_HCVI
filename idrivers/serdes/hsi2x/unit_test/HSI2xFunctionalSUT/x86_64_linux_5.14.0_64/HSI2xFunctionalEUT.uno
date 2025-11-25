Unison:U1.0:S3.6; 

__PinType null_pt {
    __Type = NullPin;
}
__PinType serdes_in_pt {
    __Type = SerDesPin;
    __Direction = Input;
}
__PinType serdes_out_pt {
    __Type = SerDesPin;
    __Direction = Output;
}
__PinType serdes_in_pt_err {
    __Type = SerDesPin;
    __Direction = Output;
}
__PinType serdes_out_pt_err {
    __Type = SerDesPin;
    __Direction = Input;
}
__PinType serdes_in_constraint_pt {
    __Type = SerDesPin;
    __Direction = Input;
    Min {
        Vswing = __Expression { __String = "0.0275V"; }
    }
    Max {
        Vswing = __Expression { __String = "0.95V"; }
    }
}
__PinType serdes_out_constraint_pt {
    __Type = SerDesPin;
    __Direction = Output;
    Min {
        Vod = __Expression { __String = "-0.45V"; }
    }
    Max {
        Vod = __Expression { __String = "0.48V"; }
    }
}
__PinType my_res_pt {
    __Type = ResourcePin;
}

__AdapterBoard my_lb_Empty {
}

__AdapterBoard my_lb {
	__Comment = "Standard DiagMainstreet for HSI2x";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_11_P; __SlotChannel[ 3] = @Slot0.TX_23_P;  
		__SlotChannel[ 4] = @Slot1.TX_1_P; __SlotChannel[ 5] = @Slot1.TX_11_P; __SlotChannel[ 6] = @Slot1.TX_23_P;  
		__SlotChannel[ 7] = @Slot2.TX_1_P; __SlotChannel[ 8] = @Slot2.TX_11_P; __SlotChannel[ 9] = @Slot2.TX_23_P;  } 
    }                                                                                                                      
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_11_N; __SlotChannel[ 3] = @Slot0.TX_23_N;  
		__SlotChannel[ 4] = @Slot1.TX_1_N; __SlotChannel[ 5] = @Slot1.TX_11_N; __SlotChannel[ 6] = @Slot1.TX_23_N;  
		__SlotChannel[ 7] = @Slot2.TX_1_N; __SlotChannel[ 8] = @Slot2.TX_11_N; __SlotChannel[ 9] = @Slot2.TX_23_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_11_P; __SlotChannel[ 3] = @Slot0.RX_23_P;  
		__SlotChannel[ 4] = @Slot1.RX_1_P; __SlotChannel[ 5] = @Slot1.RX_11_P; __SlotChannel[ 6] = @Slot1.RX_23_P;  
		__SlotChannel[ 7] = @Slot2.RX_1_P; __SlotChannel[ 8] = @Slot2.RX_11_P; __SlotChannel[ 9] = @Slot2.RX_23_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_11_N; __SlotChannel[ 3] = @Slot0.RX_23_N;  
		__SlotChannel[ 4] = @Slot1.RX_1_N; __SlotChannel[ 5] = @Slot1.RX_11_N; __SlotChannel[ 6] = @Slot1.RX_23_N;  
		__SlotChannel[ 7] = @Slot2.RX_1_N; __SlotChannel[ 8] = @Slot2.RX_11_N; __SlotChannel[ 9] = @Slot2.RX_23_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_24_P;  
		__SlotChannel[ 4] = @Slot1.TX_2_P; __SlotChannel[ 5] = @Slot1.TX_12_P; __SlotChannel[ 6] = @Slot1.TX_24_P;  
		__SlotChannel[ 7] = @Slot2.TX_2_P; __SlotChannel[ 8] = @Slot2.TX_12_P; __SlotChannel[ 9] = @Slot2.TX_24_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_24_N;  
		__SlotChannel[ 4] = @Slot1.TX_2_N; __SlotChannel[ 5] = @Slot1.TX_12_N; __SlotChannel[ 6] = @Slot1.TX_24_N;  
		__SlotChannel[ 7] = @Slot2.TX_2_N; __SlotChannel[ 8] = @Slot2.TX_12_N; __SlotChannel[ 9] = @Slot2.TX_24_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_2_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_24_P;  
		__SlotChannel[ 4] = @Slot1.RX_2_P; __SlotChannel[ 5] = @Slot1.RX_12_P; __SlotChannel[ 6] = @Slot1.RX_24_P;  
		__SlotChannel[ 7] = @Slot2.RX_2_P; __SlotChannel[ 8] = @Slot2.RX_12_P; __SlotChannel[ 9] = @Slot2.RX_24_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_2_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_24_N;  
		__SlotChannel[ 4] = @Slot1.RX_2_N; __SlotChannel[ 5] = @Slot1.RX_12_N; __SlotChannel[ 6] = @Slot1.RX_24_N;  
		__SlotChannel[ 7] = @Slot2.RX_2_N; __SlotChannel[ 8] = @Slot2.RX_12_N; __SlotChannel[ 9] = @Slot2.RX_24_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_14_P; __SlotChannel[ 3] = @Slot0.TX_25_P;  
		__SlotChannel[ 4] = @Slot1.TX_3_P; __SlotChannel[ 5] = @Slot1.TX_14_P; __SlotChannel[ 6] = @Slot1.TX_25_P;  
		__SlotChannel[ 7] = @Slot2.TX_3_P; __SlotChannel[ 8] = @Slot2.TX_14_P; __SlotChannel[ 9] = @Slot2.TX_25_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_14_N; __SlotChannel[ 3] = @Slot0.TX_25_N;  
		__SlotChannel[ 4] = @Slot1.TX_3_N; __SlotChannel[ 5] = @Slot1.TX_14_N; __SlotChannel[ 6] = @Slot1.TX_25_N;  
		__SlotChannel[ 7] = @Slot2.TX_3_N; __SlotChannel[ 8] = @Slot2.TX_14_N; __SlotChannel[ 9] = @Slot2.TX_25_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_3_P; __SlotChannel[ 2] = @Slot0.RX_14_P; __SlotChannel[ 3] = @Slot0.RX_25_P;  
		__SlotChannel[ 4] = @Slot1.RX_3_P; __SlotChannel[ 5] = @Slot1.RX_14_P; __SlotChannel[ 6] = @Slot1.RX_25_P;  
		__SlotChannel[ 7] = @Slot2.RX_3_P; __SlotChannel[ 8] = @Slot2.RX_14_P; __SlotChannel[ 9] = @Slot2.RX_25_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_3_N; __SlotChannel[ 2] = @Slot0.RX_14_N; __SlotChannel[ 3] = @Slot0.RX_25_N;  
		__SlotChannel[ 4] = @Slot1.RX_3_N; __SlotChannel[ 5] = @Slot1.RX_14_N; __SlotChannel[ 6] = @Slot1.RX_25_N;  
		__SlotChannel[ 7] = @Slot2.RX_3_N; __SlotChannel[ 8] = @Slot2.RX_14_N; __SlotChannel[ 9] = @Slot2.RX_25_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_15_P; __SlotChannel[ 3] = @Slot0.TX_26_P;  
		__SlotChannel[ 4] = @Slot1.TX_6_P; __SlotChannel[ 5] = @Slot1.TX_15_P; __SlotChannel[ 6] = @Slot1.TX_26_P;  
		__SlotChannel[ 7] = @Slot2.TX_6_P; __SlotChannel[ 8] = @Slot2.TX_15_P; __SlotChannel[ 9] = @Slot2.TX_26_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_15_N; __SlotChannel[ 3] = @Slot0.TX_26_N;  
		__SlotChannel[ 4] = @Slot1.TX_6_N; __SlotChannel[ 5] = @Slot1.TX_15_N; __SlotChannel[ 6] = @Slot1.TX_26_N;  
		__SlotChannel[ 7] = @Slot2.TX_6_N; __SlotChannel[ 8] = @Slot2.TX_15_N; __SlotChannel[ 9] = @Slot2.TX_26_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_15_P; __SlotChannel[ 3] = @Slot0.RX_26_P;  
		__SlotChannel[ 4] = @Slot1.RX_6_P; __SlotChannel[ 5] = @Slot1.RX_15_P; __SlotChannel[ 6] = @Slot1.RX_26_P;  
		__SlotChannel[ 7] = @Slot2.RX_6_P; __SlotChannel[ 8] = @Slot2.RX_15_P; __SlotChannel[ 9] = @Slot2.RX_26_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_15_N; __SlotChannel[ 3] = @Slot0.RX_26_N;  
		__SlotChannel[ 4] = @Slot1.RX_6_N; __SlotChannel[ 5] = @Slot1.RX_15_N; __SlotChannel[ 6] = @Slot1.RX_26_N;  
		__SlotChannel[ 7] = @Slot2.RX_6_N; __SlotChannel[ 8] = @Slot2.RX_15_N; __SlotChannel[ 9] = @Slot2.RX_26_N;  }
    }

    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_17_P; __SlotChannel[ 3] = @Slot0.TX_27_P;  
		__SlotChannel[ 4] = @Slot1.TX_7_P; __SlotChannel[ 5] = @Slot1.TX_17_P; __SlotChannel[ 6] = @Slot1.TX_27_P;  
		__SlotChannel[ 7] = @Slot2.TX_7_P; __SlotChannel[ 8] = @Slot2.TX_17_P; __SlotChannel[ 9] = @Slot2.TX_27_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_17_N; __SlotChannel[ 3] = @Slot0.TX_27_N;  
		__SlotChannel[ 4] = @Slot1.TX_7_N; __SlotChannel[ 5] = @Slot1.TX_17_N; __SlotChannel[ 6] = @Slot1.TX_27_N;  
		__SlotChannel[ 7] = @Slot2.TX_7_N; __SlotChannel[ 8] = @Slot2.TX_17_N; __SlotChannel[ 9] = @Slot2.TX_27_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_7_P; __SlotChannel[ 2] = @Slot0.RX_17_P; __SlotChannel[ 3] = @Slot0.RX_27_P;  
		__SlotChannel[ 4] = @Slot1.RX_7_P; __SlotChannel[ 5] = @Slot1.RX_17_P; __SlotChannel[ 6] = @Slot1.RX_27_P;  
		__SlotChannel[ 7] = @Slot2.RX_7_P; __SlotChannel[ 8] = @Slot2.RX_17_P; __SlotChannel[ 9] = @Slot2.RX_27_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_7_N; __SlotChannel[ 2] = @Slot0.RX_17_N; __SlotChannel[ 3] = @Slot0.RX_27_N;  
		__SlotChannel[ 4] = @Slot1.RX_7_N; __SlotChannel[ 5] = @Slot1.RX_17_N; __SlotChannel[ 6] = @Slot1.RX_27_N;  
		__SlotChannel[ 7] = @Slot2.RX_7_N; __SlotChannel[ 8] = @Slot2.RX_17_N; __SlotChannel[ 9] = @Slot2.RX_27_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_18_P; __SlotChannel[ 3] = @Slot0.TX_28_P;  
		__SlotChannel[ 4] = @Slot1.TX_8_P; __SlotChannel[ 5] = @Slot1.TX_18_P; __SlotChannel[ 6] = @Slot1.TX_28_P;  
		__SlotChannel[ 7] = @Slot2.TX_8_P; __SlotChannel[ 8] = @Slot2.TX_18_P; __SlotChannel[ 9] = @Slot2.TX_28_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_18_N; __SlotChannel[ 3] = @Slot0.TX_28_N;  
		__SlotChannel[ 4] = @Slot1.TX_8_N; __SlotChannel[ 5] = @Slot1.TX_18_N; __SlotChannel[ 6] = @Slot1.TX_28_N;  
		__SlotChannel[ 7] = @Slot2.TX_8_N; __SlotChannel[ 8] = @Slot2.TX_18_N; __SlotChannel[ 9] = @Slot2.TX_28_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_8_P; __SlotChannel[ 2] = @Slot0.RX_18_P; __SlotChannel[ 3] = @Slot0.RX_28_P;  
		__SlotChannel[ 4] = @Slot1.RX_8_P; __SlotChannel[ 5] = @Slot1.RX_18_P; __SlotChannel[ 6] = @Slot1.RX_28_P;  
		__SlotChannel[ 7] = @Slot2.RX_8_P; __SlotChannel[ 8] = @Slot2.RX_18_P; __SlotChannel[ 9] = @Slot2.RX_28_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_8_N; __SlotChannel[ 2] = @Slot0.RX_18_N; __SlotChannel[ 3] = @Slot0.RX_28_N;  
		__SlotChannel[ 4] = @Slot1.RX_8_N; __SlotChannel[ 5] = @Slot1.RX_18_N; __SlotChannel[ 6] = @Slot1.RX_28_N;  
		__SlotChannel[ 7] = @Slot2.RX_8_N; __SlotChannel[ 8] = @Slot2.RX_18_N; __SlotChannel[ 9] = @Slot2.RX_28_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_9_P; __SlotChannel[ 2] = @Slot0.TX_20_P; __SlotChannel[ 3] = @Slot0.TX_29_P;  
		__SlotChannel[ 4] = @Slot1.TX_9_P; __SlotChannel[ 5] = @Slot1.TX_20_P; __SlotChannel[ 6] = @Slot1.TX_29_P;  
		__SlotChannel[ 7] = @Slot2.TX_9_P; __SlotChannel[ 8] = @Slot2.TX_20_P; __SlotChannel[ 9] = @Slot2.TX_29_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_9_N; __SlotChannel[ 2] = @Slot0.TX_20_N; __SlotChannel[ 3] = @Slot0.TX_29_N;  
		__SlotChannel[ 4] = @Slot1.TX_9_N; __SlotChannel[ 5] = @Slot1.TX_20_N; __SlotChannel[ 6] = @Slot1.TX_29_N;  
		__SlotChannel[ 7] = @Slot2.TX_9_N; __SlotChannel[ 8] = @Slot2.TX_20_N; __SlotChannel[ 9] = @Slot2.TX_29_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_9_P; __SlotChannel[ 2] = @Slot0.RX_20_P; __SlotChannel[ 3] = @Slot0.RX_29_P;  
		__SlotChannel[ 4] = @Slot1.RX_9_P; __SlotChannel[ 5] = @Slot1.RX_20_P; __SlotChannel[ 6] = @Slot1.RX_29_P;  
		__SlotChannel[ 7] = @Slot2.RX_9_P; __SlotChannel[ 8] = @Slot2.RX_20_P; __SlotChannel[ 9] = @Slot2.RX_29_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_9_N; __SlotChannel[ 2] = @Slot0.RX_20_N; __SlotChannel[ 3] = @Slot0.RX_29_N;  
		__SlotChannel[ 4] = @Slot1.RX_9_N; __SlotChannel[ 5] = @Slot1.RX_20_N; __SlotChannel[ 6] = @Slot1.RX_29_N;  
		__SlotChannel[ 7] = @Slot2.RX_9_N; __SlotChannel[ 8] = @Slot2.RX_20_N; __SlotChannel[ 9] = @Slot2.RX_29_N;  }
    }                                                                                                                      
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_10_P; __SlotChannel[ 2] = @Slot0.TX_21_P; __SlotChannel[ 3] = @Slot0.TX_31_P; 
		__SlotChannel[ 4] = @Slot1.TX_10_P; __SlotChannel[ 5] = @Slot1.TX_21_P; __SlotChannel[ 6] = @Slot1.TX_31_P; 
		__SlotChannel[ 7] = @Slot2.TX_10_P; __SlotChannel[ 8] = @Slot2.TX_21_P; __SlotChannel[ 9] = @Slot2.TX_31_P; }
    }                                                                                                                       
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_10_N; __SlotChannel[ 2] = @Slot0.TX_21_N; __SlotChannel[ 3] = @Slot0.TX_31_N; 
		__SlotChannel[ 4] = @Slot1.TX_10_N; __SlotChannel[ 5] = @Slot1.TX_21_N; __SlotChannel[ 6] = @Slot1.TX_31_N; 
		__SlotChannel[ 7] = @Slot2.TX_10_N; __SlotChannel[ 8] = @Slot2.TX_21_N; __SlotChannel[ 9] = @Slot2.TX_31_N; }
    }                                                                                                                       
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_10_P; __SlotChannel[ 2] = @Slot0.RX_21_P; __SlotChannel[ 3] = @Slot0.RX_31_P; 
		__SlotChannel[ 4] = @Slot1.RX_10_P; __SlotChannel[ 5] = @Slot1.RX_21_P; __SlotChannel[ 6] = @Slot1.RX_31_P; 
		__SlotChannel[ 7] = @Slot2.RX_10_P; __SlotChannel[ 8] = @Slot2.RX_21_P; __SlotChannel[ 9] = @Slot2.RX_31_P; }
    }                                                                                                                       
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_10_N; __SlotChannel[ 2] = @Slot0.RX_21_N; __SlotChannel[ 3] = @Slot0.RX_31_N; 
		__SlotChannel[ 4] = @Slot1.RX_10_N; __SlotChannel[ 5] = @Slot1.RX_21_N; __SlotChannel[ 6] = @Slot1.RX_31_N; 
		__SlotChannel[ 7] = @Slot2.RX_10_N; __SlotChannel[ 8] = @Slot2.RX_21_N; __SlotChannel[ 9] = @Slot2.RX_31_N; }
    }                                                                                                                       
                                                                                                                            
    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;                                       
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1;     }
    }                                                                                                                       
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt;                                         
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1;          }
    }                                                                                                                       
                                                                                                                            
    __MaxSite = 9;                                                                                                          
	__SyncToConfig = __True;                                                                                            
}                                                                                                                           

__AdapterBoard  CalFileErrorLB {                                                                                                     
	__Comment = "Slot 17 cal file is missing CMCPHY cal block. Slot 19 cal file is missing CM cal block.";
    __Pin { __Name = errCPhy; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };	
                __SlotChannel[ 1] = Slot3.TX_7_P; __SlotChannel[ 2] = Slot3.TX_17_P; __SlotChannel[ 3] = Slot3.TX_27_P;  
		__SlotChannel[ 4] = Slot4.TX_7_P; __SlotChannel[ 5] = Slot4.TX_17_P; __SlotChannel[ 6] = Slot4.TX_27_P;  
		__SlotChannel[ 7] = Slot17.TX_7_P; __SlotChannel[ 8] = Slot17.TX_17_P; __SlotChannel[ 9] = Slot17.TX_27_P;  }                                                                         
    }                                                                                                                       
    __Pin { __Name = errDiff; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = Slot3.TX_8_P; __SlotChannel[ 2] = Slot3.TX_18_P; __SlotChannel[ 3] = Slot3.TX_28_P;  
		__SlotChannel[ 4] = Slot4.TX_8_P; __SlotChannel[ 5] = Slot4.TX_18_P; __SlotChannel[ 6] = Slot4.TX_28_P;  
		__SlotChannel[ 7] = Slot19.TX_8_P; __SlotChannel[ 8] = Slot19.TX_18_P; __SlotChannel[ 9] = Slot19.TX_28_P;  }
    }                                                                                                                       
    __MaxSite = 9;                                                                                                          
	__SyncToConfig = __True;                                                                                            
}  
                                                                                                                            
__AdapterBoard my_lb2 {                                                                                                     
	__Comment = "Same configuration as my_lb; however, utilized different channel assignments. It is used in the timing  test to validate different data rates on different ports (Port1 is on slot 0/1, Port2 is on slot 2/3)";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_2_P; __SlotChannel[ 3] = @Slot0.TX_3_P;    
		__SlotChannel[ 4] = @Slot0.TX_5_P; __SlotChannel[ 5] = @Slot0.TX_6_P; __SlotChannel[ 6] = @Slot0.TX_7_P;    
		__SlotChannel[ 7] = @Slot1.TX_1_P; __SlotChannel[ 8] = @Slot1.TX_2_P; __SlotChannel[ 9] = @Slot1.TX_3_P;    }
    }                                                                                                                       
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_9_N; __SlotChannel[ 3] = @Slot0.TX_17_N;   
		__SlotChannel[ 4] = @Slot1.TX_1_N; __SlotChannel[ 5] = @Slot1.TX_9_N; __SlotChannel[ 6] = @Slot1.TX_17_N;   
		__SlotChannel[ 7] = @Slot2.TX_1_N; __SlotChannel[ 8] = @Slot2.TX_9_N; __SlotChannel[ 9] = @Slot2.TX_17_N;    }
    }                                                                                                                       
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_11_P; __SlotChannel[ 3] = @Slot0.RX_23_P;   
		__SlotChannel[ 4] = @Slot1.RX_1_P; __SlotChannel[ 5] = @Slot1.RX_11_P; __SlotChannel[ 6] = @Slot1.RX_23_P;   
		__SlotChannel[ 7] = @Slot2.RX_1_P; __SlotChannel[ 8] = @Slot2.RX_11_P; __SlotChannel[ 9] = @Slot2.RX_23_P;   }
    }                                                                                                                       
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_11_N; __SlotChannel[ 3] = @Slot0.RX_23_N;   
		__SlotChannel[ 4] = @Slot1.RX_1_N; __SlotChannel[ 5] = @Slot1.RX_11_N; __SlotChannel[ 6] = @Slot1.RX_23_N;   
		__SlotChannel[ 7] = @Slot2.RX_1_N; __SlotChannel[ 8] = @Slot2.RX_11_N; __SlotChannel[ 9] = @Slot2.RX_23_N;   }
    }                                                                                                                       
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_10_P; __SlotChannel[ 3] = @Slot0.TX_18_P;   
		__SlotChannel[ 4] = @Slot1.TX_2_P; __SlotChannel[ 5] = @Slot1.TX_10_P; __SlotChannel[ 6] = @Slot1.TX_18_P;   
		__SlotChannel[ 7] = @Slot2.TX_2_P; __SlotChannel[ 8] = @Slot2.TX_10_P; __SlotChannel[ 9] = @Slot2.TX_18_P;   }
    }                                                                                                                       
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_10_N; __SlotChannel[ 3] = @Slot0.TX_18_N;   
		__SlotChannel[ 4] = @Slot1.TX_2_N; __SlotChannel[ 5] = @Slot1.TX_10_N; __SlotChannel[ 6] = @Slot1.TX_18_N;   
		__SlotChannel[ 7] = @Slot2.TX_2_N; __SlotChannel[ 8] = @Slot2.TX_10_N; __SlotChannel[ 9] = @Slot2.TX_18_N;   }
    }                                                                                                                       
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_2_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_24_P;   
		__SlotChannel[ 4] = @Slot1.RX_2_P; __SlotChannel[ 5] = @Slot1.RX_12_P; __SlotChannel[ 6] = @Slot1.RX_24_P;   
		__SlotChannel[ 7] = @Slot2.RX_2_P; __SlotChannel[ 8] = @Slot2.RX_12_P; __SlotChannel[ 9] = @Slot2.RX_24_P;   }
    }                                                                                                                       
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_2_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_24_N;   
		__SlotChannel[ 4] = @Slot1.RX_2_N; __SlotChannel[ 5] = @Slot1.RX_12_N; __SlotChannel[ 6] = @Slot1.RX_24_N;   
		__SlotChannel[ 7] = @Slot2.RX_2_N; __SlotChannel[ 8] = @Slot2.RX_12_N; __SlotChannel[ 9] = @Slot2.RX_24_N;   }
    }                                                                                                                       
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_11_P; __SlotChannel[ 3] = @Slot0.TX_19_P;   
		__SlotChannel[ 4] = @Slot1.TX_3_P; __SlotChannel[ 5] = @Slot1.TX_11_P; __SlotChannel[ 6] = @Slot1.TX_19_P;   
		__SlotChannel[ 7] = @Slot2.TX_3_P; __SlotChannel[ 8] = @Slot2.TX_11_P; __SlotChannel[ 9] = @Slot2.TX_19_P;   }
    }                                                                                                                       
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;                                      
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_11_N; __SlotChannel[ 3] = @Slot0.TX_19_N;   
		__SlotChannel[ 4] = @Slot1.TX_3_N; __SlotChannel[ 5] = @Slot1.TX_11_N; __SlotChannel[ 6] = @Slot1.TX_19_N;  
		__SlotChannel[ 7] = @Slot2.TX_3_N; __SlotChannel[ 8] = @Slot2.TX_11_N; __SlotChannel[ 9] = @Slot2.TX_19_N;  }
    }
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_P; __SlotChannel[ 2] = @Slot0.RX_14_P; __SlotChannel[ 3] = @Slot0.RX_25_P;  
		__SlotChannel[ 4] = @Slot1.RX_3_P; __SlotChannel[ 5] = @Slot1.RX_14_P; __SlotChannel[ 6] = @Slot1.RX_25_P;  
		__SlotChannel[ 7] = @Slot2.RX_3_P; __SlotChannel[ 8] = @Slot2.RX_14_P; __SlotChannel[ 9] = @Slot2.RX_25_P;  }
    }
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_N; __SlotChannel[ 2] = @Slot0.RX_14_N; __SlotChannel[ 3] = @Slot0.RX_25_N;  
		__SlotChannel[ 4] = @Slot1.RX_3_N; __SlotChannel[ 5] = @Slot1.RX_14_N; __SlotChannel[ 6] = @Slot1.RX_25_N;  
		__SlotChannel[ 7] = @Slot2.RX_3_N; __SlotChannel[ 8] = @Slot2.RX_14_N; __SlotChannel[ 9] = @Slot2.RX_25_N;  }
    }
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_4_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_20_P;  
		__SlotChannel[ 4] = @Slot1.TX_4_P; __SlotChannel[ 5] = @Slot1.TX_12_P; __SlotChannel[ 6] = @Slot1.TX_20_P;  
		__SlotChannel[ 7] = @Slot2.TX_4_P; __SlotChannel[ 8] = @Slot2.TX_12_P; __SlotChannel[ 9] = @Slot2.TX_20_P;  }
    }
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_4_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_20_N;  
		__SlotChannel[ 4] = @Slot1.TX_4_N; __SlotChannel[ 5] = @Slot1.TX_12_N; __SlotChannel[ 6] = @Slot1.TX_20_N;  
		__SlotChannel[ 7] = @Slot2.TX_4_N; __SlotChannel[ 8] = @Slot2.TX_12_N; __SlotChannel[ 9] = @Slot2.TX_20_N;  }
    }
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_15_P; __SlotChannel[ 3] = @Slot0.RX_26_P;  
		__SlotChannel[ 4] = @Slot1.RX_6_P; __SlotChannel[ 5] = @Slot1.RX_15_P; __SlotChannel[ 6] = @Slot1.RX_26_P;  
		__SlotChannel[ 7] = @Slot2.RX_6_P; __SlotChannel[ 8] = @Slot2.RX_15_P; __SlotChannel[ 9] = @Slot2.RX_26_P;  }
    }
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_15_N; __SlotChannel[ 3] = @Slot0.RX_26_N;  
		__SlotChannel[ 4] = @Slot1.RX_6_N; __SlotChannel[ 5] = @Slot1.RX_15_N; __SlotChannel[ 6] = @Slot1.RX_26_N;  
		__SlotChannel[ 7] = @Slot2.RX_6_N; __SlotChannel[ 8] = @Slot2.RX_15_N; __SlotChannel[ 9] = @Slot2.RX_26_N;  }
    }

    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;  
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot2.TX_1_P; __SlotChannel[ 2] = @Slot2.TX_2_P; __SlotChannel[ 3] = @Slot2.TX_3_P;  
		__SlotChannel[ 4] = @Slot2.TX_5_P; __SlotChannel[ 6] = @Slot2.TX_6_P; __SlotChannel[ 6] = @Slot2.TX_7_P;  
		__SlotChannel[ 7] = @Slot3.TX_1_P; __SlotChannel[ 8] = @Slot3.TX_2_P; __SlotChannel[ 9] = @Slot3.TX_3_P;    }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_5_N; __SlotChannel[ 2] = @Slot0.TX_13_N; __SlotChannel[ 3] = @Slot0.TX_21_N;  
		__SlotChannel[ 4] = @Slot1.TX_5_N; __SlotChannel[ 5] = @Slot1.TX_13_N; __SlotChannel[ 6] = @Slot1.TX_21_N;  
		__SlotChannel[ 7] = @Slot2.TX_5_N; __SlotChannel[ 8] = @Slot2.TX_13_N; __SlotChannel[ 9] = @Slot2.TX_21_N;  }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_P; __SlotChannel[ 2] = @Slot0.RX_17_P; __SlotChannel[ 3] = @Slot0.RX_27_P;  
		__SlotChannel[ 4] = @Slot1.RX_7_P; __SlotChannel[ 5] = @Slot1.RX_17_P; __SlotChannel[ 6] = @Slot1.RX_27_P;  
		__SlotChannel[ 7] = @Slot2.RX_7_P; __SlotChannel[ 8] = @Slot2.RX_17_P; __SlotChannel[ 9] = @Slot2.RX_27_P;  }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_N; __SlotChannel[ 2] = @Slot0.RX_17_N; __SlotChannel[ 3] = @Slot0.RX_27_N;  
		__SlotChannel[ 4] = @Slot1.RX_7_N; __SlotChannel[ 5] = @Slot1.RX_17_N; __SlotChannel[ 6] = @Slot1.RX_27_N;  
		__SlotChannel[ 7] = @Slot2.RX_7_N; __SlotChannel[ 8] = @Slot2.RX_17_N; __SlotChannel[ 9] = @Slot2.RX_27_N;  }
    }
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_14_P; __SlotChannel[ 3] = @Slot0.TX_22_P;  
		__SlotChannel[ 4] = @Slot1.TX_6_P; __SlotChannel[ 5] = @Slot1.TX_14_P; __SlotChannel[ 6] = @Slot1.TX_22_P;  
		__SlotChannel[ 7] = @Slot2.TX_6_P; __SlotChannel[ 8] = @Slot2.TX_14_P; __SlotChannel[ 9] = @Slot2.TX_22_P;  }
    }
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_14_N; __SlotChannel[ 3] = @Slot0.TX_22_N;  
		__SlotChannel[ 4] = @Slot1.TX_6_N; __SlotChannel[ 5] = @Slot1.TX_14_N; __SlotChannel[ 6] = @Slot1.TX_22_N;  
		__SlotChannel[ 7] = @Slot2.TX_6_N; __SlotChannel[ 8] = @Slot2.TX_14_N; __SlotChannel[ 9] = @Slot2.TX_22_N;  }
    }
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_P; __SlotChannel[ 2] = @Slot0.RX_18_P; __SlotChannel[ 3] = @Slot0.RX_28_P;  
		__SlotChannel[ 4] = @Slot1.RX_8_P; __SlotChannel[ 5] = @Slot1.RX_18_P; __SlotChannel[ 6] = @Slot1.RX_28_P;  
		__SlotChannel[ 7] = @Slot2.RX_8_P; __SlotChannel[ 8] = @Slot2.RX_18_P; __SlotChannel[ 9] = @Slot2.RX_28_P;  }
    }
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_N; __SlotChannel[ 2] = @Slot0.RX_18_N; __SlotChannel[ 3] = @Slot0.RX_28_N;  
		__SlotChannel[ 4] = @Slot1.RX_8_N; __SlotChannel[ 5] = @Slot1.RX_18_N; __SlotChannel[ 6] = @Slot1.RX_28_N;  
		__SlotChannel[ 7] = @Slot2.RX_8_N; __SlotChannel[ 8] = @Slot2.RX_18_N; __SlotChannel[ 9] = @Slot2.RX_28_N;  }
    }
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_15_P; __SlotChannel[ 3] = @Slot0.TX_23_P;  
		__SlotChannel[ 4] = @Slot1.TX_7_P; __SlotChannel[ 5] = @Slot1.TX_15_P; __SlotChannel[ 6] = @Slot1.TX_23_P;  
		__SlotChannel[ 7] = @Slot2.TX_7_P; __SlotChannel[ 8] = @Slot2.TX_15_P; __SlotChannel[ 9] = @Slot2.TX_23_P;  }
    }
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_15_N; __SlotChannel[ 3] = @Slot0.TX_23_N;  
		__SlotChannel[ 4] = @Slot1.TX_7_N; __SlotChannel[ 5] = @Slot1.TX_15_N; __SlotChannel[ 6] = @Slot1.TX_23_N;  
		__SlotChannel[ 7] = @Slot2.TX_7_N; __SlotChannel[ 8] = @Slot2.TX_15_N; __SlotChannel[ 9] = @Slot2.TX_23_N;  }
    }
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_P; __SlotChannel[ 2] = @Slot0.RX_20_P; __SlotChannel[ 3] = @Slot0.RX_29_P;  
		__SlotChannel[ 4] = @Slot1.RX_9_P; __SlotChannel[ 5] = @Slot1.RX_20_P; __SlotChannel[ 6] = @Slot1.RX_29_P;  
		__SlotChannel[ 7] = @Slot2.RX_9_P; __SlotChannel[ 8] = @Slot2.RX_20_P; __SlotChannel[ 9] = @Slot2.RX_29_P;  }
    }
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_N; __SlotChannel[ 2] = @Slot0.RX_20_N; __SlotChannel[ 3] = @Slot0.RX_29_N;  
		__SlotChannel[ 4] = @Slot1.RX_9_N; __SlotChannel[ 5] = @Slot1.RX_20_N; __SlotChannel[ 6] = @Slot1.RX_29_N;  
		__SlotChannel[ 7] = @Slot2.RX_9_N; __SlotChannel[ 8] = @Slot2.RX_20_N; __SlotChannel[ 9] = @Slot2.RX_29_N;  }
    }
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_16_P; __SlotChannel[ 3] = @Slot0.TX_24_P;  
		__SlotChannel[ 4] = @Slot1.TX_8_P; __SlotChannel[ 5] = @Slot1.TX_16_P; __SlotChannel[ 6] = @Slot1.TX_24_P;  
		__SlotChannel[ 7] = @Slot2.TX_8_P; __SlotChannel[ 8] = @Slot2.TX_16_P; __SlotChannel[ 9] = @Slot2.TX_24_P;  }
    }
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_16_N; __SlotChannel[ 3] = @Slot0.TX_24_N;  
		__SlotChannel[ 4] = @Slot1.TX_8_N; __SlotChannel[ 5] = @Slot1.TX_16_N; __SlotChannel[ 6] = @Slot1.TX_24_N;  
		__SlotChannel[ 7] = @Slot2.TX_8_N; __SlotChannel[ 8] = @Slot2.TX_16_N; __SlotChannel[ 9] = @Slot2.TX_24_N;   }
    }
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_10_P; __SlotChannel[ 2] = @Slot0.RX_21_P; __SlotChannel[ 3] = @Slot0.RX_31_P;  
		__SlotChannel[ 4] = @Slot1.RX_10_P; __SlotChannel[ 5] = @Slot1.RX_21_P; __SlotChannel[ 6] = @Slot1.RX_31_P;  
		__SlotChannel[ 7] = @Slot2.RX_10_P; __SlotChannel[ 8] = @Slot2.RX_21_P; __SlotChannel[ 9] = @Slot2.RX_31_P;  }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_10_N; __SlotChannel[ 2] = @Slot0.RX_21_N; __SlotChannel[ 3] = @Slot0.RX_31_N;  
		__SlotChannel[ 4] = @Slot1.RX_10_N; __SlotChannel[ 5] = @Slot1.RX_21_N; __SlotChannel[ 6] = @Slot1.RX_31_N;  
		__SlotChannel[ 7] = @Slot2.RX_10_N; __SlotChannel[ 8] = @Slot2.RX_21_N; __SlotChannel[ 9] = @Slot2.RX_31_N;  }
    }

    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1;      }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1;           }
    }

    __MaxSite = 9;
	__SyncToConfig = __True;
}

__AdapterBoard JitterTestLB {
	__Comment = "Jitter Group Validation for HSI2x";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_2_P; __SlotChannel[ 3] = @Slot0.TX_3_P; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_2_N; __SlotChannel[ 3] = @Slot0.TX_3_N; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_2_P; __SlotChannel[ 3] = @Slot0.RX_3_P; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_2_N; __SlotChannel[ 3] = @Slot0.RX_3_N; }
    }
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_7_P; __SlotChannel[ 3] = @Slot0.TX_8_P; }
    }
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_7_N; __SlotChannel[ 3] = @Slot0.TX_8_N; }
    }
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_7_P; __SlotChannel[ 3] = @Slot0.RX_8_P; }
    }
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_7_N; __SlotChannel[ 3] = @Slot0.RX_8_N; }
    }
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_P; __SlotChannel[ 2] = @Slot0.TX_10_P; __SlotChannel[ 3] = @Slot0.TX_14_P; }
    }
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_N; __SlotChannel[ 2] = @Slot0.TX_10_N; __SlotChannel[ 3] = @Slot0.TX_14_N; }
    }
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_P; __SlotChannel[ 2] = @Slot0.RX_10_P; __SlotChannel[ 3] = @Slot0.RX_14_P; }
    }
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_N; __SlotChannel[ 2] = @Slot0.RX_10_N; __SlotChannel[ 3] = @Slot0.RX_14_N; }
    }
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_11_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_15_P; }
    }
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_11_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_15_N; }
    }
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_11_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_15_P; }
    }
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_11_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_15_N; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_17_P; __SlotChannel[ 2] = @Slot0.TX_18_P; __SlotChannel[ 3] = @Slot0.TX_21_P; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_17_N; __SlotChannel[ 2] = @Slot0.TX_18_N; __SlotChannel[ 3] = @Slot0.TX_21_N; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_17_P; __SlotChannel[ 2] = @Slot0.RX_18_P; __SlotChannel[ 3] = @Slot0.RX_21_P; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_17_N; __SlotChannel[ 2] = @Slot0.RX_18_N; __SlotChannel[ 3] = @Slot0.RX_21_N; }
    }
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_20_P; __SlotChannel[ 2] = @Slot0.TX_23_P; __SlotChannel[ 3] = @Slot0.TX_24_P; }
    }
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_20_N; __SlotChannel[ 2] = @Slot0.TX_23_N; __SlotChannel[ 3] = @Slot0.TX_24_N; }
    }
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_20_P; __SlotChannel[ 2] = @Slot0.RX_23_P; __SlotChannel[ 3] = @Slot0.RX_24_P; }
    }
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_20_N; __SlotChannel[ 2] = @Slot0.RX_23_N; __SlotChannel[ 3] = @Slot0.RX_24_N; }
    }
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_25_P; __SlotChannel[ 2] = @Slot0.TX_26_P; __SlotChannel[ 3] = @Slot0.TX_29_P; }
    }
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_25_N; __SlotChannel[ 2] = @Slot0.TX_26_N; __SlotChannel[ 3] = @Slot0.TX_29_N; }
    }
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_25_P; __SlotChannel[ 2] = @Slot0.RX_26_P; __SlotChannel[ 3] = @Slot0.RX_29_P; }
    }
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_25_N; __SlotChannel[ 2] = @Slot0.RX_26_N; __SlotChannel[ 3] = @Slot0.RX_29_N; }
    }
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_27_P; __SlotChannel[ 2] = @Slot0.TX_28_P; __SlotChannel[ 3] = @Slot0.TX_31_P; }
    }
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_27_N; __SlotChannel[ 2] = @Slot0.TX_28_N; __SlotChannel[ 3] = @Slot0.TX_31_N; }
    }
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_27_P; __SlotChannel[ 2] = @Slot0.RX_28_P; __SlotChannel[ 3] = @Slot0.RX_31_P; }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_27_N; __SlotChannel[ 2] = @Slot0.RX_28_N; __SlotChannel[ 3] = @Slot0.RX_31_N; }
    }
    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 3;
	__SyncToConfig = __True;
}

__AdapterBoard FixtureCalAdapt {
	__Comment = "Jitter Group Validation for HSI2x";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_2_P; __SlotChannel[ 3] = @Slot0.TX_3_P; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_2_N; __SlotChannel[ 3] = @Slot0.TX_3_N; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_2_P; __SlotChannel[ 3] = @Slot0.RX_3_P; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_2_N; __SlotChannel[ 3] = @Slot0.RX_3_N; }
    }
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_7_P; __SlotChannel[ 3] = @Slot0.TX_8_P; }
    }
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_7_N; __SlotChannel[ 3] = @Slot0.TX_8_N; }
    }
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_7_P; __SlotChannel[ 3] = @Slot0.RX_8_P; }
    }
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_7_N; __SlotChannel[ 3] = @Slot0.RX_8_N; }
    }
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_P; __SlotChannel[ 2] = @Slot0.TX_10_P; __SlotChannel[ 3] = @Slot0.TX_14_P; }
    }
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_N; __SlotChannel[ 2] = @Slot0.TX_10_N; __SlotChannel[ 3] = @Slot0.TX_14_N; }
    }
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_P; __SlotChannel[ 2] = @Slot0.RX_10_P; __SlotChannel[ 3] = @Slot0.RX_14_P; }
    }
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_N; __SlotChannel[ 2] = @Slot0.RX_10_N; __SlotChannel[ 3] = @Slot0.RX_14_N; }
    }
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_11_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_15_P; }
    }
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_11_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_15_N; }
    }
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_11_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_15_P; }
    }
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_11_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_15_N; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_17_P; __SlotChannel[ 2] = @Slot0.TX_18_P; __SlotChannel[ 3] = @Slot0.TX_21_P; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_17_N; __SlotChannel[ 2] = @Slot0.TX_18_N; __SlotChannel[ 3] = @Slot0.TX_21_N; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_17_P; __SlotChannel[ 2] = @Slot0.RX_18_P; __SlotChannel[ 3] = @Slot0.RX_21_P; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_17_N; __SlotChannel[ 2] = @Slot0.RX_18_N; __SlotChannel[ 3] = @Slot0.RX_21_N; }
    }
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_20_P; __SlotChannel[ 2] = @Slot0.TX_23_P; __SlotChannel[ 3] = @Slot0.TX_24_P; }
    }
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_20_N; __SlotChannel[ 2] = @Slot0.TX_23_N; __SlotChannel[ 3] = @Slot0.TX_24_N; }
    }
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_20_P; __SlotChannel[ 2] = @Slot0.RX_23_P; __SlotChannel[ 3] = @Slot0.RX_24_P; }
    }
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_20_N; __SlotChannel[ 2] = @Slot0.RX_23_N; __SlotChannel[ 3] = @Slot0.RX_24_N; }
    }
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_25_P; __SlotChannel[ 2] = @Slot0.TX_26_P; __SlotChannel[ 3] = @Slot0.TX_29_P; }
    }
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_25_N; __SlotChannel[ 2] = @Slot0.TX_26_N; __SlotChannel[ 3] = @Slot0.TX_29_N; }
    }
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_25_P; __SlotChannel[ 2] = @Slot0.RX_26_P; __SlotChannel[ 3] = @Slot0.RX_29_P; }
    }
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_25_N; __SlotChannel[ 2] = @Slot0.RX_26_N; __SlotChannel[ 3] = @Slot0.RX_29_N; }
    }
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_27_P; __SlotChannel[ 2] = @Slot0.TX_28_P; __SlotChannel[ 3] = @Slot0.TX_31_P; }
    }
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_27_N; __SlotChannel[ 2] = @Slot0.TX_28_N; __SlotChannel[ 3] = @Slot0.TX_31_N; }
    }
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_27_P; __SlotChannel[ 2] = @Slot0.RX_28_P; __SlotChannel[ 3] = @Slot0.RX_31_P; }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_27_N; __SlotChannel[ 2] = @Slot0.RX_28_N; __SlotChannel[ 3] = @Slot0.RX_31_N; }
    }

    __Pin { __Name = FixCalPin_P; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_4_P; __SlotChannel[ 2] = @Slot0.TX_5_P; __SlotChannel[ 3] = @Slot0.TX_13_P; }
    }
    __Pin { __Name = FixCalPin_N; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_4_N; __SlotChannel[ 2] = @Slot0.TX_5_N; __SlotChannel[ 3] = @Slot0.TX_13_N; }
    }


    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __MaxSite = 3;
    __SlotChannelCal Slot0.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot0.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot0.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot1.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot1.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot2.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot2.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_3_N = __Expression { __String = "300pS"; __Type = s; }

/*  __SlotChannelCal Slot3.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_5_N = __Expression { __String = "400pS"; __Type = s; } */

    __SlotChannelCal Slot3.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }

/*  __SlotChannelCal Slot3.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_13_N = __Expression { __String = "1100pS"; __Type = s; } */

    __SlotChannelCal Slot3.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot5.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot5.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot6.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot6.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot7.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot7.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot8.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot8.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot9.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot9.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot10.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot10.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot11.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot11.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot12.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot12.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot13.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot13.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot14.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot14.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot15.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot15.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot32.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot32.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot33.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot33.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot34.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot34.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot35.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot35.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot36.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot36.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot37.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot37.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot38.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot38.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot39.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot39.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot40.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot40.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot41.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot41.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot42.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot42.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot43.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot43.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot44.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot44.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot45.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot45.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot46.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot46.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot47.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot47.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot48.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot48.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot49.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot49.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot50.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot50.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_1_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_2_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_2_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_3_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_3_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_4_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_4_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_5_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_5_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_6_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_6_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_7_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_7_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_8_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_8_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_9_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_9_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_10_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_10_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_11_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_11_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_13_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_13_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_14_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_14_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_15_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_15_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_16_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_16_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_17_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_17_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_18_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_18_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_19_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_19_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_20_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_20_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_21_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_21_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_22_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_22_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_23_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_23_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_24_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_24_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_25_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_25_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot51.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot51.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }

    __SyncToConfig = __True;
}

__AdapterBoard FixtureCalAdapt2 {
	__Comment = "Jitter Group Validation for HSI2x";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_2_P; __SlotChannel[ 3] = @Slot0.TX_3_P; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_2_N; __SlotChannel[ 3] = @Slot0.TX_3_N; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_2_P; __SlotChannel[ 3] = @Slot0.RX_3_P; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_2_N; __SlotChannel[ 3] = @Slot0.RX_3_N; }
    }
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_7_P; __SlotChannel[ 3] = @Slot0.TX_8_P; }
    }
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_7_N; __SlotChannel[ 3] = @Slot0.TX_8_N; }
    }
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_7_P; __SlotChannel[ 3] = @Slot0.RX_8_P; }
    }
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_7_N; __SlotChannel[ 3] = @Slot0.RX_8_N; }
    }
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_P; __SlotChannel[ 2] = @Slot0.TX_10_P; __SlotChannel[ 3] = @Slot0.TX_14_P; }
    }
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_N; __SlotChannel[ 2] = @Slot0.TX_10_N; __SlotChannel[ 3] = @Slot0.TX_14_N; }
    }
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_P; __SlotChannel[ 2] = @Slot0.RX_10_P; __SlotChannel[ 3] = @Slot0.RX_14_P; }
    }
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_N; __SlotChannel[ 2] = @Slot0.RX_10_N; __SlotChannel[ 3] = @Slot0.RX_14_N; }
    }
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_11_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_15_P; }
    }
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_11_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_15_N; }
    }
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_11_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_15_P; }
    }
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_11_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_15_N; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_17_P; __SlotChannel[ 2] = @Slot0.TX_18_P; __SlotChannel[ 3] = @Slot0.TX_21_P; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_17_N; __SlotChannel[ 2] = @Slot0.TX_18_N; __SlotChannel[ 3] = @Slot0.TX_21_N; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_17_P; __SlotChannel[ 2] = @Slot0.RX_18_P; __SlotChannel[ 3] = @Slot0.RX_21_P; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_17_N; __SlotChannel[ 2] = @Slot0.RX_18_N; __SlotChannel[ 3] = @Slot0.RX_21_N; }
    }
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_20_P; __SlotChannel[ 2] = @Slot0.TX_23_P; __SlotChannel[ 3] = @Slot0.TX_24_P; }
    }
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_20_N; __SlotChannel[ 2] = @Slot0.TX_23_N; __SlotChannel[ 3] = @Slot0.TX_24_N; }
    }
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_20_P; __SlotChannel[ 2] = @Slot0.RX_23_P; __SlotChannel[ 3] = @Slot0.RX_24_P; }
    }
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_20_N; __SlotChannel[ 2] = @Slot0.RX_23_N; __SlotChannel[ 3] = @Slot0.RX_24_N; }
    }
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_25_P; __SlotChannel[ 2] = @Slot0.TX_26_P; __SlotChannel[ 3] = @Slot0.TX_29_P; }
    }
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_25_N; __SlotChannel[ 2] = @Slot0.TX_26_N; __SlotChannel[ 3] = @Slot0.TX_29_N; }
    }
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_25_P; __SlotChannel[ 2] = @Slot0.RX_26_P; __SlotChannel[ 3] = @Slot0.RX_29_P; }
    }
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_25_N; __SlotChannel[ 2] = @Slot0.RX_26_N; __SlotChannel[ 3] = @Slot0.RX_29_N; }
    }
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_27_P; __SlotChannel[ 2] = @Slot0.TX_28_P; __SlotChannel[ 3] = @Slot0.TX_31_P; }
    }
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_27_N; __SlotChannel[ 2] = @Slot0.TX_28_N; __SlotChannel[ 3] = @Slot0.TX_31_N; }
    }
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_27_P; __SlotChannel[ 2] = @Slot0.RX_28_P; __SlotChannel[ 3] = @Slot0.RX_31_P; }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_27_N; __SlotChannel[ 2] = @Slot0.RX_28_N; __SlotChannel[ 3] = @Slot0.RX_31_N; }
    }

    __Pin { __Name = FixCalPin_P; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_4_P; __SlotChannel[ 2] = @Slot0.TX_5_P; __SlotChannel[ 3] = @Slot0.TX_13_P; }
    }
    __Pin { __Name = FixCalPin_N; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_4_N; __SlotChannel[ 2] = @Slot0.TX_5_N; __SlotChannel[ 3] = @Slot0.TX_13_N; }
    }


    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __MaxSite = 3;
    
    __SlotChannelCal Slot3.TX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_3_N = __Expression { __String = "1300pS"; __Type = s; }

/*  __SlotChannelCal Slot3.TX_4_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_4_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_5_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_5_N = __Expression { __String = "1400pS"; __Type = s; } */

    __SlotChannelCal Slot3.TX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }

/*  __SlotChannelCal Slot3.TX_13_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_13_N = __Expression { __String = "100pS"; __Type = s; } */

    __SlotChannelCal Slot3.TX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_16_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_16_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_19_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_19_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_22_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_22_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot3.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    
    __SlotChannelCal Slot4.TX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_4_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_4_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_5_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_5_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_13_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_13_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_16_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_16_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_19_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_19_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_22_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_22_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot4.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    
    __SlotChannelCal Slot16.TX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_4_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_4_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_5_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_5_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_13_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_13_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_16_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_16_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_19_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_19_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_22_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_22_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot16.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_4_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_4_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_5_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_5_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_13_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_13_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_16_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_16_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_19_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_19_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_22_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_22_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot17.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_1_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_4_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_4_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_5_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_5_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_13_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_13_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_16_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_16_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_19_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_19_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_22_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_22_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot18.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_1_P = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_1_N = __Expression { __String = "1100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_2_P = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_2_N = __Expression { __String = "1200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_3_P = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_3_N = __Expression { __String = "1300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_4_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_4_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_5_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_5_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_6_P = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_6_N = __Expression { __String = "1400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_7_P = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_7_N = __Expression { __String = "1500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_8_P = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_8_N = __Expression { __String = "1600pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_9_P = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_9_N = __Expression { __String = "1700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_10_P = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_10_N = __Expression { __String = "1800pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_11_P = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_11_N = __Expression { __String = "1900pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_12_P = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_12_N = __Expression { __String = "1000pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_13_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_13_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_14_P = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_14_N = __Expression { __String = "100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_15_P = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_15_N = __Expression { __String = "200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_16_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_16_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_17_P = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_17_N = __Expression { __String = "300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_18_P = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_18_N = __Expression { __String = "400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_19_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_19_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_20_P = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_20_N = __Expression { __String = "500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_21_P = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_21_N = __Expression { __String = "600pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_22_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_22_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_23_P = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_23_N = __Expression { __String = "700pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_24_P = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_24_N = __Expression { __String = "800pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_25_P = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_25_N = __Expression { __String = "900pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_26_P = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_26_N = __Expression { __String = "2000pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_27_P = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_27_N = __Expression { __String = "2100pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_28_P = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_28_N = __Expression { __String = "2200pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_29_P = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_29_N = __Expression { __String = "2300pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_30_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_30_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_31_P = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.RX_31_N = __Expression { __String = "2400pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_32_P = __Expression { __String = "2500pS"; __Type = s; }
    __SlotChannelCal Slot19.TX_32_N = __Expression { __String = "2500pS"; __Type = s; }

    __SyncToConfig = __True;
}




__AdapterBoard PinTypeNegTestLB {
	__Comment = "PinType Validation for HSI2x";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_11_P; __SlotChannel[ 3] = @Slot0.TX_23_P;  
		__SlotChannel[ 4] = @Slot1.TX_1_P; __SlotChannel[ 5] = @Slot1.TX_11_P; __SlotChannel[ 6] = @Slot1.TX_23_P;  
		__SlotChannel[ 7] = @Slot2.TX_1_P; __SlotChannel[ 8] = @Slot2.TX_11_P; __SlotChannel[ 9] = @Slot2.TX_23_P;  } 
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_11_N; __SlotChannel[ 3] = @Slot0.TX_23_N;  
		__SlotChannel[ 4] = @Slot1.TX_1_N; __SlotChannel[ 5] = @Slot1.TX_11_N; __SlotChannel[ 6] = @Slot1.TX_23_N;  
		__SlotChannel[ 7] = @Slot2.TX_1_N; __SlotChannel[ 8] = @Slot2.TX_11_N; __SlotChannel[ 9] = @Slot2.TX_23_N;  }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_11_P; __SlotChannel[ 3] = @Slot0.RX_23_P;  
		__SlotChannel[ 4] = @Slot1.RX_1_P; __SlotChannel[ 5] = @Slot1.RX_11_P; __SlotChannel[ 6] = @Slot1.RX_23_P;  
		__SlotChannel[ 7] = @Slot2.RX_1_P; __SlotChannel[ 8] = @Slot2.RX_11_P; __SlotChannel[ 9] = @Slot2.RX_23_P;  }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_11_N; __SlotChannel[ 3] = @Slot0.RX_23_N;  
		__SlotChannel[ 4] = @Slot1.RX_1_N; __SlotChannel[ 5] = @Slot1.RX_11_N; __SlotChannel[ 6] = @Slot1.RX_23_N;  
		__SlotChannel[ 7] = @Slot2.RX_1_N; __SlotChannel[ 8] = @Slot2.RX_11_N; __SlotChannel[ 9] = @Slot2.RX_23_N;  }
    }
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt_err;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_24_P;  
		__SlotChannel[ 4] = @Slot1.TX_2_P; __SlotChannel[ 5] = @Slot1.TX_12_P; __SlotChannel[ 6] = @Slot1.TX_24_P;  
		__SlotChannel[ 7] = @Slot2.TX_2_P; __SlotChannel[ 8] = @Slot2.TX_12_P; __SlotChannel[ 9] = @Slot2.TX_24_P;  }
    }
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt_err;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_24_N;  
		__SlotChannel[ 4] = @Slot1.TX_2_N; __SlotChannel[ 5] = @Slot1.TX_12_N; __SlotChannel[ 6] = @Slot1.TX_24_N;  
		__SlotChannel[ 7] = @Slot2.TX_2_N; __SlotChannel[ 8] = @Slot2.TX_12_N; __SlotChannel[ 9] = @Slot2.TX_24_N;  }
    }
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt_err;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_24_P;  
		__SlotChannel[ 4] = @Slot1.RX_2_P; __SlotChannel[ 5] = @Slot1.RX_12_P; __SlotChannel[ 6] = @Slot1.RX_24_P;  
		__SlotChannel[ 7] = @Slot2.RX_2_P; __SlotChannel[ 8] = @Slot2.RX_12_P; __SlotChannel[ 9] = @Slot2.RX_24_P;  }
    }
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt_err;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_24_N;  
		__SlotChannel[ 4] = @Slot1.RX_2_N; __SlotChannel[ 5] = @Slot1.RX_12_N; __SlotChannel[ 6] = @Slot1.RX_24_N;  
		__SlotChannel[ 7] = @Slot2.RX_2_N; __SlotChannel[ 8] = @Slot2.RX_12_N; __SlotChannel[ 9] = @Slot2.RX_24_N;  }
    }
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_14_P; __SlotChannel[ 3] = @Slot0.TX_25_P;  
		__SlotChannel[ 4] = @Slot1.TX_3_P; __SlotChannel[ 5] = @Slot1.TX_14_P; __SlotChannel[ 6] = @Slot1.TX_25_P;  
		__SlotChannel[ 7] = @Slot2.TX_3_P; __SlotChannel[ 8] = @Slot2.TX_14_P; __SlotChannel[ 9] = @Slot2.TX_25_P;  }
    }
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_14_N; __SlotChannel[ 3] = @Slot0.TX_25_N;  
		__SlotChannel[ 4] = @Slot1.TX_3_N; __SlotChannel[ 5] = @Slot1.TX_14_N; __SlotChannel[ 6] = @Slot1.TX_25_N;  
		__SlotChannel[ 7] = @Slot2.TX_3_N; __SlotChannel[ 8] = @Slot2.TX_14_N; __SlotChannel[ 9] = @Slot2.TX_25_N;  }
    }
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_P; __SlotChannel[ 2] = @Slot0.RX_14_P; __SlotChannel[ 3] = @Slot0.RX_25_P;  
		__SlotChannel[ 4] = @Slot1.RX_3_P; __SlotChannel[ 5] = @Slot1.RX_14_P; __SlotChannel[ 6] = @Slot1.RX_25_P;  
		__SlotChannel[ 7] = @Slot2.RX_3_P; __SlotChannel[ 8] = @Slot2.RX_14_P; __SlotChannel[ 9] = @Slot2.RX_25_P;  }
    }
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_N; __SlotChannel[ 2] = @Slot0.RX_14_N; __SlotChannel[ 3] = @Slot0.RX_25_N;  
		__SlotChannel[ 4] = @Slot1.RX_3_N; __SlotChannel[ 5] = @Slot1.RX_14_N; __SlotChannel[ 6] = @Slot1.RX_25_N;  
		__SlotChannel[ 7] = @Slot2.RX_3_N; __SlotChannel[ 8] = @Slot2.RX_14_N; __SlotChannel[ 9] = @Slot2.RX_25_N;  }
    }
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_15_P; __SlotChannel[ 3] = @Slot0.TX_26_P;  
		__SlotChannel[ 4] = @Slot1.TX_6_P; __SlotChannel[ 5] = @Slot1.TX_15_P; __SlotChannel[ 6] = @Slot1.TX_26_P;  
		__SlotChannel[ 7] = @Slot2.TX_6_P; __SlotChannel[ 8] = @Slot2.TX_15_P; __SlotChannel[ 9] = @Slot2.TX_26_P;  }
    }
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_15_N; __SlotChannel[ 3] = @Slot0.TX_26_N;  
		__SlotChannel[ 4] = @Slot1.TX_6_N; __SlotChannel[ 5] = @Slot1.TX_15_N; __SlotChannel[ 6] = @Slot1.TX_26_N;  
		__SlotChannel[ 7] = @Slot2.TX_6_N; __SlotChannel[ 8] = @Slot2.TX_15_N; __SlotChannel[ 9] = @Slot2.TX_26_N;  }
    }
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_15_P; __SlotChannel[ 3] = @Slot0.RX_26_P;  
		__SlotChannel[ 4] = @Slot1.RX_6_P; __SlotChannel[ 5] = @Slot1.RX_15_P; __SlotChannel[ 6] = @Slot1.RX_26_P;  
		__SlotChannel[ 7] = @Slot2.RX_6_P; __SlotChannel[ 8] = @Slot2.RX_15_P; __SlotChannel[ 9] = @Slot2.RX_26_P;  }
    }
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_15_N; __SlotChannel[ 3] = @Slot0.RX_26_N;  
		__SlotChannel[ 4] = @Slot1.RX_6_N; __SlotChannel[ 5] = @Slot1.RX_15_N; __SlotChannel[ 6] = @Slot1.RX_26_N;  
		__SlotChannel[ 7] = @Slot2.RX_6_N; __SlotChannel[ 8] = @Slot2.RX_15_N; __SlotChannel[ 9] = @Slot2.RX_26_N;  }
    }

    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_17_P; __SlotChannel[ 3] = @Slot0.TX_27_P;  
		__SlotChannel[ 4] = @Slot1.TX_7_P; __SlotChannel[ 5] = @Slot1.TX_17_P; __SlotChannel[ 6] = @Slot1.TX_27_P;  
		__SlotChannel[ 7] = @Slot2.TX_7_P; __SlotChannel[ 8] = @Slot2.TX_17_P; __SlotChannel[ 9] = @Slot2.TX_27_P;  }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_17_N; __SlotChannel[ 3] = @Slot0.TX_27_N;  
		__SlotChannel[ 4] = @Slot1.TX_7_N; __SlotChannel[ 5] = @Slot1.TX_17_N; __SlotChannel[ 6] = @Slot1.TX_27_N;  
		__SlotChannel[ 7] = @Slot2.TX_7_N; __SlotChannel[ 8] = @Slot2.TX_17_N; __SlotChannel[ 9] = @Slot2.TX_27_N;  }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_P; __SlotChannel[ 2] = @Slot0.RX_17_P; __SlotChannel[ 3] = @Slot0.RX_27_P;  
		__SlotChannel[ 4] = @Slot1.RX_7_P; __SlotChannel[ 5] = @Slot1.RX_17_P; __SlotChannel[ 6] = @Slot1.RX_27_P;  
		__SlotChannel[ 7] = @Slot2.RX_7_P; __SlotChannel[ 8] = @Slot2.RX_17_P; __SlotChannel[ 9] = @Slot2.RX_27_P;  }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_N; __SlotChannel[ 2] = @Slot0.RX_17_N; __SlotChannel[ 3] = @Slot0.RX_27_N;  
		__SlotChannel[ 4] = @Slot1.RX_7_N; __SlotChannel[ 5] = @Slot1.RX_17_N; __SlotChannel[ 6] = @Slot1.RX_27_N;  
		__SlotChannel[ 7] = @Slot2.RX_7_N; __SlotChannel[ 8] = @Slot2.RX_17_N; __SlotChannel[ 9] = @Slot2.RX_27_N;  }
    }
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_18_P; __SlotChannel[ 3] = @Slot0.TX_28_P;  
		__SlotChannel[ 4] = @Slot1.TX_8_P; __SlotChannel[ 5] = @Slot1.TX_18_P; __SlotChannel[ 6] = @Slot1.TX_28_P;  
		__SlotChannel[ 7] = @Slot2.TX_8_P; __SlotChannel[ 8] = @Slot2.TX_18_P; __SlotChannel[ 9] = @Slot2.TX_28_P;  }
    }
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_18_N; __SlotChannel[ 3] = @Slot0.TX_28_N;  
		__SlotChannel[ 4] = @Slot1.TX_8_N; __SlotChannel[ 5] = @Slot1.TX_18_N; __SlotChannel[ 6] = @Slot1.TX_28_N;  
		__SlotChannel[ 7] = @Slot2.TX_8_N; __SlotChannel[ 8] = @Slot2.TX_18_N; __SlotChannel[ 9] = @Slot2.TX_28_N;  }
    }
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_P; __SlotChannel[ 2] = @Slot0.RX_18_P; __SlotChannel[ 3] = @Slot0.RX_28_P;  
		__SlotChannel[ 4] = @Slot1.RX_8_P; __SlotChannel[ 5] = @Slot1.RX_18_P; __SlotChannel[ 6] = @Slot1.RX_28_P;  
		__SlotChannel[ 7] = @Slot2.RX_8_P; __SlotChannel[ 8] = @Slot2.RX_18_P; __SlotChannel[ 9] = @Slot2.RX_28_P;  }
    }
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_N; __SlotChannel[ 2] = @Slot0.RX_18_N; __SlotChannel[ 3] = @Slot0.RX_28_N;  
		__SlotChannel[ 4] = @Slot1.RX_8_N; __SlotChannel[ 5] = @Slot1.RX_18_N; __SlotChannel[ 6] = @Slot1.RX_28_N;  
		__SlotChannel[ 7] = @Slot2.RX_8_N; __SlotChannel[ 8] = @Slot2.RX_18_N; __SlotChannel[ 9] = @Slot2.RX_28_N;  }
    }
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_P; __SlotChannel[ 2] = @Slot0.TX_20_P; __SlotChannel[ 3] = @Slot0.TX_29_P;  
		__SlotChannel[ 4] = @Slot1.TX_9_P; __SlotChannel[ 5] = @Slot1.TX_20_P; __SlotChannel[ 6] = @Slot1.TX_29_P;  
		__SlotChannel[ 7] = @Slot2.TX_9_P; __SlotChannel[ 8] = @Slot2.TX_20_P; __SlotChannel[ 9] = @Slot2.TX_29_P;  }
    }
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_N; __SlotChannel[ 2] = @Slot0.TX_20_N; __SlotChannel[ 3] = @Slot0.TX_29_N;  
		__SlotChannel[ 4] = @Slot1.TX_9_N; __SlotChannel[ 5] = @Slot1.TX_20_N; __SlotChannel[ 6] = @Slot1.TX_29_N;  
		__SlotChannel[ 7] = @Slot2.TX_9_N; __SlotChannel[ 8] = @Slot2.TX_20_N; __SlotChannel[ 9] = @Slot2.TX_29_N;  }
    }
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_P; __SlotChannel[ 2] = @Slot0.RX_20_P; __SlotChannel[ 3] = @Slot0.RX_29_P;  
		__SlotChannel[ 4] = @Slot1.RX_9_P; __SlotChannel[ 5] = @Slot1.RX_20_P; __SlotChannel[ 6] = @Slot1.RX_29_P;  
		__SlotChannel[ 7] = @Slot2.RX_9_P; __SlotChannel[ 8] = @Slot2.RX_20_P; __SlotChannel[ 9] = @Slot2.RX_29_P;  }
    }
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_N; __SlotChannel[ 2] = @Slot0.RX_20_N; __SlotChannel[ 3] = @Slot0.RX_29_N;  
		__SlotChannel[ 4] = @Slot1.RX_9_N; __SlotChannel[ 5] = @Slot1.RX_20_N; __SlotChannel[ 6] = @Slot1.RX_29_N;  
		__SlotChannel[ 7] = @Slot2.RX_9_N; __SlotChannel[ 8] = @Slot2.RX_20_N; __SlotChannel[ 9] = @Slot2.RX_29_N;  }
    }
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_10_P; __SlotChannel[ 2] = @Slot0.TX_21_P; __SlotChannel[ 3] = @Slot0.TX_31_P;  
		__SlotChannel[ 4] = @Slot1.TX_10_P; __SlotChannel[ 5] = @Slot1.TX_21_P; __SlotChannel[ 6] = @Slot1.TX_31_P;  
		__SlotChannel[ 7] = @Slot2.TX_10_P; __SlotChannel[ 8] = @Slot2.TX_21_P; __SlotChannel[ 9] = @Slot2.TX_31_P;  }
    }
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_10_N; __SlotChannel[ 2] = @Slot0.TX_21_N; __SlotChannel[ 3] = @Slot0.TX_31_N;  
		__SlotChannel[ 4] = @Slot1.TX_10_N; __SlotChannel[ 5] = @Slot1.TX_21_N; __SlotChannel[ 6] = @Slot1.TX_31_N;  
		__SlotChannel[ 7] = @Slot2.TX_10_N; __SlotChannel[ 8] = @Slot2.TX_21_N; __SlotChannel[ 9] = @Slot2.TX_31_N;  }
    }
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_10_P; __SlotChannel[ 2] = @Slot0.RX_21_P; __SlotChannel[ 3] = @Slot0.RX_31_P;  
		__SlotChannel[ 4] = @Slot1.RX_10_P; __SlotChannel[ 5] = @Slot1.RX_21_P; __SlotChannel[ 6] = @Slot1.RX_31_P;  
		__SlotChannel[ 7] = @Slot2.RX_10_P; __SlotChannel[ 8] = @Slot2.RX_21_P; __SlotChannel[ 9] = @Slot2.RX_31_P;  }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_10_N; __SlotChannel[ 2] = @Slot0.RX_21_N; __SlotChannel[ 3] = @Slot0.RX_31_N;  
		__SlotChannel[ 4] = @Slot1.RX_10_N; __SlotChannel[ 5] = @Slot1.RX_21_N; __SlotChannel[ 6] = @Slot1.RX_31_N;  
		__SlotChannel[ 7] = @Slot2.RX_10_N; __SlotChannel[ 8] = @Slot2.RX_21_N; __SlotChannel[ 9] = @Slot2.RX_31_N;  }
    }

    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 9;
	__SyncToConfig = __True;
}

__AdapterBoard SyncTriggerLB {
	__Comment = "Trigger loadboard for HSI2x";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_11_P; __SlotChannel[ 3] = @Slot0.TX_23_P;  }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_11_N; __SlotChannel[ 3] = @Slot0.TX_23_N;  }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_11_P; __SlotChannel[ 3] = @Slot0.RX_23_P;  }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_11_N; __SlotChannel[ 3] = @Slot0.RX_23_N;  }
    }
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_24_P;  }
    }
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_24_N;  }
    }
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_24_P;  }
    }
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_24_N;  }
    }
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_14_P; __SlotChannel[ 3] = @Slot0.TX_25_P;  }
    }
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_14_N; __SlotChannel[ 3] = @Slot0.TX_25_N;  }
    }
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_P; __SlotChannel[ 2] = @Slot0.RX_14_P; __SlotChannel[ 3] = @Slot0.RX_25_P;  }
    }
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_N; __SlotChannel[ 2] = @Slot0.RX_14_N; __SlotChannel[ 3] = @Slot0.RX_25_N;  }
    }
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_15_P; __SlotChannel[ 3] = @Slot0.TX_26_P;  }
    }
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_15_N; __SlotChannel[ 3] = @Slot0.TX_26_N;  }
    }
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_15_P; __SlotChannel[ 3] = @Slot0.RX_26_P;  }
    }
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_15_N; __SlotChannel[ 3] = @Slot0.RX_26_N;  }
    }

    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.TX_7_P; __SlotChannel[ 2] = @Slot3.TX_17_P; __SlotChannel[ 3] = @Slot3.TX_27_P;  }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.TX_7_N; __SlotChannel[ 2] = @Slot3.TX_17_N; __SlotChannel[ 3] = @Slot3.TX_27_N;  }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.RX_7_P; __SlotChannel[ 2] = @Slot3.RX_17_P; __SlotChannel[ 3] = @Slot3.RX_27_P;  }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.RX_7_N; __SlotChannel[ 2] = @Slot3.RX_17_N; __SlotChannel[ 3] = @Slot3.RX_27_N;  }
    }
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.TX_8_P; __SlotChannel[ 2] = @Slot3.TX_18_P; __SlotChannel[ 3] = @Slot3.TX_28_P;  }
    }
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.TX_8_N; __SlotChannel[ 2] = @Slot3.TX_18_N; __SlotChannel[ 3] = @Slot3.TX_28_N;  }
    }
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.RX_8_P; __SlotChannel[ 2] = @Slot3.RX_18_P; __SlotChannel[ 3] = @Slot3.RX_28_P;  }
    }
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.RX_8_N; __SlotChannel[ 2] = @Slot3.RX_18_N; __SlotChannel[ 3] = @Slot3.RX_28_N;   }
    }
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.TX_9_P; __SlotChannel[ 2] = @Slot3.TX_20_P; __SlotChannel[ 3] = @Slot3.TX_29_P;   }
    }
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.TX_9_N; __SlotChannel[ 2] = @Slot3.TX_20_N; __SlotChannel[ 3] = @Slot3.TX_29_N;   }
    }
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.RX_9_P; __SlotChannel[ 2] = @Slot3.RX_20_P; __SlotChannel[ 3] = @Slot3.RX_29_P;   }
    }
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.RX_9_N; __SlotChannel[ 2] = @Slot3.RX_20_N; __SlotChannel[ 3] = @Slot3.RX_29_N;   }
    }
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.TX_10_P; __SlotChannel[ 2] = @Slot3.TX_21_P; __SlotChannel[ 3] = @Slot3.TX_31_P;  }
    }
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.TX_10_N; __SlotChannel[ 2] = @Slot3.TX_21_N; __SlotChannel[ 3] = @Slot3.TX_31_N;  }
    }
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.RX_10_P; __SlotChannel[ 2] = @Slot3.RX_21_P; __SlotChannel[ 3] = @Slot3.RX_31_P;  }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot3.RX_10_N; __SlotChannel[ 2] = @Slot3.RX_21_N; __SlotChannel[ 3] = @Slot3.RX_31_N;  }
    }

    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = SysTrigTx; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }
    __Pin { __Name = SysTrigTx2; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_2; }
    }
    __Pin { __Name = SysTrigBoth; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_3; }
    }

    __MaxSite = 9;
	__SyncToConfig = __True;
}

__AdapterBoard MinMaxConstraintTestLB {
	__Comment = "VSwing and Vod Min/Max Constraint Validation for HSI2x";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_9_P; __SlotChannel[ 3] = @Slot0.TX_17_P; __SlotChannel[ 4] = @Slot0.TX_25_P; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_9_N; __SlotChannel[ 3] = @Slot0.TX_17_N; __SlotChannel[ 4] = @Slot0.TX_25_N; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_9_P; __SlotChannel[ 3] = @Slot0.RX_17_P; __SlotChannel[ 4] = @Slot0.RX_25_P; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_9_N; __SlotChannel[ 3] = @Slot0.RX_17_N; __SlotChannel[ 4] = @Slot0.RX_25_N; }
    }
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_10_P; __SlotChannel[ 3] = @Slot0.TX_18_P; __SlotChannel[ 4] = @Slot0.TX_26_P; }
    }
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_10_N; __SlotChannel[ 3] = @Slot0.TX_18_N; __SlotChannel[ 4] = @Slot0.TX_26_N; }
    }
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_P; __SlotChannel[ 2] = @Slot0.RX_10_P; __SlotChannel[ 3] = @Slot0.RX_18_P; __SlotChannel[ 4] = @Slot0.RX_26_P; }
    }
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_N; __SlotChannel[ 2] = @Slot0.RX_10_N; __SlotChannel[ 3] = @Slot0.RX_18_N; __SlotChannel[ 4] = @Slot0.RX_26_N; }
    }
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_11_P; __SlotChannel[ 3] = @Slot0.TX_19_P; __SlotChannel[ 4] = @Slot0.TX_27_P; }
    }
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_11_N; __SlotChannel[ 3] = @Slot0.TX_19_N; __SlotChannel[ 4] = @Slot0.TX_27_N; }
    }
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_P; __SlotChannel[ 2] = @Slot0.RX_11_P; __SlotChannel[ 3] = @Slot0.RX_19_P; __SlotChannel[ 4] = @Slot0.RX_27_P; }
    }
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_N; __SlotChannel[ 2] = @Slot0.RX_11_N; __SlotChannel[ 3] = @Slot0.RX_19_N; __SlotChannel[ 4] = @Slot0.RX_27_N; }
    }
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_4_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_20_P; __SlotChannel[ 4] = @Slot0.TX_28_P; }
    }
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_4_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_20_N; __SlotChannel[ 4] = @Slot0.TX_28_N; }
    }
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_4_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_20_P; __SlotChannel[ 4] = @Slot0.RX_28_P; }
    }
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_4_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_20_N; __SlotChannel[ 4] = @Slot0.RX_28_N; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_constraint_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_5_P; __SlotChannel[ 2] = @Slot0.TX_13_P; __SlotChannel[ 3] = @Slot0.TX_21_P; __SlotChannel[ 4] = @Slot0.TX_29_P; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_constraint_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_5_N; __SlotChannel[ 2] = @Slot0.TX_13_N; __SlotChannel[ 3] = @Slot0.TX_21_N; __SlotChannel[ 4] = @Slot0.TX_29_N; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_constraint_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_5_P; __SlotChannel[ 2] = @Slot0.RX_13_P; __SlotChannel[ 3] = @Slot0.RX_21_P; __SlotChannel[ 4] = @Slot0.RX_29_P; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_constraint_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_5_N; __SlotChannel[ 2] = @Slot0.RX_13_N; __SlotChannel[ 3] = @Slot0.RX_21_N; __SlotChannel[ 4] = @Slot0.RX_29_N; }
    }
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_constraint_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_14_P; __SlotChannel[ 3] = @Slot0.TX_22_P; __SlotChannel[ 4] = @Slot0.TX_30_P; }
    }
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_constraint_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_14_N; __SlotChannel[ 3] = @Slot0.TX_22_N; __SlotChannel[ 4] = @Slot0.TX_30_N; }
    }
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_constraint_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_14_P; __SlotChannel[ 3] = @Slot0.RX_22_P; __SlotChannel[ 4] = @Slot0.RX_30_P; }
    }
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_constraint_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_14_N; __SlotChannel[ 3] = @Slot0.RX_22_N; __SlotChannel[ 4] = @Slot0.RX_30_N; }
    }
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_15_P; __SlotChannel[ 3] = @Slot0.TX_23_P; __SlotChannel[ 4] = @Slot0.TX_31_P; }
    }
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_15_N; __SlotChannel[ 3] = @Slot0.TX_23_N; __SlotChannel[ 4] = @Slot0.TX_31_N; }
    }
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_P; __SlotChannel[ 2] = @Slot0.RX_15_P; __SlotChannel[ 3] = @Slot0.RX_23_P; __SlotChannel[ 4] = @Slot0.RX_31_P; }
    }
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_N; __SlotChannel[ 2] = @Slot0.RX_15_N; __SlotChannel[ 3] = @Slot0.RX_23_N; __SlotChannel[ 4] = @Slot0.RX_31_N; }
    }
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_16_P; __SlotChannel[ 3] = @Slot0.TX_24_P; __SlotChannel[ 4] = @Slot0.TX_32_P; }
    }
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_16_N; __SlotChannel[ 3] = @Slot0.TX_24_N; __SlotChannel[ 4] = @Slot0.TX_32_N; }
    }
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_P; __SlotChannel[ 2] = @Slot0.RX_16_P; __SlotChannel[ 3] = @Slot0.RX_24_P; __SlotChannel[ 4] = @Slot0.RX_32_P; }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_N; __SlotChannel[ 2] = @Slot0.RX_16_N; __SlotChannel[ 3] = @Slot0.RX_24_N; __SlotChannel[ 4] = @Slot0.RX_32_N; }
    }
    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 4;
	__SyncToConfig = __True;
}

__AdapterBoard MixedSerdesInstrumentsLB {
	__Comment = "Mixed Instrument Validation for HSI2x";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_9_P; __SlotChannel[ 3] = @Slot0.TX_17_P; __SlotChannel[ 4] = @Slot0.TX_25_P; }
    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_9_N; __SlotChannel[ 3] = @Slot0.TX_17_N; __SlotChannel[ 4] = @Slot0.TX_25_N; }
    }
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_9_P; __SlotChannel[ 3] = @Slot0.RX_17_P; __SlotChannel[ 4] = @Slot0.RX_25_P; }
    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_9_N; __SlotChannel[ 3] = @Slot0.RX_17_N; __SlotChannel[ 4] = @Slot0.RX_25_N; }
    }
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_10_P; __SlotChannel[ 3] = @Slot0.TX_18_P; __SlotChannel[ 4] = @Slot0.TX_26_P; }
    }
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_10_N; __SlotChannel[ 3] = @Slot0.TX_18_N; __SlotChannel[ 4] = @Slot0.TX_26_N; }
    }
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_P; __SlotChannel[ 2] = @Slot0.RX_10_P; __SlotChannel[ 3] = @Slot0.RX_18_P; __SlotChannel[ 4] = @Slot0.RX_26_P; }
    }
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_N; __SlotChannel[ 2] = @Slot0.RX_10_N; __SlotChannel[ 3] = @Slot0.RX_18_N; __SlotChannel[ 4] = @Slot0.RX_26_N; }
    }
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_11_P; __SlotChannel[ 3] = @Slot0.TX_20_P; __SlotChannel[ 4] = @Slot0.TX_27_P; }
    }
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_11_N; __SlotChannel[ 3] = @Slot0.TX_20_N; __SlotChannel[ 4] = @Slot0.TX_27_N; }
    }
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_P; __SlotChannel[ 2] = @Slot0.RX_11_P; __SlotChannel[ 3] = @Slot0.RX_20_P; __SlotChannel[ 4] = @Slot0.RX_27_P; }
    }
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_N; __SlotChannel[ 2] = @Slot0.RX_11_N; __SlotChannel[ 3] = @Slot0.RX_20_N; __SlotChannel[ 4] = @Slot0.RX_27_N; }
    }
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_21_P; __SlotChannel[ 4] = @Slot0.TX_28_P; }
    }
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_21_N; __SlotChannel[ 4] = @Slot0.TX_28_N; }
    }
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_21_P; __SlotChannel[ 4] = @Slot0.RX_28_P; }
    }
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_21_N; __SlotChannel[ 4] = @Slot0.RX_28_N; }
    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_14_P; __SlotChannel[ 3] = @Slot0.TX_23_P; __SlotChannel[ 4] = @Slot0.TX_29_P; }
    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_14_N; __SlotChannel[ 3] = @Slot0.TX_23_N; __SlotChannel[ 4] = @Slot0.TX_29_N; }
    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_P; __SlotChannel[ 2] = @Slot0.RX_14_P; __SlotChannel[ 3] = @Slot0.RX_23_P; __SlotChannel[ 4] = @Slot0.RX_29_P; }
    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_N; __SlotChannel[ 2] = @Slot0.RX_14_N; __SlotChannel[ 3] = @Slot0.RX_23_N; __SlotChannel[ 4] = @Slot0.RX_29_N; }
    }
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI1x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_15_P; __SlotChannel[ 3] = @Slot0.TX_24_P; __SlotChannel[ 4] = @Slot0.TX_31_P; }
    }
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI1x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_15_N; __SlotChannel[ 3] = @Slot0.TX_24_N; __SlotChannel[ 4] = @Slot0.TX_31_N; }
    }
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI1x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_P; __SlotChannel[ 2] = @Slot0.RX_15_P; __SlotChannel[ 3] = @Slot0.RX_24_P; __SlotChannel[ 4] = @Slot0.RX_31_P; }
    }
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI1x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_N; __SlotChannel[ 2] = @Slot0.RX_15_N; __SlotChannel[ 3] = @Slot0.RX_24_N; __SlotChannel[ 4] = @Slot0.RX_31_N; }
    }
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSIO" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_15_P; __SlotChannel[ 3] = @Slot0.TX_23_P; __SlotChannel[ 4] = @Slot0.TX_31_P; }
    }
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSIO" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_15_N; __SlotChannel[ 3] = @Slot0.TX_23_N; __SlotChannel[ 4] = @Slot0.TX_31_N; }
    }
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSIO" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_P; __SlotChannel[ 2] = @Slot0.RX_15_P; __SlotChannel[ 3] = @Slot0.RX_23_P; __SlotChannel[ 4] = @Slot0.RX_31_P; }
    }
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSIO" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_N; __SlotChannel[ 2] = @Slot0.RX_15_N; __SlotChannel[ 3] = @Slot0.RX_23_N; __SlotChannel[ 4] = @Slot0.RX_31_N; }
    }
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSIO" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_16_P; __SlotChannel[ 3] = @Slot0.TX_24_P; __SlotChannel[ 4] = @Slot0.TX_32_P; }
    }
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSIO" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_16_N; __SlotChannel[ 3] = @Slot0.TX_24_N; __SlotChannel[ 4] = @Slot0.TX_32_N; }
    }
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSIO" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_P; __SlotChannel[ 2] = @Slot0.RX_16_P; __SlotChannel[ 3] = @Slot0.RX_24_P; __SlotChannel[ 4] = @Slot0.RX_32_P; }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSIO" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_N; __SlotChannel[ 2] = @Slot0.RX_16_N; __SlotChannel[ 3] = @Slot0.RX_24_N; __SlotChannel[ 4] = @Slot0.RX_32_N; }
    }
    __Pin { __Name = dvmPin; __XCoord = (480,0); __Shape = 16; __PinType = my_res_pt;
        __Connection[0] { __Instrument { "DMM34401A,DMM3458A" }; __Resource = shared; __SlotChannel[1] = Slot208.DMM_1; }
    }
    __Pin { __Name = trigpin; __XCoord = (0,0); __Shape = 0; __PinType = my_res_pt; 
	    __Connection[0] { __Instrument { "SYSTRIGOUT" }; __Resource = shared; __SlotChannel[1] = SYSTRIGOUT_1; }
    }

    __MaxSite = 4;
	__SyncToConfig = __True;
}

__AdapterBoard TXOnlyPins {
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_9_P;  __SlotChannel[ 3] = @Slot0.TX_17_P; __SlotChannel[ 4] = @Slot0.TX_25_P; }    }
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_9_N;  __SlotChannel[ 3] = @Slot0.TX_17_N; __SlotChannel[ 4] = @Slot0.TX_25_N; }    }
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_10_P; __SlotChannel[ 3] = @Slot0.TX_18_P; __SlotChannel[ 4] = @Slot0.TX_26_P; }    }
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_10_N; __SlotChannel[ 3] = @Slot0.TX_18_N; __SlotChannel[ 4] = @Slot0.TX_26_N; }    }
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_11_P; __SlotChannel[ 3] = @Slot0.TX_19_P; __SlotChannel[ 4] = @Slot0.TX_27_P; }    }
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_11_N; __SlotChannel[ 3] = @Slot0.TX_19_N; __SlotChannel[ 4] = @Slot0.TX_27_N; }    }
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;      __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_4_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_20_P; __SlotChannel[ 4] = @Slot0.TX_28_P; }    }
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;      __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_4_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_20_N; __SlotChannel[ 4] = @Slot0.TX_28_N; }    }
    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_5_P; __SlotChannel[ 2] = @Slot0.TX_13_P; __SlotChannel[ 3] = @Slot0.TX_21_P; __SlotChannel[ 4] = @Slot0.TX_29_P; }    }
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_5_N; __SlotChannel[ 2] = @Slot0.TX_13_N; __SlotChannel[ 3] = @Slot0.TX_21_N; __SlotChannel[ 4] = @Slot0.TX_29_N; }    }
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_14_P; __SlotChannel[ 3] = @Slot0.TX_22_P; __SlotChannel[ 4] = @Slot0.TX_30_P; }    }
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_14_N; __SlotChannel[ 3] = @Slot0.TX_22_N; __SlotChannel[ 4] = @Slot0.TX_30_N; }    }
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_15_P; __SlotChannel[ 3] = @Slot0.TX_23_P; __SlotChannel[ 4] = @Slot0.TX_31_P; }    }
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_15_N; __SlotChannel[ 3] = @Slot0.TX_23_N; __SlotChannel[ 4] = @Slot0.TX_31_N; }    }
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_16_P; __SlotChannel[ 3] = @Slot0.TX_24_P; __SlotChannel[ 4] = @Slot0.TX_32_P; }    }
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_16_N; __SlotChannel[ 3] = @Slot0.TX_24_N; __SlotChannel[ 4] = @Slot0.TX_32_N; }    }
    __MaxSite = 4;
	__SyncToConfig = __True;
}

__AdapterBoard RXOnlyPins {
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_1_P;  __SlotChannel[ 2] = @Slot0.RX_9_P;  __SlotChannel[ 3] = @Slot0.RX_17_P; __SlotChannel[ 4] = @Slot0.RX_25_P; }    }
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_1_N;  __SlotChannel[ 2] = @Slot0.RX_9_N;  __SlotChannel[ 3] = @Slot0.RX_17_N; __SlotChannel[ 4] = @Slot0.RX_25_N; }    }
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_2_P;  __SlotChannel[ 2] = @Slot0.RX_10_P; __SlotChannel[ 3] = @Slot0.RX_18_P; __SlotChannel[ 4] = @Slot0.RX_26_P; }    }
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_2_N;  __SlotChannel[ 2] = @Slot0.RX_10_N; __SlotChannel[ 3] = @Slot0.RX_18_N; __SlotChannel[ 4] = @Slot0.RX_26_N; }    }
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_3_P;  __SlotChannel[ 2] = @Slot0.RX_11_P; __SlotChannel[ 3] = @Slot0.RX_20_P; __SlotChannel[ 4] = @Slot0.RX_27_P; }    }
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_3_N;  __SlotChannel[ 2] = @Slot0.RX_11_N; __SlotChannel[ 3] = @Slot0.RX_20_N; __SlotChannel[ 4] = @Slot0.RX_27_N; }    }
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;       __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_4_P;  __SlotChannel[ 2] = @Slot0.RX_13_P; __SlotChannel[ 3] = @Slot0.RX_19_P; __SlotChannel[ 4] = @Slot0.RX_30_P; }    }
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;       __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_4_N;  __SlotChannel[ 2] = @Slot0.RX_13_N; __SlotChannel[ 3] = @Slot0.RX_19_N; __SlotChannel[ 4] = @Slot0.RX_30_N; }    }
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_6_P;  __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_21_P; __SlotChannel[ 4] = @Slot0.RX_28_P; }    }
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_6_N;  __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_21_N; __SlotChannel[ 4] = @Slot0.RX_28_N; }    }
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_7_P;  __SlotChannel[ 2] = @Slot0.RX_14_P; __SlotChannel[ 3] = @Slot0.RX_23_P; __SlotChannel[ 4] = @Slot0.RX_29_P; }    }
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_7_N;  __SlotChannel[ 2] = @Slot0.RX_14_N; __SlotChannel[ 3] = @Slot0.RX_23_N; __SlotChannel[ 4] = @Slot0.RX_29_N; }    }
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_8_P;  __SlotChannel[ 2] = @Slot0.RX_15_P; __SlotChannel[ 3] = @Slot0.RX_24_P; __SlotChannel[ 4] = @Slot0.RX_31_P; }    }
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt; __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_8_N;  __SlotChannel[ 2] = @Slot0.RX_15_N; __SlotChannel[ 3] = @Slot0.RX_24_N; __SlotChannel[ 4] = @Slot0.RX_31_N; }    }
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;       __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_5_P;  __SlotChannel[ 2] = @Slot0.RX_16_P; __SlotChannel[ 3] = @Slot0.RX_22_P; __SlotChannel[ 4] = @Slot0.RX_32_P; }    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;       __Connection[0] { __Instrument { "HSI2x" }; __SlotChannel[ 1] = @Slot0.RX_5_N;  __SlotChannel[ 2] = @Slot0.RX_16_N; __SlotChannel[ 3] = @Slot0.RX_22_N; __SlotChannel[ 4] = @Slot0.RX_32_N; }    }
    __MaxSite = 4;
	__SyncToConfig = __True;
}

__PinGroup port1_TXp
{
    __Group = __Expression { __String = "port1_T1p + port1_T2p + port1_T3p + port1_T4p"; }
}
__PinGroup port1_TXn
{
    __Group = __Expression { __String = "port1_T1n + port1_T2n + port1_T3n + port1_T4n"; }
}
__PinGroup port1_RXp
{
    __Group = __Expression { __String = "port1_R1p + port1_R2p + port1_R3p + port1_R4p"; }
}
__PinGroup port1_RXn
{
    __Group = __Expression { __String = "port1_R1n + port1_R2n + port1_R3n + port1_R4n"; }
}
__PinGroup port2_TXp
{
    __Group = __Expression { __String = "port2_T1p + port2_T2p + port2_T3p + port2_T4p"; }
}
__PinGroup port2_TXn
{
    __Group = __Expression { __String = "port2_T1n + port2_T2n + port2_T3n + port2_T4n"; }
}
__PinGroup port2_RXp
{
    __Group = __Expression { __String = "port2_R1p + port2_R2p + port2_R3p + port2_R4p"; }
}
__PinGroup port2_RXn
{
    __Group = __Expression { __String = "port2_R1n + port2_R2n + port2_R3n + port2_R4n"; }
}
__PinGroup port1_TX
{
    __Group = __Expression { __String = "port1_TXp + port1_TXn"; }
}
__PinGroup port1_RX
{
    __Group = __Expression { __String = "port1_RXp + port1_RXn"; }
}
__PinGroup port2_TX
{
    __Group = __Expression { __String = "port2_TXp + port2_TXn"; }
}
__PinGroup port2_RX
{
    __Group = __Expression { __String = "port2_RXp + port2_RXn"; }
}
__PinGroup AllPort1
{
    __Group = __Expression { __String = "port1_TX + port1_RX"; }
}
__PinGroup AllPort2
{
    __Group = __Expression { __String = "port2_TX + port2_RX"; }
}
__PinGroup All_TXp
{
    __Group = __Expression { __String = "port1_TXp + port2_TXp"; }
}
__PinGroup All_TXn
{
    __Group = __Expression { __String = "port1_TXn + port2_TXn"; }
}
__PinGroup All_TX
{
    __Group = __Expression { __String = "port1_TX + port2_TX"; }
}
__PinGroup All_RXp
{
    __Group = __Expression { __String = "port1_RXp + port2_RXp"; }
}
__PinGroup All_RXn
{
    __Group = __Expression { __String = "port1_RXn + port2_RXn"; }
}
__PinGroup All_RX
{
    __Group = __Expression { __String = "port1_RX + port2_RX"; }
}
__PinGroup AllPins
{
    __Group = __Expression { __String = "All_TX + All_RX"; }
}

__AdapterBoard FanOutTestLB {
	__Comment = "Fanout Test LoadBoard";

    __Pin { __Name = Pin_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P;  __SlotChannel[ 2] = @Slot1.TX_1_P; __SlotChannel[ 3] = @Slot2.TX_1_P;}
    }
    __Pin { __Name = Pin_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_N;  __SlotChannel[ 2] = @Slot1.TX_1_N; __SlotChannel[ 3] = @Slot2.TX_1_N;}
    }
    __Pin { __Name = Pin_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_P;  __SlotChannel[ 2] = @Slot1.RX_1_P; __SlotChannel[ 3] = @Slot2.RX_1_P;}
    }
    __Pin { __Name = Pin_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_1_N;  __SlotChannel[ 2] = @Slot1.RX_1_N; __SlotChannel[ 3] = @Slot2.RX_1_N;}
    }
    __Pin { __Name = Pin_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_P;  __SlotChannel[ 2] = @Slot1.TX_2_P; __SlotChannel[ 3] = @Slot2.TX_2_P;}
    }
    __Pin { __Name = Pin_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_2_N;  __SlotChannel[ 2] = @Slot1.TX_2_N; __SlotChannel[ 3] = @Slot2.TX_2_N;}
    }
    __Pin { __Name = Pin_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_P;  __SlotChannel[ 2] = @Slot1.RX_2_P; __SlotChannel[ 3] = @Slot2.RX_2_P;}
    }
    __Pin { __Name = Pin_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_2_N;  __SlotChannel[ 2] = @Slot1.RX_2_N; __SlotChannel[ 3] = @Slot2.RX_2_N;}
    }
    __Pin { __Name = Pin_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_P;  __SlotChannel[ 2] = @Slot1.TX_3_P; __SlotChannel[ 3] = @Slot2.TX_3_P;}
    }
    __Pin { __Name = Pin_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_3_N;  __SlotChannel[ 2] = @Slot1.TX_3_N; __SlotChannel[ 3] = @Slot2.TX_3_N;}
    }
    __Pin { __Name = Pin_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_P;  __SlotChannel[ 2] = @Slot1.RX_3_P; __SlotChannel[ 3] = @Slot2.RX_3_P;}
    }
    __Pin { __Name = Pin_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_3_N;  __SlotChannel[ 2] = @Slot1.RX_3_N; __SlotChannel[ 3] = @Slot2.RX_3_N;}
    }
    __Pin { __Name = Pin_T6p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_P;  __SlotChannel[ 2] = @Slot1.TX_6_P; __SlotChannel[ 3] = @Slot2.TX_6_P;}
    }
    __Pin { __Name = Pin_T6n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_6_N;  __SlotChannel[ 2] = @Slot1.TX_6_N; __SlotChannel[ 3] = @Slot2.TX_6_N;}
    }
    __Pin { __Name = Pin_R6p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_P;  __SlotChannel[ 2] = @Slot1.RX_6_P; __SlotChannel[ 3] = @Slot2.RX_6_P;}
    }
    __Pin { __Name = Pin_R6n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_6_N;  __SlotChannel[ 2] = @Slot1.RX_6_N; __SlotChannel[ 3] = @Slot2.RX_6_N;}
    }
    __Pin { __Name = Pin_T7p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P;  __SlotChannel[ 2] = @Slot1.TX_7_P; __SlotChannel[ 3] = @Slot2.TX_7_P;}
    }
    __Pin { __Name = Pin_T7n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_N;  __SlotChannel[ 2] = @Slot1.TX_7_N; __SlotChannel[ 3] = @Slot2.TX_7_N;}
    }
    __Pin { __Name = Pin_R7p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_P;  __SlotChannel[ 2] = @Slot1.RX_7_P; __SlotChannel[ 3] = @Slot2.RX_7_P;}
    }
    __Pin { __Name = Pin_R7n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_7_N;  __SlotChannel[ 2] = @Slot1.RX_7_N; __SlotChannel[ 3] = @Slot2.RX_7_N;}
    }
    __Pin { __Name = Pin_T8p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_P;  __SlotChannel[ 2] = @Slot1.TX_8_P; __SlotChannel[ 3] = @Slot2.TX_8_P;}
    }
    __Pin { __Name = Pin_T8n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_8_N;  __SlotChannel[ 2] = @Slot1.TX_8_N; __SlotChannel[ 3] = @Slot2.TX_8_N;}
    }
    __Pin { __Name = Pin_R8p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_P;  __SlotChannel[ 2] = @Slot1.RX_8_P; __SlotChannel[ 3] = @Slot2.RX_8_P;}
    }
    __Pin { __Name = Pin_R8n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_8_N;  __SlotChannel[ 2] = @Slot1.RX_8_N; __SlotChannel[ 3] = @Slot2.RX_8_N;}
    }
    __Pin { __Name = Pin_T9p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_P;  __SlotChannel[ 2] = @Slot1.TX_9_P; __SlotChannel[ 3] = @Slot2.TX_9_P;}
    }
    __Pin { __Name = Pin_T9n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_9_N;  __SlotChannel[ 2] = @Slot1.TX_9_N; __SlotChannel[ 3] = @Slot2.TX_9_N;}
    }
    __Pin { __Name = Pin_R9p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_P;  __SlotChannel[ 2] = @Slot1.RX_9_P; __SlotChannel[ 3] = @Slot2.RX_9_P;}
    }
    __Pin { __Name = Pin_R9n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_9_N;  __SlotChannel[ 2] = @Slot1.RX_9_N; __SlotChannel[ 3] = @Slot2.RX_9_N;}
    }
    __Pin { __Name = Pin_T10p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_10_P;  __SlotChannel[ 2] = @Slot1.TX_10_P; __SlotChannel[ 3] = @Slot2.TX_10_P;}
    }
    __Pin { __Name = Pin_T10n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_10_N;  __SlotChannel[ 2] = @Slot1.TX_10_N; __SlotChannel[ 3] = @Slot2.TX_10_N;}
    }
    __Pin { __Name = Pin_R10p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_10_P;  __SlotChannel[ 2] = @Slot1.RX_10_P; __SlotChannel[ 3] = @Slot2.RX_10_P;}
    }
    __Pin { __Name = Pin_R10n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_10_N;  __SlotChannel[ 2] = @Slot1.RX_10_N; __SlotChannel[ 3] = @Slot2.RX_10_N;}
    }
    __Pin { __Name = Pin_T11p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_11_P;  __SlotChannel[ 2] = @Slot1.TX_11_P; __SlotChannel[ 3] = @Slot2.TX_11_P;}
    }
    __Pin { __Name = Pin_T11n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_11_N;  __SlotChannel[ 2] = @Slot1.TX_11_N; __SlotChannel[ 3] = @Slot2.TX_11_N;}
    }
    __Pin { __Name = Pin_R11p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_11_P;  __SlotChannel[ 2] = @Slot1.RX_11_P; __SlotChannel[ 3] = @Slot2.RX_11_P;}
    }
    __Pin { __Name = Pin_R11n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_11_N;  __SlotChannel[ 2] = @Slot1.RX_11_N; __SlotChannel[ 3] = @Slot2.RX_11_N;}
    }
    __Pin { __Name = Pin_T12p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_12_P;  __SlotChannel[ 2] = @Slot1.TX_12_P; __SlotChannel[ 3] = @Slot2.TX_12_P;}
    }
    __Pin { __Name = Pin_T12n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_12_N;  __SlotChannel[ 2] = @Slot1.TX_12_N; __SlotChannel[ 3] = @Slot2.TX_12_N;}
    }
    __Pin { __Name = Pin_R12p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_12_P;  __SlotChannel[ 2] = @Slot1.RX_12_P; __SlotChannel[ 3] = @Slot2.RX_12_P;}
    }
    __Pin { __Name = Pin_R12n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_12_N;  __SlotChannel[ 2] = @Slot1.RX_12_N; __SlotChannel[ 3] = @Slot2.RX_12_N;}
    }
    __Pin { __Name = Pin_T14p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_14_P;  __SlotChannel[ 2] = @Slot1.TX_14_P; __SlotChannel[ 3] = @Slot2.TX_14_P;}
    }
    __Pin { __Name = Pin_T14n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_14_N;  __SlotChannel[ 2] = @Slot1.TX_14_N; __SlotChannel[ 3] = @Slot2.TX_14_N;}
    }
    __Pin { __Name = Pin_R14p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_14_P;  __SlotChannel[ 2] = @Slot1.RX_14_P; __SlotChannel[ 3] = @Slot2.RX_14_P;}
    }
    __Pin { __Name = Pin_R14n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_14_N;  __SlotChannel[ 2] = @Slot1.RX_14_N; __SlotChannel[ 3] = @Slot2.RX_14_N;}
    }
    __Pin { __Name = Pin_T15p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_15_P;  __SlotChannel[ 2] = @Slot1.TX_15_P; __SlotChannel[ 3] = @Slot2.TX_15_P;}
    }
    __Pin { __Name = Pin_T15n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_15_N;  __SlotChannel[ 2] = @Slot1.TX_15_N; __SlotChannel[ 3] = @Slot2.TX_15_N;}
    }
    __Pin { __Name = Pin_R15p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_15_P;  __SlotChannel[ 2] = @Slot1.RX_15_P; __SlotChannel[ 3] = @Slot2.RX_15_P;}
    }
    __Pin { __Name = Pin_R15n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_15_N;  __SlotChannel[ 2] = @Slot1.RX_15_N; __SlotChannel[ 3] = @Slot2.RX_15_N;}
    }


    __Pin { __Name = Pin_T17p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_17_P;  __SlotChannel[ 2] = @Slot1.TX_17_P; __SlotChannel[ 3] = @Slot2.TX_17_P;}
    }
    __Pin { __Name = Pin_T17n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_17_N;  __SlotChannel[ 2] = @Slot1.TX_17_N; __SlotChannel[ 3] = @Slot2.TX_17_N;}
    }
    __Pin { __Name = Pin_R17p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_17_P;  __SlotChannel[ 2] = @Slot1.RX_17_P; __SlotChannel[ 3] = @Slot2.RX_17_P;}
    }
    __Pin { __Name = Pin_R17n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_17_N;  __SlotChannel[ 2] = @Slot1.RX_17_N; __SlotChannel[ 3] = @Slot2.RX_17_N;}
    }
    __Pin { __Name = Pin_T18p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_18_P;  __SlotChannel[ 2] = @Slot1.TX_18_P; __SlotChannel[ 3] = @Slot2.TX_18_P;}
    }
    __Pin { __Name = Pin_T18n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_18_N;  __SlotChannel[ 2] = @Slot1.TX_18_N; __SlotChannel[ 3] = @Slot2.TX_18_N;}
    }
    __Pin { __Name = Pin_R18p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_18_P;  __SlotChannel[ 2] = @Slot1.RX_18_P; __SlotChannel[ 3] = @Slot2.RX_18_P;}
    }
    __Pin { __Name = Pin_R18n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_18_N;  __SlotChannel[ 2] = @Slot1.RX_18_N; __SlotChannel[ 3] = @Slot2.RX_18_N;}
    }
    __Pin { __Name = Pin_T20p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_20_P;  __SlotChannel[ 2] = @Slot1.TX_20_P; __SlotChannel[ 3] = @Slot2.TX_20_P;}
    }
    __Pin { __Name = Pin_T20n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_20_N;  __SlotChannel[ 2] = @Slot1.TX_20_N; __SlotChannel[ 3] = @Slot2.TX_20_N;}
    }
    __Pin { __Name = Pin_R20p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_20_P;  __SlotChannel[ 2] = @Slot1.RX_20_P; __SlotChannel[ 3] = @Slot2.RX_20_P;}
    }
    __Pin { __Name = Pin_R20n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_20_N;  __SlotChannel[ 2] = @Slot1.RX_20_N; __SlotChannel[ 3] = @Slot2.RX_20_N;}
    }
    __Pin { __Name = Pin_T21p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_21_P;  __SlotChannel[ 2] = @Slot1.TX_21_P; __SlotChannel[ 3] = @Slot2.TX_21_P;}
    }
    __Pin { __Name = Pin_T21n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_21_N;  __SlotChannel[ 2] = @Slot1.TX_21_N; __SlotChannel[ 3] = @Slot2.TX_21_N;}
    }
    __Pin { __Name = Pin_R21p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_21_P;  __SlotChannel[ 2] = @Slot1.RX_21_P; __SlotChannel[ 3] = @Slot2.RX_21_P;}
    }
    __Pin { __Name = Pin_R21n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_21_N;  __SlotChannel[ 2] = @Slot1.RX_21_N; __SlotChannel[ 3] = @Slot2.RX_21_N;}
    }
    __Pin { __Name = Pin_T23p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_23_P;  __SlotChannel[ 2] = @Slot1.TX_23_P; __SlotChannel[ 3] = @Slot2.TX_23_P;}
    }
    __Pin { __Name = Pin_T23n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_23_N;  __SlotChannel[ 2] = @Slot1.TX_23_N; __SlotChannel[ 3] = @Slot2.TX_23_N;}
    }
    __Pin { __Name = Pin_R23p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_23_P;  __SlotChannel[ 2] = @Slot1.RX_23_P; __SlotChannel[ 3] = @Slot2.RX_23_P;}
    }
    __Pin { __Name = Pin_R23n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_23_N;  __SlotChannel[ 2] = @Slot1.RX_23_N; __SlotChannel[ 3] = @Slot2.RX_23_N;}
    }
    __Pin { __Name = Pin_T24p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_24_P;  __SlotChannel[ 2] = @Slot1.TX_24_P; __SlotChannel[ 3] = @Slot2.TX_24_P;}
    }
    __Pin { __Name = Pin_T24n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_24_N;  __SlotChannel[ 2] = @Slot1.TX_24_N; __SlotChannel[ 3] = @Slot2.TX_24_N;}
    }
    __Pin { __Name = Pin_R24p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_24_P;  __SlotChannel[ 2] = @Slot1.RX_24_P; __SlotChannel[ 3] = @Slot2.RX_24_P;}
    }
    __Pin { __Name = Pin_R24n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_24_N;  __SlotChannel[ 2] = @Slot1.RX_24_N; __SlotChannel[ 3] = @Slot2.RX_24_N;}
    }
    __Pin { __Name = Pin_T25p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_25_P;  __SlotChannel[ 2] = @Slot1.TX_25_P; __SlotChannel[ 3] = @Slot2.TX_25_P;}
    }
    __Pin { __Name = Pin_T25n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_25_N;  __SlotChannel[ 2] = @Slot1.TX_25_N; __SlotChannel[ 3] = @Slot2.TX_25_N;}
    }
    __Pin { __Name = Pin_R25p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_25_P;  __SlotChannel[ 2] = @Slot1.RX_25_P; __SlotChannel[ 3] = @Slot2.RX_25_P;}
    }
    __Pin { __Name = Pin_R25n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_25_N;  __SlotChannel[ 2] = @Slot1.RX_25_N; __SlotChannel[ 3] = @Slot2.RX_25_N;}
    }
    __Pin { __Name = Pin_T26p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_26_P;  __SlotChannel[ 2] = @Slot1.TX_26_P; __SlotChannel[ 3] = @Slot2.TX_26_P;}
    }
    __Pin { __Name = Pin_T26n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_26_N;  __SlotChannel[ 2] = @Slot1.TX_26_N; __SlotChannel[ 3] = @Slot2.TX_26_N;}
    }
    __Pin { __Name = Pin_R26p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_26_P;  __SlotChannel[ 2] = @Slot1.RX_26_P; __SlotChannel[ 3] = @Slot2.RX_26_P;}
    }
    __Pin { __Name = Pin_R26n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_26_N;  __SlotChannel[ 2] = @Slot1.RX_26_N; __SlotChannel[ 3] = @Slot2.RX_26_N;}
    }
    __Pin { __Name = Pin_T27p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_27_P;  __SlotChannel[ 2] = @Slot1.TX_27_P; __SlotChannel[ 3] = @Slot2.TX_27_P;}
    }
    __Pin { __Name = Pin_T27n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_27_N;  __SlotChannel[ 2] = @Slot1.TX_27_N; __SlotChannel[ 3] = @Slot2.TX_27_N;}
    }
    __Pin { __Name = Pin_R27p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_27_P;  __SlotChannel[ 2] = @Slot1.RX_27_P; __SlotChannel[ 3] = @Slot2.RX_27_P;}
    }
    __Pin { __Name = Pin_R27n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_27_N;  __SlotChannel[ 2] = @Slot1.RX_27_N; __SlotChannel[ 3] = @Slot2.RX_27_N;}
    }
    __Pin { __Name = Pin_T28p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_28_P;  __SlotChannel[ 2] = @Slot1.TX_28_P; __SlotChannel[ 3] = @Slot2.TX_28_P;}
    }
    __Pin { __Name = Pin_T28n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_28_N;  __SlotChannel[ 2] = @Slot1.TX_28_N; __SlotChannel[ 3] = @Slot2.TX_28_N;}
    }
    __Pin { __Name = Pin_R28p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_28_P;  __SlotChannel[ 2] = @Slot1.RX_28_P; __SlotChannel[ 3] = @Slot2.RX_28_P;}
    }
    __Pin { __Name = Pin_R28n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_28_N;  __SlotChannel[ 2] = @Slot1.RX_28_N; __SlotChannel[ 3] = @Slot2.RX_28_N;}
    }
    __Pin { __Name = Pin_T29p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_29_P;  __SlotChannel[ 2] = @Slot1.TX_29_P; __SlotChannel[ 3] = @Slot2.TX_29_P;}
    }
    __Pin { __Name = Pin_T29n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_29_N;  __SlotChannel[ 2] = @Slot1.TX_29_N; __SlotChannel[ 3] = @Slot2.TX_29_N;}
    }
    __Pin { __Name = Pin_R29p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_29_P;  __SlotChannel[ 2] = @Slot1.RX_29_P; __SlotChannel[ 3] = @Slot2.RX_29_P;}
    }
    __Pin { __Name = Pin_R29n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_29_N;  __SlotChannel[ 2] = @Slot1.RX_29_N; __SlotChannel[ 3] = @Slot2.RX_29_N;}
    }
    __Pin { __Name = Pin_T31p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_31_P;  __SlotChannel[ 2] = @Slot1.TX_31_P; __SlotChannel[ 3] = @Slot2.TX_31_P;}
    }
    __Pin { __Name = Pin_T31n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_31_N;  __SlotChannel[ 2] = @Slot1.TX_31_N; __SlotChannel[ 3] = @Slot2.TX_31_N;}
    }
    __Pin { __Name = Pin_R31p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_31_P;  __SlotChannel[ 2] = @Slot1.RX_31_P; __SlotChannel[ 3] = @Slot2.RX_31_P;}
    }
    __Pin { __Name = Pin_R31n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.RX_31_N;  __SlotChannel[ 2] = @Slot1.RX_31_N; __SlotChannel[ 3] = @Slot2.RX_31_N;}
    }

    __MaxSite = 3;
    __SyncToConfig = __True;
}

__PinGroup Fanout_Port1_TXp
{
    __Group = __Expression { __String = "Pin_T1p + Pin_T2p + Pin_T3p + Pin_T6p + Pin_T7p + Pin_T8p + Pin_T9p + Pin_T10p + Pin_T11p + Pin_T12p + Pin_T14p + Pin_T15p"; }
}
__PinGroup Fanout_Port1_TXn
{
    __Group = __Expression { __String = "Pin_T1n + Pin_T2n + Pin_T3n + Pin_T6n + Pin_T7n + Pin_T8n + Pin_T9n + Pin_T10n + Pin_T11n + Pin_T12n + Pin_T14n + Pin_T15n"; }
}

__PinGroup Fanout_Port1_RXp
{
    __Group = __Expression { __String = "Pin_R1p + Pin_R2p + Pin_R3p + Pin_R6p + Pin_R7p + Pin_R8p + Pin_R9p + Pin_R10p + Pin_R11p + Pin_R12p + Pin_R14p + Pin_R15p"; }
}

__PinGroup Fanout_Port1_RXn
{
    __Group = __Expression { __String = "Pin_R1n + Pin_R2n + Pin_R3n + Pin_R6n + Pin_R7n + Pin_R8n + Pin_R9n + Pin_R10n + Pin_R11n + Pin_R12n + Pin_R14n + Pin_R15n"; }
}

__PinGroup Fanout_Port2_TXp
{
    __Group = __Expression { __String = "Pin_T17p + Pin_T18p + Pin_T20p + Pin_T21p + Pin_T23p + Pin_T24p + Pin_T25p + Pin_T26p + Pin_T27p + Pin_T28p + Pin_T29p + Pin_T31p"; }
}

__PinGroup Fanout_Port2_TXn
{
    __Group = __Expression { __String = "Pin_T17n + Pin_T18n + Pin_T20n + Pin_T21n + Pin_T23n + Pin_T24n + Pin_T25n + Pin_T26n + Pin_T27n + Pin_T28n + Pin_T29n + Pin_T31n"; }
}

__PinGroup Fanout_Port2_RXp
{
    __Group = __Expression { __String = "Pin_R17p + Pin_R18p + Pin_R20p + Pin_R21p + Pin_R23p + Pin_R24p + Pin_R25p + Pin_R26p + Pin_R27p + Pin_R28p + Pin_R29p + Pin_R31p"; }
}

__PinGroup Fanout_Port2_RXn
{
    __Group = __Expression { __String = "Pin_R17n + Pin_R18n + Pin_R20n + Pin_R21n + Pin_R23n + Pin_R24n + Pin_R25n + Pin_R26n + Pin_R27n + Pin_R28n + Pin_R29n + Pin_R31n"; }
}

__PinGroup Fanout_Port1_TX
{
    __Group = __Expression { __String = "Fanout_Port1_TXp + Fanout_Port1_TXn"; }
}
__PinGroup Fanout_Port1_RX
{
    __Group = __Expression { __String = "Fanout_Port1_RXp + Fanout_Port1_RXn"; }
}
__PinGroup Fanout_Port1
{
    __Group = __Expression { __String = "Fanout_Port1_TX + Fanout_Port1_RX"; }
}

__PinGroup Fanout_Port2_TX
{
    __Group = __Expression { __String = "Fanout_Port2_TXp + Fanout_Port2_TXn"; }
}
__PinGroup Fanout_Port2_RX
{
    __Group = __Expression { __String = "Fanout_Port2_RXp + Fanout_Port2_RXn"; }
}
__PinGroup Fanout_Port2
{
    __Group = __Expression { __String = "Fanout_Port2_TX + Fanout_Port2_RX"; }
}
__PinGroup Fanout_TXp
{
    __Group = __Expression { __String = "Fanout_Port1_TXp + Fanout_Port2_TXp"; }
}
__PinGroup Fanout_TXn
{
    __Group = __Expression { __String = "Fanout_Port1_TXn + Fanout_Port2_TXn"; }
}
__PinGroup Fanout_TX
{
    __Group = __Expression { __String = "Fanout_TXp + Fanout_TXn"; }
}
__PinGroup Fanout_RXp
{
    __Group = __Expression { __String = "Fanout_Port1_RXp + Fanout_Port2_RXp"; }
}
__PinGroup Fanout_RXn
{
    __Group = __Expression { __String = "Fanout_Port1_RXn + Fanout_Port2_RXn"; }
}
__PinGroup Fanout_RX
{
    __Group = __Expression { __String = "Fanout_RXp + Fanout_RXn"; }
}
__PinGroup Fanout_All
{
    __Group = __Expression { __String = "Fanout_TX + Fanout_RX"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb;
    __Flow = SerdesFlow;
}
__Flow SerdesFlow {
    OnStart = SerdesFlow_OnStart;
}
__SubFlow SerdesFlow_OnStart {
    __TestGroup BasicSerdesTests {
        __XCoord = (162,43);
        __Port[0] {
            __PortPosition = 99;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __SpecPairs {
            ACSpec = __Expression { __String = "ACSpec.Cat1"; __Type = INTEGER; }
        }
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Mask[0] = ACMask;
            __Entry[0] = MinMaxDataRateSetup;
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = BasicSerdesTests;
    __PortConnections {
    }
}
__Mask ACMask {
    tdata_rate = Typ;
}
__Spec ACSpec {
    __Category Cat1 {
        tdata_rate = "11500MHz";
    }
    __ParamGlobals {
        tdata_rate { __Type = Hz; }
    }
}
__Axis DataRateAxis {
    __NumberSteps = __Expression { __String = "12801"; }
    __ExpressionVariance {
        __Start = __Expression { __String = "0MHz"; }
        __Stop = __Expression { __String = "12801MHz"; }
        __SendTo "tdata_rate";
    }
}
__PatternSetup FanOutX2Setup {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "Fanout_All"; __Type = PIN; }
            __T0 = __Expression { __String = "3100.0MHz"; __Type = ANY_REAL; }
        }
    }
}
__PatternSetup FanOutX4Setup {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "Fanout_All"; __Type = PIN; }
            __T0 = __Expression { __String = "6300.0MHz"; __Type = ANY_REAL; }
        }
    }
}
__PatternSetup FanOutX8Setup {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "Fanout_All"; __Type = PIN; }
            __T0 = __Expression { __String = "10000.0MHz"; __Type = ANY_REAL; }
        }
    }
}
__PatternSetup MinMaxDataRateSetup {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "tdata_rate"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PrbsBasicSetup {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "1200.0MHz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PSetup1 {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "port1_T1p"; __Type = PIN; }
            __T0 = __Expression { __String = "5678.9MHz"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row1 {
            __Pins = __Expression { __String = "port2_T1p"; __Type = PIN; }
            __T0 = __Expression { __String = "5679.0MHz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PSetup2 {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "port1_T1p"; __Type = PIN; }
            __T0 = __Expression { __String = "12.4320GHz"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row1 {
            __Pins = __Expression { __String = "port2_T1p"; __Type = PIN; }
            __T0 = __Expression { __String = "12.8GHz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PatSetupRx {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "port1_RXp"; __Type = PIN; }
            __T0 = __Expression { __String = "3000MHz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PatSetup_3G {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "3000.0MHz"; __Type = ANY_REAL; }
        }
    }
}

__SyncTable SerdesSyncTable {
    __SyncRow SysTrigTxRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SysTrigTx"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "port1_T1p"; __Type = PIN; }
    }
    __SyncRow SysTrigTx2Ref {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SysTrigTx2"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "port2_T1p"; __Type = PIN; }
    }
    __SyncRow SysTrigBothRef {
        __SyncType = __Expression { __String = "SyncType:Pin"; __Type = SyncType:; }
        __SourcePin = __Expression { __String = "SysTrigBoth"; __Type = PIN; }
        __DestinationPins = __Expression { __String = "AllPins"; __Type = PIN; }
    }
}

__Levels Levels1 {
    __Column[0] {
        __LevelsColumnType = __SerDesType;
        __Title = lv_norm1;
        __Group = __Expression { __String = "AllPins"; }
        Vswing = __Expression { __String = "0.58V"; }
        Vcom = __Expression { __String = "0.50V"; }
        Vod = __Expression { __String = "0.42V"; }
        Emphasis = __Expression { __String = "45%"; }
        Equalization = __Expression { __String = "90%"; }
    }
}

