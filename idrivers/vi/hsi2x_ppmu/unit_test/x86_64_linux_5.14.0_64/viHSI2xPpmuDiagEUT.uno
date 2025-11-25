Unison-UDS:U1.0:S4.1;

__PinType my_pt {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}

__PinType vi_pt {
__Type = VIPin;
}

__PinType dp_pt {
__Type = DigitalPin;
    __Direction = Bidirect;
    __Mux = __False;
}

__AdapterBoard my_lb {
    __Comment = "Standard DiagMainstreet for HSI2x";
    __Pin { __Name = port1_T1p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_1_P; __SlotChannel[ 2] = @Slot0.TX_11_P; __SlotChannel[ 3] = @Slot0.TX_23_P;  
		__SlotChannel[ 4] = @Slot1.TX_1_P; __SlotChannel[ 5] = @Slot1.TX_11_P; __SlotChannel[ 6] = @Slot1.TX_23_P;  
		__SlotChannel[ 7] = @Slot2.TX_1_P; __SlotChannel[ 8] = @Slot2.TX_11_P; __SlotChannel[ 9] = @Slot2.TX_23_P;  } 
    }                                                                                                                      
    __Pin { __Name = port1_T1n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_1_N; __SlotChannel[ 2] = @Slot0.TX_11_N; __SlotChannel[ 3] = @Slot0.TX_23_N;  
		__SlotChannel[ 4] = @Slot1.TX_1_N; __SlotChannel[ 5] = @Slot1.TX_11_N; __SlotChannel[ 6] = @Slot1.TX_23_N;  
		__SlotChannel[ 7] = @Slot2.TX_1_N; __SlotChannel[ 8] = @Slot2.TX_11_N; __SlotChannel[ 9] = @Slot2.TX_23_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_R1p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_1_P; __SlotChannel[ 2] = @Slot0.RX_11_P; __SlotChannel[ 3] = @Slot0.RX_23_P;  
		__SlotChannel[ 4] = @Slot1.RX_1_P; __SlotChannel[ 5] = @Slot1.RX_11_P; __SlotChannel[ 6] = @Slot1.RX_23_P;  
		__SlotChannel[ 7] = @Slot2.RX_1_P; __SlotChannel[ 8] = @Slot2.RX_11_P; __SlotChannel[ 9] = @Slot2.RX_23_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_R1n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_1_N; __SlotChannel[ 2] = @Slot0.RX_11_N; __SlotChannel[ 3] = @Slot0.RX_23_N;  
		__SlotChannel[ 4] = @Slot1.RX_1_N; __SlotChannel[ 5] = @Slot1.RX_11_N; __SlotChannel[ 6] = @Slot1.RX_23_N;  
		__SlotChannel[ 7] = @Slot2.RX_1_N; __SlotChannel[ 8] = @Slot2.RX_11_N; __SlotChannel[ 9] = @Slot2.RX_23_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_T2p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_2_P; __SlotChannel[ 2] = @Slot0.TX_12_P; __SlotChannel[ 3] = @Slot0.TX_24_P;  
		__SlotChannel[ 4] = @Slot1.TX_2_P; __SlotChannel[ 5] = @Slot1.TX_12_P; __SlotChannel[ 6] = @Slot1.TX_24_P;  
		__SlotChannel[ 7] = @Slot2.TX_2_P; __SlotChannel[ 8] = @Slot2.TX_12_P; __SlotChannel[ 9] = @Slot2.TX_24_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_T2n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_2_N; __SlotChannel[ 2] = @Slot0.TX_12_N; __SlotChannel[ 3] = @Slot0.TX_24_N;  
		__SlotChannel[ 4] = @Slot1.TX_2_N; __SlotChannel[ 5] = @Slot1.TX_12_N; __SlotChannel[ 6] = @Slot1.TX_24_N;  
		__SlotChannel[ 7] = @Slot2.TX_2_N; __SlotChannel[ 8] = @Slot2.TX_12_N; __SlotChannel[ 9] = @Slot2.TX_24_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_R2p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_2_P; __SlotChannel[ 2] = @Slot0.RX_12_P; __SlotChannel[ 3] = @Slot0.RX_24_P;  
		__SlotChannel[ 4] = @Slot1.RX_2_P; __SlotChannel[ 5] = @Slot1.RX_12_P; __SlotChannel[ 6] = @Slot1.RX_24_P;  
		__SlotChannel[ 7] = @Slot2.RX_2_P; __SlotChannel[ 8] = @Slot2.RX_12_P; __SlotChannel[ 9] = @Slot2.RX_24_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_R2n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_2_N; __SlotChannel[ 2] = @Slot0.RX_12_N; __SlotChannel[ 3] = @Slot0.RX_24_N;  
		__SlotChannel[ 4] = @Slot1.RX_2_N; __SlotChannel[ 5] = @Slot1.RX_12_N; __SlotChannel[ 6] = @Slot1.RX_24_N;  
		__SlotChannel[ 7] = @Slot2.RX_2_N; __SlotChannel[ 8] = @Slot2.RX_12_N; __SlotChannel[ 9] = @Slot2.RX_24_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_T3p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_3_P; __SlotChannel[ 2] = @Slot0.TX_14_P; __SlotChannel[ 3] = @Slot0.TX_25_P;  
		__SlotChannel[ 4] = @Slot1.TX_3_P; __SlotChannel[ 5] = @Slot1.TX_14_P; __SlotChannel[ 6] = @Slot1.TX_25_P;  
		__SlotChannel[ 7] = @Slot2.TX_3_P; __SlotChannel[ 8] = @Slot2.TX_14_P; __SlotChannel[ 9] = @Slot2.TX_25_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_T3n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_3_N; __SlotChannel[ 2] = @Slot0.TX_14_N; __SlotChannel[ 3] = @Slot0.TX_25_N;  
		__SlotChannel[ 4] = @Slot1.TX_3_N; __SlotChannel[ 5] = @Slot1.TX_14_N; __SlotChannel[ 6] = @Slot1.TX_25_N;  
		__SlotChannel[ 7] = @Slot2.TX_3_N; __SlotChannel[ 8] = @Slot2.TX_14_N; __SlotChannel[ 9] = @Slot2.TX_25_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_R3p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_3_P; __SlotChannel[ 2] = @Slot0.RX_14_P; __SlotChannel[ 3] = @Slot0.RX_25_P;  
		__SlotChannel[ 4] = @Slot1.RX_3_P; __SlotChannel[ 5] = @Slot1.RX_14_P; __SlotChannel[ 6] = @Slot1.RX_25_P;  
		__SlotChannel[ 7] = @Slot2.RX_3_P; __SlotChannel[ 8] = @Slot2.RX_14_P; __SlotChannel[ 9] = @Slot2.RX_25_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_R3n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_3_N; __SlotChannel[ 2] = @Slot0.RX_14_N; __SlotChannel[ 3] = @Slot0.RX_25_N;  
		__SlotChannel[ 4] = @Slot1.RX_3_N; __SlotChannel[ 5] = @Slot1.RX_14_N; __SlotChannel[ 6] = @Slot1.RX_25_N;  
		__SlotChannel[ 7] = @Slot2.RX_3_N; __SlotChannel[ 8] = @Slot2.RX_14_N; __SlotChannel[ 9] = @Slot2.RX_25_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_T4p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_6_P; __SlotChannel[ 2] = @Slot0.TX_15_P; __SlotChannel[ 3] = @Slot0.TX_26_P;  
		__SlotChannel[ 4] = @Slot1.TX_6_P; __SlotChannel[ 5] = @Slot1.TX_15_P; __SlotChannel[ 6] = @Slot1.TX_26_P;  
		__SlotChannel[ 7] = @Slot2.TX_6_P; __SlotChannel[ 8] = @Slot2.TX_15_P; __SlotChannel[ 9] = @Slot2.TX_26_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_T4n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_6_N; __SlotChannel[ 2] = @Slot0.TX_15_N; __SlotChannel[ 3] = @Slot0.TX_26_N;  
		__SlotChannel[ 4] = @Slot1.TX_6_N; __SlotChannel[ 5] = @Slot1.TX_15_N; __SlotChannel[ 6] = @Slot1.TX_26_N;  
		__SlotChannel[ 7] = @Slot2.TX_6_N; __SlotChannel[ 8] = @Slot2.TX_15_N; __SlotChannel[ 9] = @Slot2.TX_26_N;  }
    }                                                                                                                      
    __Pin { __Name = port1_R4p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_6_P; __SlotChannel[ 2] = @Slot0.RX_15_P; __SlotChannel[ 3] = @Slot0.RX_26_P;  
		__SlotChannel[ 4] = @Slot1.RX_6_P; __SlotChannel[ 5] = @Slot1.RX_15_P; __SlotChannel[ 6] = @Slot1.RX_26_P;  
		__SlotChannel[ 7] = @Slot2.RX_6_P; __SlotChannel[ 8] = @Slot2.RX_15_P; __SlotChannel[ 9] = @Slot2.RX_26_P;  }
    }                                                                                                                      
    __Pin { __Name = port1_R4n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                               
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.RX_6_N; __SlotChannel[ 2] = @Slot0.RX_15_N; __SlotChannel[ 3] = @Slot0.RX_26_N;  
		__SlotChannel[ 4] = @Slot1.RX_6_N; __SlotChannel[ 5] = @Slot1.RX_15_N; __SlotChannel[ 6] = @Slot1.RX_26_N;  
		__SlotChannel[ 7] = @Slot2.RX_6_N; __SlotChannel[ 8] = @Slot2.RX_15_N; __SlotChannel[ 9] = @Slot2.RX_26_N;  }
    }

    __Pin { __Name = port2_T1p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;
        __Connection[0] { __Instrument { "HSI2x" }; 
		__SlotChannel[ 1] = @Slot0.TX_7_P; __SlotChannel[ 2] = @Slot0.TX_17_P; __SlotChannel[ 3] = @Slot0.TX_27_P;  
		__SlotChannel[ 4] = @Slot1.TX_7_P; __SlotChannel[ 5] = @Slot1.TX_17_P; __SlotChannel[ 6] = @Slot1.TX_27_P;  
		__SlotChannel[ 7] = @Slot2.TX_7_P; __SlotChannel[ 8] = @Slot2.TX_17_P; __SlotChannel[ 9] = @Slot2.TX_27_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_T1n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_7_N; __SlotChannel[ 2] = @Slot0.TX_17_N; __SlotChannel[ 3] = @Slot0.TX_27_N;  
		__SlotChannel[ 4] = @Slot1.TX_7_N; __SlotChannel[ 5] = @Slot1.TX_17_N; __SlotChannel[ 6] = @Slot1.TX_27_N;  
		__SlotChannel[ 7] = @Slot2.TX_7_N; __SlotChannel[ 8] = @Slot2.TX_17_N; __SlotChannel[ 9] = @Slot2.TX_27_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_R1p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_7_P; __SlotChannel[ 2] = @Slot0.RX_17_P; __SlotChannel[ 3] = @Slot0.RX_27_P;  
		__SlotChannel[ 4] = @Slot1.RX_7_P; __SlotChannel[ 5] = @Slot1.RX_17_P; __SlotChannel[ 6] = @Slot1.RX_27_P;  
		__SlotChannel[ 7] = @Slot2.RX_7_P; __SlotChannel[ 8] = @Slot2.RX_17_P; __SlotChannel[ 9] = @Slot2.RX_27_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_R1n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_7_N; __SlotChannel[ 2] = @Slot0.RX_17_N; __SlotChannel[ 3] = @Slot0.RX_27_N;  
		__SlotChannel[ 4] = @Slot1.RX_7_N; __SlotChannel[ 5] = @Slot1.RX_17_N; __SlotChannel[ 6] = @Slot1.RX_27_N;  
		__SlotChannel[ 7] = @Slot2.RX_7_N; __SlotChannel[ 8] = @Slot2.RX_17_N; __SlotChannel[ 9] = @Slot2.RX_27_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_T2p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_8_P; __SlotChannel[ 2] = @Slot0.TX_18_P; __SlotChannel[ 3] = @Slot0.TX_28_P;  
		__SlotChannel[ 4] = @Slot1.TX_8_P; __SlotChannel[ 5] = @Slot1.TX_18_P; __SlotChannel[ 6] = @Slot1.TX_28_P;  
		__SlotChannel[ 7] = @Slot2.TX_8_P; __SlotChannel[ 8] = @Slot2.TX_18_P; __SlotChannel[ 9] = @Slot2.TX_28_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_T2n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_8_N; __SlotChannel[ 2] = @Slot0.TX_18_N; __SlotChannel[ 3] = @Slot0.TX_28_N;  
		__SlotChannel[ 4] = @Slot1.TX_8_N; __SlotChannel[ 5] = @Slot1.TX_18_N; __SlotChannel[ 6] = @Slot1.TX_28_N;  
		__SlotChannel[ 7] = @Slot2.TX_8_N; __SlotChannel[ 8] = @Slot2.TX_18_N; __SlotChannel[ 9] = @Slot2.TX_28_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_R2p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_8_P; __SlotChannel[ 2] = @Slot0.RX_18_P; __SlotChannel[ 3] = @Slot0.RX_28_P;  
		__SlotChannel[ 4] = @Slot1.RX_8_P; __SlotChannel[ 5] = @Slot1.RX_18_P; __SlotChannel[ 6] = @Slot1.RX_28_P;  
		__SlotChannel[ 7] = @Slot2.RX_8_P; __SlotChannel[ 8] = @Slot2.RX_18_P; __SlotChannel[ 9] = @Slot2.RX_28_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_R2n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_8_N; __SlotChannel[ 2] = @Slot0.RX_18_N; __SlotChannel[ 3] = @Slot0.RX_28_N;  
		__SlotChannel[ 4] = @Slot1.RX_8_N; __SlotChannel[ 5] = @Slot1.RX_18_N; __SlotChannel[ 6] = @Slot1.RX_28_N;  
		__SlotChannel[ 7] = @Slot2.RX_8_N; __SlotChannel[ 8] = @Slot2.RX_18_N; __SlotChannel[ 9] = @Slot2.RX_28_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_T3p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_9_P; __SlotChannel[ 2] = @Slot0.TX_20_P; __SlotChannel[ 3] = @Slot0.TX_29_P;  
		__SlotChannel[ 4] = @Slot1.TX_9_P; __SlotChannel[ 5] = @Slot1.TX_20_P; __SlotChannel[ 6] = @Slot1.TX_29_P;  
		__SlotChannel[ 7] = @Slot2.TX_9_P; __SlotChannel[ 8] = @Slot2.TX_20_P; __SlotChannel[ 9] = @Slot2.TX_29_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_T3n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_9_N; __SlotChannel[ 2] = @Slot0.TX_20_N; __SlotChannel[ 3] = @Slot0.TX_29_N;  
		__SlotChannel[ 4] = @Slot1.TX_9_N; __SlotChannel[ 5] = @Slot1.TX_20_N; __SlotChannel[ 6] = @Slot1.TX_29_N;  
		__SlotChannel[ 7] = @Slot2.TX_9_N; __SlotChannel[ 8] = @Slot2.TX_20_N; __SlotChannel[ 9] = @Slot2.TX_29_N;  }
    }                                                                                                                       
    __Pin { __Name = port2_R3p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_9_P; __SlotChannel[ 2] = @Slot0.RX_20_P; __SlotChannel[ 3] = @Slot0.RX_29_P;  
		__SlotChannel[ 4] = @Slot1.RX_9_P; __SlotChannel[ 5] = @Slot1.RX_20_P; __SlotChannel[ 6] = @Slot1.RX_29_P;  
		__SlotChannel[ 7] = @Slot2.RX_9_P; __SlotChannel[ 8] = @Slot2.RX_20_P; __SlotChannel[ 9] = @Slot2.RX_29_P;  }
    }                                                                                                                       
    __Pin { __Name = port2_R3n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_9_N; __SlotChannel[ 2] = @Slot0.RX_20_N; __SlotChannel[ 3] = @Slot0.RX_29_N;  
		__SlotChannel[ 4] = @Slot1.RX_9_N; __SlotChannel[ 5] = @Slot1.RX_20_N; __SlotChannel[ 6] = @Slot1.RX_29_N;  
		__SlotChannel[ 7] = @Slot2.RX_9_N; __SlotChannel[ 8] = @Slot2.RX_20_N; __SlotChannel[ 9] = @Slot2.RX_29_N;  }
    }                                                                                                                      
    __Pin { __Name = port2_T4p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                        
		__SlotChannel[ 1] = @Slot0.TX_10_P; __SlotChannel[ 2] = @Slot0.TX_21_P; __SlotChannel[ 3] = @Slot0.TX_31_P; 
		__SlotChannel[ 4] = @Slot1.TX_10_P; __SlotChannel[ 5] = @Slot1.TX_21_P; __SlotChannel[ 6] = @Slot1.TX_31_P; 
		__SlotChannel[ 7] = @Slot2.TX_10_P; __SlotChannel[ 8] = @Slot2.TX_21_P; __SlotChannel[ 9] = @Slot2.TX_31_P; }
    }                                                                                                                       
    __Pin { __Name = port2_T4n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                 
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.TX_10_N; __SlotChannel[ 2] = @Slot0.TX_21_N; __SlotChannel[ 3] = @Slot0.TX_31_N; 
		__SlotChannel[ 4] = @Slot1.TX_10_N; __SlotChannel[ 5] = @Slot1.TX_21_N; __SlotChannel[ 6] = @Slot1.TX_31_N; 
		__SlotChannel[ 7] = @Slot2.TX_10_N; __SlotChannel[ 8] = @Slot2.TX_21_N; __SlotChannel[ 9] = @Slot2.TX_31_N; }
    }                                                                                                                       
    __Pin { __Name = port2_R4p; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_10_P; __SlotChannel[ 2] = @Slot0.RX_21_P; __SlotChannel[ 3] = @Slot0.RX_31_P; 
		__SlotChannel[ 4] = @Slot1.RX_10_P; __SlotChannel[ 5] = @Slot1.RX_21_P; __SlotChannel[ 6] = @Slot1.RX_31_P; 
		__SlotChannel[ 7] = @Slot2.RX_10_P; __SlotChannel[ 8] = @Slot2.RX_21_P; __SlotChannel[ 9] = @Slot2.RX_31_P; }
    }                                                                                                                       
    __Pin { __Name = port2_R4n; __XCoord = (480,0); __Shape = 16; __PinType = vi_pt;                                
        __Connection[0] { __Instrument { "HSI2x" };                                                                         
		__SlotChannel[ 1] = @Slot0.RX_10_N; __SlotChannel[ 2] = @Slot0.RX_21_N; __SlotChannel[ 3] = @Slot0.RX_31_N; 
		__SlotChannel[ 4] = @Slot1.RX_10_N; __SlotChannel[ 5] = @Slot1.RX_21_N; __SlotChannel[ 6] = @Slot1.RX_31_N; 
		__SlotChannel[ 7] = @Slot2.RX_10_N; __SlotChannel[ 8] = @Slot2.RX_21_N; __SlotChannel[ 9] = @Slot2.RX_31_N; }
    }

  __MaxSite = 9;
  __SyncToConfig = __True;
}

__PinGroup pgAll
{
  __Group = __Expression { __String = "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+port2_T4p+port2_T4n+port2_R4p+port2_R4n"; }
}

__PinGroup pgAllPos
{
  __Group = __Expression { __String = "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+port2_T4p+port2_R4p"; }
}

__PinGroup pgAllNeg
{
  __Group = __Expression { __String = "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+port2_T4n+port2_R4n"; }
}

__PinGroup pgOdd
{
  __Group = __Expression { __String = "port1_T1p+port1_T1n+port1_R1p+port1_R1n"; }
}

__PinGroup pgEven
{
  __Group = __Expression { __String = "port1_T2p+port1_T2n+port1_R2p+port1_R2n"; }
}

__PinGroup pgRange40mA
{
  __Group = __Expression { __String = "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+port2_T4p+port2_T4n+port2_R4p+port2_R4n"; }
}

__PinGroup pgRange4mA
{
  __Group = __Expression { __String = "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+port2_T4p+port2_T4n+port2_R4p+port2_R4n"; }
}

__PinGroup pgRange400uA
{
  __Group = __Expression { __String = "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+port2_T4p+port2_T4n+port2_R4p+port2_R4n"; }
}

__PinGroup pgRange40uA
{
  __Group = __Expression { __String = "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+port2_T4p+port2_T4n+port2_R4p+port2_R4n"; }
}

__PinGroup pgRange4uA
{
  __Group = __Expression { __String = "port1_T1p+port1_T1n+port1_R1p+port1_R1n+port1_T2p+port1_T2n+port1_R2p+port1_R2n+port1_T3p+port1_T3n+port1_R3p+port1_R3n+port1_T4p+port1_T4n+port1_R4p+port1_R4n+port2_T1p+port2_T1n+port2_R1p+port2_R1n+port2_T2p+port2_T2n+port2_R2p+port2_R2n+port2_T3p+port2_T3n+port2_R3p+port2_R3n+port2_T4p+port2_T4n+port2_R4p+port2_R4n"; }
}

__PinGroup pgRange40mAPos
{
  __Group = __Expression { __String = "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+port2_T4p+port2_R4p"; }
}

__PinGroup pgRange40mANeg
{
  __Group = __Expression { __String = "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+port2_T4n+port2_R4n"; }
}

__PinGroup pgRange4mAPos
{
  __Group = __Expression { __String = "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+port2_T4p+port2_R4p"; }
}

__PinGroup pgRange4mANeg
{
  __Group = __Expression { __String = "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+port2_T4n+port2_R4n"; }
}

__PinGroup pgRange400uAPos
{
  __Group = __Expression { __String = "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+port2_T4p+port2_R4p"; }
}

__PinGroup pgRange400uANeg
{
  __Group = __Expression { __String = "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+port2_T4n+port2_R4n"; }
}

__PinGroup pgRange40uAPos
{
  __Group = __Expression { __String = "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+port2_T4p+port2_R4p"; }
}

__PinGroup pgRange40uANeg
{
  __Group = __Expression { __String = "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+port2_T4n+port2_R4n"; }
}

__PinGroup pgRange4uAPos
{
  __Group = __Expression { __String = "port1_T1p+port1_R1p+port1_T2p+port1_R2p+port1_T3p+port1_R3p+port1_T4p+port1_R4p+port2_T1p+port2_R1p+port2_T2p+port2_R2p+port2_T3p+port2_R3p+port2_T4p+port2_R4p"; }
}

__PinGroup pgRange4uANeg
{
  __Group = __Expression { __String = "port1_T1n+port1_R1n+port1_T2n+port1_R2n+port1_T3n+port1_R3n+port1_T4n+port1_R4n+port2_T1n+port2_R1n+port2_T2n+port2_R2n+port2_T3n+port2_R3n+port2_T4n+port2_R4n"; }
}

__SyncTable ViSyncTable {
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

__TestProg my_test {
  __ParamCheck = 1;
  __Mode = UDSBoardUser;
  __AdapterBoard = my_lb;
}
