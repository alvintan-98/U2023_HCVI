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
/*                                                                                                               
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
*/
    __MaxSite = 9;
    __SyncToConfig = __True;
}

__AdapterBoard my_lb_License_8_lanes {
	__Comment = "Used for Jitter & DriveOffset tests";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P;    
		__SlotChannel[ 2] = @Slot1.TX_1_P;    
		__SlotChannel[ 3] = @Slot2.TX_1_P;    } 
    }                                                                                                    
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_1_N;    
		__SlotChannel[ 2] = @Slot1.TX_1_N;    
		__SlotChannel[ 3] = @Slot2.TX_1_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_1_P;    
		__SlotChannel[ 2] = @Slot1.RX_1_P;    
		__SlotChannel[ 3] = @Slot2.RX_1_P;    }
    }                                                                                                                                       
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_1_N;    
		__SlotChannel[ 2] = @Slot1.RX_1_N;    
		__SlotChannel[ 3] = @Slot2.RX_1_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_2_P;    
		__SlotChannel[ 2] = @Slot1.TX_2_P;    
		__SlotChannel[ 3] = @Slot2.TX_2_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_2_N;    
		__SlotChannel[ 2] = @Slot1.TX_2_N;    
		__SlotChannel[ 3] = @Slot2.TX_2_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_2_P;    
		__SlotChannel[ 2] = @Slot1.RX_2_P;    
		__SlotChannel[ 3] = @Slot2.RX_2_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_2_N;    
		__SlotChannel[ 2] = @Slot1.RX_2_N;    
		__SlotChannel[ 3] = @Slot2.RX_2_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_3_P;    
		__SlotChannel[ 2] = @Slot1.TX_3_P;    
		__SlotChannel[ 3] = @Slot2.TX_3_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_3_N;    
		__SlotChannel[ 2] = @Slot1.TX_3_N;    
		__SlotChannel[ 3] = @Slot2.TX_3_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_3_P;    
		__SlotChannel[ 2] = @Slot1.RX_3_P;    
		__SlotChannel[ 3] = @Slot2.RX_3_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_3_N;    
		__SlotChannel[ 2] = @Slot1.RX_3_N;    
		__SlotChannel[ 3] = @Slot2.RX_3_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_6_P;    
		__SlotChannel[ 2] = @Slot1.TX_6_P;    
		__SlotChannel[ 3] = @Slot2.TX_6_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_6_N;    
		__SlotChannel[ 2] = @Slot1.TX_6_N;    
		__SlotChannel[ 3] = @Slot2.TX_6_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_6_P;    
		__SlotChannel[ 2] = @Slot1.RX_6_P;    
		__SlotChannel[ 3] = @Slot2.RX_6_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_6_N;    
		__SlotChannel[ 2] = @Slot1.RX_6_N;    
		__SlotChannel[ 3] = @Slot2.RX_6_N;    }
    }

    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P;    
		__SlotChannel[ 2] = @Slot1.TX_7_P;    
		__SlotChannel[ 3] = @Slot2.TX_7_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_7_N;    
		__SlotChannel[ 2] = @Slot1.TX_7_N;    
		__SlotChannel[ 3] = @Slot2.TX_7_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_7_P;    
		__SlotChannel[ 2] = @Slot1.RX_7_P;    
		__SlotChannel[ 3] = @Slot2.RX_7_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_7_N;    
		__SlotChannel[ 2] = @Slot1.RX_7_N;    
		__SlotChannel[ 3] = @Slot2.RX_7_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_8_P;    
		__SlotChannel[ 2] = @Slot1.TX_8_P;    
		__SlotChannel[ 3] = @Slot2.TX_8_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_8_N;    
		__SlotChannel[ 2] = @Slot1.TX_8_N;    
		__SlotChannel[ 3] = @Slot2.TX_8_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_8_P;    
		__SlotChannel[ 2] = @Slot1.RX_8_P;    
		__SlotChannel[ 3] = @Slot2.RX_8_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_8_N;    
		__SlotChannel[ 2] = @Slot1.RX_8_N;    
		__SlotChannel[ 3] = @Slot2.RX_8_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_9_P;    
		__SlotChannel[ 2] = @Slot1.TX_9_P;    
		__SlotChannel[ 3] = @Slot2.TX_9_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_9_N;    
		__SlotChannel[ 2] = @Slot1.TX_9_N;    
		__SlotChannel[ 3] = @Slot2.TX_9_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_9_P;    
		__SlotChannel[ 2] = @Slot1.RX_9_P;    
		__SlotChannel[ 3] = @Slot2.RX_9_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_9_N;    
		__SlotChannel[ 2] = @Slot1.RX_9_N;    
		__SlotChannel[ 3] = @Slot2.RX_9_N;    }
    }                                                                                                                      
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_10_P;   
		__SlotChannel[ 2] = @Slot1.TX_10_P;   
		__SlotChannel[ 3] = @Slot2.TX_10_P;   }
    }                                                                                                                       
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_10_N;   
		__SlotChannel[ 2] = @Slot1.TX_10_N;   
		__SlotChannel[ 3] = @Slot2.TX_10_N;   }
    }
/*                                                                                                                       
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_10_P;   
		__SlotChannel[ 2] = @Slot1.RX_10_P;   
		__SlotChannel[ 3] = @Slot2.RX_10_P;   }
    }                                                                                                                       
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_10_N;   
		__SlotChannel[ 2] = @Slot1.RX_10_N;   
		__SlotChannel[ 3] = @Slot2.RX_10_N;   }
    }
*/
    __MaxSite = 3;
    __SyncToConfig = __True;
}
                                                                                      
__AdapterBoard my_lb_License_16_lanes {
	__Comment = "Used for Lane, Speed tests";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_11_P;   
		__SlotChannel[ 3] = @Slot1.TX_1_P; __SlotChannel[ 4] = @Slot1.TX_11_P;   
		__SlotChannel[ 5] = @Slot2.TX_1_P; __SlotChannel[ 6] = @Slot2.TX_11_P;   } 
    }                                                                                          
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_11_N;   
		__SlotChannel[ 3] = @Slot1.TX_1_N; __SlotChannel[ 4] = @Slot1.TX_11_N;   
		__SlotChannel[ 5] = @Slot2.TX_1_N; __SlotChannel[ 6] = @Slot2.TX_11_N;   }
    }                                                                                          
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_11_P;   
		__SlotChannel[ 3] = @Slot1.RX_1_P; __SlotChannel[ 4] = @Slot1.RX_11_P;   
		__SlotChannel[ 5] = @Slot2.RX_1_P; __SlotChannel[ 6] = @Slot2.RX_11_P;   }
    }                                                                                          
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_11_N;   
		__SlotChannel[ 3] = @Slot1.RX_1_N; __SlotChannel[ 4] = @Slot1.RX_11_N;   
		__SlotChannel[ 5] = @Slot2.RX_1_N; __SlotChannel[ 6] = @Slot2.RX_11_N;   }
    }                                                                                          
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_12_P;   
		__SlotChannel[ 3] = @Slot1.TX_2_P; __SlotChannel[ 4] = @Slot1.TX_12_P;   
		__SlotChannel[ 5] = @Slot2.TX_2_P; __SlotChannel[ 6] = @Slot2.TX_12_P;   }
    }                                                                                          
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_12_N;   
		__SlotChannel[ 3] = @Slot1.TX_2_N; __SlotChannel[ 4] = @Slot1.TX_12_N;   
		__SlotChannel[ 5] = @Slot2.TX_2_N; __SlotChannel[ 6] = @Slot2.TX_12_N;   }
    }                                                                                          
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_2_P; __SlotChannel[ 2] = @Slot0.RX_12_P;   
		__SlotChannel[ 3] = @Slot1.RX_2_P; __SlotChannel[ 4] = @Slot1.RX_12_P;   
		__SlotChannel[ 5] = @Slot2.RX_2_P; __SlotChannel[ 6] = @Slot2.RX_12_P;   }
    }                                                                                          
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_2_N; __SlotChannel[ 2] = @Slot0.RX_12_N;   
		__SlotChannel[ 3] = @Slot1.RX_2_N; __SlotChannel[ 4] = @Slot1.RX_12_N;   
		__SlotChannel[ 5] = @Slot2.RX_2_N; __SlotChannel[ 6] = @Slot2.RX_12_N;   }
    }                                                                                          
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_14_P;   
		__SlotChannel[ 3] = @Slot1.TX_3_P; __SlotChannel[ 4] = @Slot1.TX_14_P;   
		__SlotChannel[ 5] = @Slot2.TX_3_P; __SlotChannel[ 6] = @Slot2.TX_14_P;   }
    }                                                                                          
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_14_N;   
		__SlotChannel[ 3] = @Slot1.TX_3_N; __SlotChannel[ 4] = @Slot1.TX_14_N;   
		__SlotChannel[ 5] = @Slot2.TX_3_N; __SlotChannel[ 6] = @Slot2.TX_14_N;   }
    }                                                                                          
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_3_P; __SlotChannel[ 2] = @Slot0.RX_14_P;   
		__SlotChannel[ 3] = @Slot1.RX_3_P; __SlotChannel[ 4] = @Slot1.RX_14_P;   
		__SlotChannel[ 5] = @Slot2.RX_3_P; __SlotChannel[ 6] = @Slot2.RX_14_P;   }
    }                                                                                          
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_3_N; __SlotChannel[ 2] = @Slot0.RX_14_N;   
		__SlotChannel[ 3] = @Slot1.RX_3_N; __SlotChannel[ 4] = @Slot1.RX_14_N;   
		__SlotChannel[ 5] = @Slot2.RX_3_N; __SlotChannel[ 6] = @Slot2.RX_14_N;   }
    }                                                                                          
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_15_P;   
		__SlotChannel[ 3] = @Slot1.TX_6_P; __SlotChannel[ 4] = @Slot1.TX_15_P;   
		__SlotChannel[ 5] = @Slot2.TX_6_P; __SlotChannel[ 6] = @Slot2.TX_15_P;   }
    }                                                                                          
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_15_N;   
		__SlotChannel[ 3] = @Slot1.TX_6_N; __SlotChannel[ 4] = @Slot1.TX_15_N;   
		__SlotChannel[ 5] = @Slot2.TX_6_N; __SlotChannel[ 6] = @Slot2.TX_15_N;   }
    }                                                                                          
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_15_P;   
		__SlotChannel[ 3] = @Slot1.RX_6_P; __SlotChannel[ 4] = @Slot1.RX_15_P;   
		__SlotChannel[ 5] = @Slot2.RX_6_P; __SlotChannel[ 6] = @Slot2.RX_15_P;   }
    }                                                                                          
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_15_N;   
		__SlotChannel[ 3] = @Slot1.RX_6_N; __SlotChannel[ 4] = @Slot1.RX_15_N;   
		__SlotChannel[ 5] = @Slot2.RX_6_N; __SlotChannel[ 6] = @Slot2.RX_15_N;   }
    }

    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_17_P;   
		__SlotChannel[ 3] = @Slot1.TX_7_P; __SlotChannel[ 4] = @Slot1.TX_17_P;   
		__SlotChannel[ 5] = @Slot2.TX_7_P; __SlotChannel[ 6] = @Slot2.TX_17_P;   }
    }                                                                                          
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_17_N;   
		__SlotChannel[ 3] = @Slot1.TX_7_N; __SlotChannel[ 4] = @Slot1.TX_17_N;   
		__SlotChannel[ 5] = @Slot2.TX_7_N; __SlotChannel[ 6] = @Slot2.TX_17_N;   }
    }                                                                                          
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_7_P; __SlotChannel[ 2] = @Slot0.RX_17_P;   
		__SlotChannel[ 3] = @Slot1.RX_7_P; __SlotChannel[ 4] = @Slot1.RX_17_P;   
		__SlotChannel[ 5] = @Slot2.RX_7_P; __SlotChannel[ 6] = @Slot2.RX_17_P;   }
    }                                                                                          
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_7_N; __SlotChannel[ 2] = @Slot0.RX_17_N;   
		__SlotChannel[ 3] = @Slot1.RX_7_N; __SlotChannel[ 4] = @Slot1.RX_17_N;   
		__SlotChannel[ 5] = @Slot2.RX_7_N; __SlotChannel[ 6] = @Slot2.RX_17_N;   }
    }                                                                                          
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_18_P;   
		__SlotChannel[ 3] = @Slot1.TX_8_P; __SlotChannel[ 4] = @Slot1.TX_18_P;   
		__SlotChannel[ 5] = @Slot2.TX_8_P; __SlotChannel[ 6] = @Slot2.TX_18_P;   }
    }                                                                                          
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_18_N;   
		__SlotChannel[ 3] = @Slot1.TX_8_N; __SlotChannel[ 4] = @Slot1.TX_18_N;   
		__SlotChannel[ 5] = @Slot2.TX_8_N; __SlotChannel[ 6] = @Slot2.TX_18_N;   }
    }                                                                                          
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_8_P; __SlotChannel[ 2] = @Slot0.RX_18_P;   
		__SlotChannel[ 3] = @Slot1.RX_8_P; __SlotChannel[ 4] = @Slot1.RX_18_P;   
		__SlotChannel[ 5] = @Slot2.RX_8_P; __SlotChannel[ 6] = @Slot2.RX_18_P;   }
    }                                                                                          
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_8_N; __SlotChannel[ 2] = @Slot0.RX_18_N;   
		__SlotChannel[ 3] = @Slot1.RX_8_N; __SlotChannel[ 4] = @Slot1.RX_18_N;   
		__SlotChannel[ 5] = @Slot2.RX_8_N; __SlotChannel[ 6] = @Slot2.RX_18_N;   }
    }                                                                                          
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_9_P; __SlotChannel[ 2] = @Slot0.TX_20_P;   
		__SlotChannel[ 3] = @Slot1.TX_9_P; __SlotChannel[ 4] = @Slot1.TX_20_P;   
		__SlotChannel[ 5] = @Slot2.TX_9_P; __SlotChannel[ 6] = @Slot2.TX_20_P;   }
    }                                                                                          
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_9_N; __SlotChannel[ 2] = @Slot0.TX_20_N;   
		__SlotChannel[ 3] = @Slot1.TX_9_N; __SlotChannel[ 4] = @Slot1.TX_20_N;   
		__SlotChannel[ 5] = @Slot2.TX_9_N; __SlotChannel[ 6] = @Slot2.TX_20_N;   }
    }                                                                                          
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_9_P; __SlotChannel[ 2] = @Slot0.RX_20_P;   
		__SlotChannel[ 3] = @Slot1.RX_9_P; __SlotChannel[ 4] = @Slot1.RX_20_P;   
		__SlotChannel[ 5] = @Slot2.RX_9_P; __SlotChannel[ 6] = @Slot2.RX_20_P;   }
    }                                                                                          
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_9_N; __SlotChannel[ 2] = @Slot0.RX_20_N;   
		__SlotChannel[ 3] = @Slot1.RX_9_N; __SlotChannel[ 4] = @Slot1.RX_20_N;   
		__SlotChannel[ 5] = @Slot2.RX_9_N; __SlotChannel[ 6] = @Slot2.RX_20_N;   }
    }                                                                                          
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_10_P; __SlotChannel[ 2] = @Slot0.TX_21_P;  
		__SlotChannel[ 3] = @Slot1.TX_10_P; __SlotChannel[ 4] = @Slot1.TX_21_P;  
		__SlotChannel[ 5] = @Slot2.TX_10_P; __SlotChannel[ 6] = @Slot2.TX_21_P;  }
    }                                                                                          
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_10_N; __SlotChannel[ 2] = @Slot0.TX_21_N;  
		__SlotChannel[ 3] = @Slot1.TX_10_N; __SlotChannel[ 4] = @Slot1.TX_21_N;  
		__SlotChannel[ 5] = @Slot2.TX_10_N; __SlotChannel[ 6] = @Slot2.TX_21_N;  }
    } 
/*                                                                                         
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_10_P; __SlotChannel[ 2] = @Slot0.RX_21_P;  
		__SlotChannel[ 3] = @Slot1.RX_10_P; __SlotChannel[ 4] = @Slot1.RX_21_P;  
		__SlotChannel[ 5] = @Slot2.RX_10_P; __SlotChannel[ 6] = @Slot2.RX_21_P;  }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_10_N; __SlotChannel[ 2] = @Slot0.RX_21_N;  
		__SlotChannel[ 3] = @Slot1.RX_10_N; __SlotChannel[ 4] = @Slot1.RX_21_N;  
		__SlotChannel[ 5] = @Slot2.RX_10_N; __SlotChannel[ 6] = @Slot2.RX_21_N;  }
    } 
*/

    __Pin { __Name = DataRatePin; __XCoord = (480,0); __Shape = 16; __PinType = null_pt;    
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot9.TX_1_P; __SlotChannel[ 2] = @Slot9.TX_11_P;   
		__SlotChannel[ 3] = @Slot10.TX_1_P; __SlotChannel[ 4] = @Slot10.TX_11_P;   
		__SlotChannel[ 5] = @Slot11.TX_1_P; __SlotChannel[ 6] = @Slot11.TX_11_P;   } 
    }                                                                                          
                                                                                      
    __MaxSite = 6;
    __SyncToConfig = __True;
}                                                                                                    

__AdapterBoard my_lb_Speed_License {
	__Comment = "Used for Speed2 test";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_11_P;   
		__SlotChannel[ 3] = @Slot1.TX_1_P; __SlotChannel[ 4] = @Slot1.TX_11_P;   
		__SlotChannel[ 5] = @Slot2.TX_1_P; __SlotChannel[ 6] = @Slot2.TX_11_P;   } 
    }                                                                                          
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_11_N;   
		__SlotChannel[ 3] = @Slot1.TX_1_N; __SlotChannel[ 4] = @Slot1.TX_11_N;   
		__SlotChannel[ 5] = @Slot2.TX_1_N; __SlotChannel[ 6] = @Slot2.TX_11_N;   }
    }                                                                                          
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_11_P;   
		__SlotChannel[ 3] = @Slot1.RX_1_P; __SlotChannel[ 4] = @Slot1.RX_11_P;   
		__SlotChannel[ 5] = @Slot2.RX_1_P; __SlotChannel[ 6] = @Slot2.RX_11_P;   }
    }                                                                                          
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_11_N;   
		__SlotChannel[ 3] = @Slot1.RX_1_N; __SlotChannel[ 4] = @Slot1.RX_11_N;   
		__SlotChannel[ 5] = @Slot2.RX_1_N; __SlotChannel[ 6] = @Slot2.RX_11_N;   }
    }                                                                                          
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_12_P;   
		__SlotChannel[ 3] = @Slot1.TX_2_P; __SlotChannel[ 4] = @Slot1.TX_12_P;   
		__SlotChannel[ 5] = @Slot2.TX_2_P; __SlotChannel[ 6] = @Slot2.TX_12_P;   }
    }                                                                                          
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_12_N;   
		__SlotChannel[ 3] = @Slot1.TX_2_N; __SlotChannel[ 4] = @Slot1.TX_12_N;   
		__SlotChannel[ 5] = @Slot2.TX_2_N; __SlotChannel[ 6] = @Slot2.TX_12_N;   }
    }                                                                                          
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_2_P; __SlotChannel[ 2] = @Slot0.RX_12_P;   
		__SlotChannel[ 3] = @Slot1.RX_2_P; __SlotChannel[ 4] = @Slot1.RX_12_P;   
		__SlotChannel[ 5] = @Slot2.RX_2_P; __SlotChannel[ 6] = @Slot2.RX_12_P;   }
    }                                                                                          
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_2_N; __SlotChannel[ 2] = @Slot0.RX_12_N;   
		__SlotChannel[ 3] = @Slot1.RX_2_N; __SlotChannel[ 4] = @Slot1.RX_12_N;   
		__SlotChannel[ 5] = @Slot2.RX_2_N; __SlotChannel[ 6] = @Slot2.RX_12_N;   }
    }                                                                                          
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_14_P;   
		__SlotChannel[ 3] = @Slot1.TX_3_P; __SlotChannel[ 4] = @Slot1.TX_14_P;   
		__SlotChannel[ 5] = @Slot2.TX_3_P; __SlotChannel[ 6] = @Slot2.TX_14_P;   }
    }                                                                                          
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_14_N;   
		__SlotChannel[ 3] = @Slot1.TX_3_N; __SlotChannel[ 4] = @Slot1.TX_14_N;   
		__SlotChannel[ 5] = @Slot2.TX_3_N; __SlotChannel[ 6] = @Slot2.TX_14_N;   }
    }                                                                                          
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_3_P; __SlotChannel[ 2] = @Slot0.RX_14_P;   
		__SlotChannel[ 3] = @Slot1.RX_3_P; __SlotChannel[ 4] = @Slot1.RX_14_P;   
		__SlotChannel[ 5] = @Slot2.RX_3_P; __SlotChannel[ 6] = @Slot2.RX_14_P;   }
    }                                                                                          
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_3_N; __SlotChannel[ 2] = @Slot0.RX_14_N;   
		__SlotChannel[ 3] = @Slot1.RX_3_N; __SlotChannel[ 4] = @Slot1.RX_14_N;   
		__SlotChannel[ 5] = @Slot2.RX_3_N; __SlotChannel[ 6] = @Slot2.RX_14_N;   }
    }                                                                                          
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_15_P;   
		__SlotChannel[ 3] = @Slot1.TX_6_P; __SlotChannel[ 4] = @Slot1.TX_15_P;   
		__SlotChannel[ 5] = @Slot2.TX_6_P; __SlotChannel[ 6] = @Slot2.TX_15_P;   }
    }                                                                                          
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_15_N;   
		__SlotChannel[ 3] = @Slot1.TX_6_N; __SlotChannel[ 4] = @Slot1.TX_15_N;   
		__SlotChannel[ 5] = @Slot2.TX_6_N; __SlotChannel[ 6] = @Slot2.TX_15_N;   }
    }                                                                                          
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_15_P;   
		__SlotChannel[ 3] = @Slot1.RX_6_P; __SlotChannel[ 4] = @Slot1.RX_15_P;   
		__SlotChannel[ 5] = @Slot2.RX_6_P; __SlotChannel[ 6] = @Slot2.RX_15_P;   }
    }                                                                                          
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_15_N;   
		__SlotChannel[ 3] = @Slot1.RX_6_N; __SlotChannel[ 4] = @Slot1.RX_15_N;   
		__SlotChannel[ 5] = @Slot2.RX_6_N; __SlotChannel[ 6] = @Slot2.RX_15_N;   }
    }

    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_17_P;   
		__SlotChannel[ 3] = @Slot1.TX_7_P; __SlotChannel[ 4] = @Slot1.TX_17_P;   
		__SlotChannel[ 5] = @Slot2.TX_7_P; __SlotChannel[ 6] = @Slot2.TX_17_P;   }
    }                                                                                          
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_17_N;   
		__SlotChannel[ 3] = @Slot1.TX_7_N; __SlotChannel[ 4] = @Slot1.TX_17_N;   
		__SlotChannel[ 5] = @Slot2.TX_7_N; __SlotChannel[ 6] = @Slot2.TX_17_N;   }
    }                                                                                          
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_7_P; __SlotChannel[ 2] = @Slot0.RX_17_P;   
		__SlotChannel[ 3] = @Slot1.RX_7_P; __SlotChannel[ 4] = @Slot1.RX_17_P;   
		__SlotChannel[ 5] = @Slot2.RX_7_P; __SlotChannel[ 6] = @Slot2.RX_17_P;   }
    }                                                                                          
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_7_N; __SlotChannel[ 2] = @Slot0.RX_17_N;   
		__SlotChannel[ 3] = @Slot1.RX_7_N; __SlotChannel[ 4] = @Slot1.RX_17_N;   
		__SlotChannel[ 5] = @Slot2.RX_7_N; __SlotChannel[ 6] = @Slot2.RX_17_N;   }
    }                                                                                          
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_18_P;   
		__SlotChannel[ 3] = @Slot1.TX_8_P; __SlotChannel[ 4] = @Slot1.TX_18_P;   
		__SlotChannel[ 5] = @Slot2.TX_8_P; __SlotChannel[ 6] = @Slot2.TX_18_P;   }
    }                                                                                          
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_18_N;   
		__SlotChannel[ 3] = @Slot1.TX_8_N; __SlotChannel[ 4] = @Slot1.TX_18_N;   
		__SlotChannel[ 5] = @Slot2.TX_8_N; __SlotChannel[ 6] = @Slot2.TX_18_N;   }
    }                                                                                          
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_8_P; __SlotChannel[ 2] = @Slot0.RX_18_P;   
		__SlotChannel[ 3] = @Slot1.RX_8_P; __SlotChannel[ 4] = @Slot1.RX_18_P;   
		__SlotChannel[ 5] = @Slot2.RX_8_P; __SlotChannel[ 6] = @Slot2.RX_18_P;   }
    }                                                                                          
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_8_N; __SlotChannel[ 2] = @Slot0.RX_18_N;   
		__SlotChannel[ 3] = @Slot1.RX_8_N; __SlotChannel[ 4] = @Slot1.RX_18_N;   
		__SlotChannel[ 5] = @Slot2.RX_8_N; __SlotChannel[ 6] = @Slot2.RX_18_N;   }
    }                                                                                          
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_9_P; __SlotChannel[ 2] = @Slot0.TX_20_P;   
		__SlotChannel[ 3] = @Slot1.TX_9_P; __SlotChannel[ 4] = @Slot1.TX_20_P;   
		__SlotChannel[ 5] = @Slot2.TX_9_P; __SlotChannel[ 6] = @Slot2.TX_20_P;   }
    }                                                                                          
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_9_N; __SlotChannel[ 2] = @Slot0.TX_20_N;   
		__SlotChannel[ 3] = @Slot1.TX_9_N; __SlotChannel[ 4] = @Slot1.TX_20_N;   
		__SlotChannel[ 5] = @Slot2.TX_9_N; __SlotChannel[ 6] = @Slot2.TX_20_N;   }
    }                                                                                          
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_9_P; __SlotChannel[ 2] = @Slot0.RX_20_P;   
		__SlotChannel[ 3] = @Slot1.RX_9_P; __SlotChannel[ 4] = @Slot1.RX_20_P;   
		__SlotChannel[ 5] = @Slot2.RX_9_P; __SlotChannel[ 6] = @Slot2.RX_20_P;   }
    }                                                                                          
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_9_N; __SlotChannel[ 2] = @Slot0.RX_20_N;   
		__SlotChannel[ 3] = @Slot1.RX_9_N; __SlotChannel[ 4] = @Slot1.RX_20_N;   
		__SlotChannel[ 5] = @Slot2.RX_9_N; __SlotChannel[ 6] = @Slot2.RX_20_N;   }
    }                                                                                          
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_10_P; __SlotChannel[ 2] = @Slot0.TX_21_P;  
		__SlotChannel[ 3] = @Slot1.TX_10_P; __SlotChannel[ 4] = @Slot1.TX_21_P;  
		__SlotChannel[ 5] = @Slot2.TX_10_P; __SlotChannel[ 6] = @Slot2.TX_21_P;  }
    }                                                                                          
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.TX_10_N; __SlotChannel[ 2] = @Slot0.TX_21_N;  
		__SlotChannel[ 3] = @Slot1.TX_10_N; __SlotChannel[ 4] = @Slot1.TX_21_N;  
		__SlotChannel[ 5] = @Slot2.TX_10_N; __SlotChannel[ 6] = @Slot2.TX_21_N;  }
    } 
/*                                                                                         
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_10_P; __SlotChannel[ 2] = @Slot0.RX_21_P;  
		__SlotChannel[ 3] = @Slot1.RX_10_P; __SlotChannel[ 4] = @Slot1.RX_21_P;  
		__SlotChannel[ 5] = @Slot2.RX_10_P; __SlotChannel[ 6] = @Slot2.RX_21_P;  }
    }
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;   
        __Connection[0] { __Instrument { "HSI2x" };                                            
		__SlotChannel[ 1] = @Slot0.RX_10_N; __SlotChannel[ 2] = @Slot0.RX_21_N;  
		__SlotChannel[ 3] = @Slot1.RX_10_N; __SlotChannel[ 4] = @Slot1.RX_21_N;  
		__SlotChannel[ 5] = @Slot2.RX_10_N; __SlotChannel[ 6] = @Slot2.RX_21_N;  }
    } 
*/
    __Pin { __Name = DataRatePin; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;    
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot9.TX_1_P; __SlotChannel[ 2] = @Slot9.TX_11_P;   
		__SlotChannel[ 3] = @Slot10.TX_1_P; __SlotChannel[ 4] = @Slot10.TX_11_P;   
		__SlotChannel[ 5] = @Slot11.TX_1_P; __SlotChannel[ 6] = @Slot11.TX_11_P;   } 
    }                                                                                          
                                                                                      
    __MaxSite = 6;
    __SyncToConfig = __True;
}

__AdapterBoard my_lb_Memory_License {
	__Comment = "Used for Memory test";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P;    
		__SlotChannel[ 2] = @Slot1.TX_1_P;    
		__SlotChannel[ 3] = @Slot2.TX_1_P;    } 
    }                                                                                                    
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_1_N;    
		__SlotChannel[ 2] = @Slot1.TX_1_N;    
		__SlotChannel[ 3] = @Slot2.TX_1_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_1_P;    
		__SlotChannel[ 2] = @Slot1.RX_1_P;    
		__SlotChannel[ 3] = @Slot2.RX_1_P;    }
    }                                                                                                                                       
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_1_N;    
		__SlotChannel[ 2] = @Slot1.RX_1_N;    
		__SlotChannel[ 3] = @Slot2.RX_1_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot3.TX_2_P;    
		__SlotChannel[ 2] = @Slot4.TX_2_P;    
		__SlotChannel[ 3] = @Slot5.TX_2_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot3.TX_2_N;    
		__SlotChannel[ 2] = @Slot4.TX_2_N;    
		__SlotChannel[ 3] = @Slot5.TX_2_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot3.RX_2_P;    
		__SlotChannel[ 2] = @Slot4.RX_2_P;    
		__SlotChannel[ 3] = @Slot5.RX_2_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot3.RX_2_N;    
		__SlotChannel[ 2] = @Slot4.RX_2_N;    
		__SlotChannel[ 3] = @Slot5.RX_2_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot6.TX_3_P;    
		__SlotChannel[ 2] = @Slot7.TX_3_P;    
		__SlotChannel[ 3] = @Slot8.TX_3_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot6.TX_3_N;    
		__SlotChannel[ 2] = @Slot7.TX_3_N;    
		__SlotChannel[ 3] = @Slot8.TX_3_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot6.RX_3_P;    
		__SlotChannel[ 2] = @Slot7.RX_3_P;    
		__SlotChannel[ 3] = @Slot8.RX_3_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot6.RX_3_N;    
		__SlotChannel[ 2] = @Slot7.RX_3_N;    
		__SlotChannel[ 3] = @Slot8.RX_3_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_6_P;    
		__SlotChannel[ 2] = @Slot1.TX_6_P;    
		__SlotChannel[ 3] = @Slot2.TX_6_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_6_N;    
		__SlotChannel[ 2] = @Slot1.TX_6_N;    
		__SlotChannel[ 3] = @Slot2.TX_6_N;    }
    }                                                                                                                      
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_6_P;    
		__SlotChannel[ 2] = @Slot1.RX_6_P;    
		__SlotChannel[ 3] = @Slot2.RX_6_P;    }
    }                                                                                                                      
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_6_N;    
		__SlotChannel[ 2] = @Slot1.RX_6_N;    
		__SlotChannel[ 3] = @Slot2.RX_6_N;    }
    }

    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P;    
		__SlotChannel[ 2] = @Slot1.TX_7_P;    
		__SlotChannel[ 3] = @Slot2.TX_7_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_7_N;    
		__SlotChannel[ 2] = @Slot1.TX_7_N;    
		__SlotChannel[ 3] = @Slot2.TX_7_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_7_P;    
		__SlotChannel[ 2] = @Slot1.RX_7_P;    
		__SlotChannel[ 3] = @Slot2.RX_7_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_7_N;    
		__SlotChannel[ 2] = @Slot1.RX_7_N;    
		__SlotChannel[ 3] = @Slot2.RX_7_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot3.TX_8_P;    
		__SlotChannel[ 2] = @Slot4.TX_8_P;    
		__SlotChannel[ 3] = @Slot5.TX_8_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot3.TX_8_N;    
		__SlotChannel[ 2] = @Slot4.TX_8_N;    
		__SlotChannel[ 3] = @Slot5.TX_8_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot3.RX_8_P;    
		__SlotChannel[ 2] = @Slot4.RX_8_P;    
		__SlotChannel[ 3] = @Slot5.RX_8_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot3.RX_8_N;    
		__SlotChannel[ 2] = @Slot4.RX_8_N;    
		__SlotChannel[ 3] = @Slot5.RX_8_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot6.TX_9_P;    
		__SlotChannel[ 2] = @Slot7.TX_9_P;    
		__SlotChannel[ 3] = @Slot8.TX_9_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot6.TX_9_N;    
		__SlotChannel[ 2] = @Slot7.TX_9_N;    
		__SlotChannel[ 3] = @Slot8.TX_9_N;    }
    }                                                                                                                       
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot6.RX_9_P;    
		__SlotChannel[ 2] = @Slot7.RX_9_P;    
		__SlotChannel[ 3] = @Slot8.RX_9_P;    }
    }                                                                                                                       
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot6.RX_9_N;    
		__SlotChannel[ 2] = @Slot7.RX_9_N;    
		__SlotChannel[ 3] = @Slot8.RX_9_N;    }
    }                                                                                                                      
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_10_P;   
		__SlotChannel[ 2] = @Slot1.TX_10_P;   
		__SlotChannel[ 3] = @Slot2.TX_10_P;   }
    }                                                                                                                       
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_in_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_10_N;   
		__SlotChannel[ 2] = @Slot1.TX_10_N;   
		__SlotChannel[ 3] = @Slot2.TX_10_N;   }
    }
/*                                                                                                                       
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_10_P;   
		__SlotChannel[ 2] = @Slot1.RX_10_P;   
		__SlotChannel[ 3] = @Slot2.RX_10_P;   }
    }                                                                                                                       
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = serdes_out_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_10_N;   
		__SlotChannel[ 2] = @Slot1.RX_10_N;   
		__SlotChannel[ 3] = @Slot2.RX_10_N;   }
    }
*/

    __MaxSite = 3;
    __SyncToConfig = __True;
}


__PinGroup port1_TXp
{
    __Group = __Expression { __String = "port1_T1p+port1_T2p+port1_T3p+port1_T4p"; }
}
__PinGroup port1_TXn
{
    __Group = __Expression { __String = "port1_T1n+port1_T2n+port1_T3n+port1_T4n"; }
}
__PinGroup port1_RXp
{
    __Group = __Expression { __String = "port1_R1p+port1_R2p+port1_R3p+port1_R4p"; }
}
__PinGroup port1_RXn
{
    __Group = __Expression { __String = "port1_R1n+port1_R2n+port1_R3n+port1_R4n"; }
}
__PinGroup port2_TXp
{
    __Group = __Expression { __String = "port2_T1p+port2_T2p+port2_T3p+port2_T4p"; }
}
__PinGroup port2_TXn
{
    __Group = __Expression { __String = "port2_T1n+port2_T2n+port2_T3n+port2_T4n"; }
}
__PinGroup port2_RXp
{
    __Group = __Expression { __String = "port2_R1p+port2_R2p+port2_R3p"; }
}
__PinGroup port2_RXn
{
    __Group = __Expression { __String = "port2_R1n+port2_R2n+port2_R3n"; }
}
__PinGroup port1_TX
{
    __Group = __Expression { __String = "port1_TXp+port1_TXn"; }
}
__PinGroup port1_RX
{
    __Group = __Expression { __String = "port1_RXp+port1_RXn"; }
}
__PinGroup port2_TX
{
    __Group = __Expression { __String = "port2_TXp+port2_TXn"; }
}
__PinGroup port2_RX
{
    __Group = __Expression { __String = "port2_RXp+port2_RXn"; }
}
__PinGroup AllPort1
{
    __Group = __Expression { __String = "port1_TX+port1_RX"; }
}
__PinGroup AllPort2
{
    __Group = __Expression { __String = "port2_TX+port2_RX"; }
}
__PinGroup All_TXp
{
    __Group = __Expression { __String = "port1_TXp+port2_TXp"; }
}
__PinGroup All_TXn
{
    __Group = __Expression { __String = "port1_TXn+port2_TXn"; }
}
__PinGroup All_TX
{
    __Group = __Expression { __String = "port1_TX+port2_TX"; }
}
__PinGroup All_RXp
{
    __Group = __Expression { __String = "port1_RXp+port2_RXp"; }
}
__PinGroup All_RXn
{
    __Group = __Expression { __String = "port1_RXn+port2_RXn"; }
}
__PinGroup All_RX
{
    __Group = __Expression { __String = "port1_RX+port2_RX"; }
}
__PinGroup AllPins
{
    __Group = __Expression { __String = "All_TX+All_RX"; }
}

__PinGroup AllPins2
{
    __Group = __Expression { __String = "AllPins+DataRatePin"; }
}

__TestProg my_test {
    __ParamCheck = 1;
    __AdapterBoard = my_lb_Empty;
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
        __TestID = "2000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
        }
    }
    __StartNode = BasicSerdesTests;
    __PortConnections {
    }
}

__PatternSetup PSetupLicense_2G {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "2.0GHz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PSetupSpeedLicense_2G {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "2.0GHz"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row1 {
            __Pins = __Expression { __String = "DataRatePin"; __Type = PIN; }
            __T0 = __Expression { __String = "2.0GHz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PSetupSpeedLicense_above2G {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "2000000001Hz"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row1 {
            __Pins = __Expression { __String = "DataRatePin"; __Type = PIN; }
            __T0 = __Expression { __String = "2000000001Hz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PSetupSpeedLicense_4G {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "4.0GHz"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row1 {
            __Pins = __Expression { __String = "DataRatePin"; __Type = PIN; }
            __T0 = __Expression { __String = "4.0GHz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PSetupSpeedLicense_above4G {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "4000000001Hz"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row1 {
            __Pins = __Expression { __String = "DataRatePin"; __Type = PIN; }
            __T0 = __Expression { __String = "4000000001Hz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PSetupSpeedLicense_8G {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "8.0GHz"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row1 {
            __Pins = __Expression { __String = "DataRatePin"; __Type = PIN; }
            __T0 = __Expression { __String = "8.0GHz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PSetupSpeedLicense_above8G {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "8000000001Hz"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row1 {
            __Pins = __Expression { __String = "DataRatePin"; __Type = PIN; }
            __T0 = __Expression { __String = "8000000001Hz"; __Type = ANY_REAL; }
        }
    }
}

__PatternSetup PSetupSpeedLicense_12G {
    __Clocking {
        __AutoBasePeriod = __True;
        __InstrumentRow Row0 {
            __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
            __T0 = __Expression { __String = "12.0GHz"; __Type = ANY_REAL; }
        }
        __InstrumentRow Row1 {
            __Pins = __Expression { __String = "DataRatePin"; __Type = PIN; }
            __T0 = __Expression { __String = "4.0GHz"; __Type = ANY_REAL; }
        }

    }
}

