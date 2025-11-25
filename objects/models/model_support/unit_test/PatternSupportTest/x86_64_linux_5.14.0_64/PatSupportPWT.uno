Unison:U0.2:S4.3;


__PinType PinTypeDigital {
    __Type = DigitalPin;
}

__AliasMap AliasMapCom {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __Alias x { __Data = -1; __Direction = Mask; __Source = Pat; }
        __ScanGroup Input = 0, 1;
        __ScanGroup Output = L, H, X;
    }
    __Group {
        __NumData = 1;
        __Alias z { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias Z { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias o { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias O { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias s { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias S { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias n { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias N { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias f { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias F { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias a { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias A { __Data = 1; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias b { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias B { __Data = 1; __Direction = Input; __Source = Pat; }
    }
}

__WaveformTable Waveform0 {
	__FormatSet LTXC_Formats;
	__AliasMap AliasMapCom;
	__T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }

        __Row Bid {
                __Alias = 0, 1, L, H, x, X;
                __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
                __IOType = IOBidirect;
                __Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
                    }
                __Compare Edge {
          	        __Expression { __String = "anrz_on"; __Type = s; },
  	                __Expression { __String = "anrz_on + zt5"; __Type = s; }
                }
        }

	__Row RzNorm {
		__Alias = z,Z;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Drive RZ {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + zt1"; __Type = s; },
			__Expression { __String = "anrz_on + zt2"; __Type = s; }
		}
		__Compare Edge {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + zt5"; __Type = s; }
		}
	}
    __Row RoNorm {
		__Alias = o, O;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
        __Drive RO {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + zt1"; __Type = s; },
			__Expression { __String = "anrz_on + zt2"; __Type = s; }
        }
        __Compare Edge {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + W0_zt5"; __Type = s; }
        }
    }
    __Row SbzNorm {
		__Alias = s, S;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Drive SBC {
			__Expression { __String = "anrz_on - st3"; __Type = s; },
			__Expression { __String = "anrz_on + st1"; __Type = s; },
			__Expression { __String = "anrz_on + st2"; __Type = s; }
		}
		__Compare Edge {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + st5"; __Type = s; }
		}
	}
    __Row NrzNorm {
		__Alias = n, N;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
		}
        __Compare Edge {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt5"; __Type = s; }
        }
    }
    __Row Fail1 {
		__Alias = f, F;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
        __Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt5"; __Type = s; }
        }
        __Compare Edge {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
        }
    }
    __Row DrApg {
		__Alias = a,A;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
        __Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
        }
		__Compare Mask {
		}
    }
    __Row DrScan {
		__Alias = b, B;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
		}
		__Compare Mask {
		}
    }
}

/*


__AliasMap AliasMapCom {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = __Data0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = __Data1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = __Data0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = __Data1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = __Mask; __Direction = Mask; __Source = Pat; }
        __ScanGroup Input = 0, 1;
        __ScanGroup Output = L, H, X;
    }
    __Group {
        __NumData = 1;
        __Alias x { __Data = -1; __Direction = Mask; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias z { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias Z { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias o { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias O { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias s { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias S { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias n { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias N { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias f { __Data = 0; __Direction = Both; __Source = Pat; }
        __Alias F { __Data = 1; __Direction = Both; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias a { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias A { __Data = 1; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 1;
        __Alias b { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias B { __Data = 1; __Direction = Input; __Source = Pat; }
    }
}

__WaveformTable Waveform0 {
	__FormatSet LTXC_Formats;
	__AliasMap AliasMapCom;
	__T0 = __Expression { __String = "std_per"; __Type = ANY_REAL; }
	__Row Off {
		__Alias = x, X;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Compare Mask {
			__Expression { __String = "anrz_on"; __Type = s; }
		}
	}
        __Row TSR2 {
           __Alias = L, H;
           __Pins = __Expression { __String = "AllPins"; __Type = PIN; }
  	   __IOType = IOBidirect;
           __Compare Edge {
   	       __Expression { __String = "anrz_on"; __Type = s; },
  	       __Expression { __String = "anrz_on + zt5"; __Type = s; }
           }
        }

	__Row RzNorm {
		__Alias = z,Z;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Drive RZ {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + zt1"; __Type = s; },
			__Expression { __String = "anrz_on + zt2"; __Type = s; }
		}
		__Compare Edge {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + zt5"; __Type = s; }
		}
	}
    __Row RoNorm {
		__Alias = o, O;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
        __Drive RO {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + zt1"; __Type = s; },
			__Expression { __String = "anrz_on + zt2"; __Type = s; }
        }
        __Compare Edge {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + W0_zt5"; __Type = s; }
        }
    }
    __Row SbzNorm {
		__Alias = s, S;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Drive SBC {
			__Expression { __String = "anrz_on - st3"; __Type = s; },
			__Expression { __String = "anrz_on + st1"; __Type = s; },
			__Expression { __String = "anrz_on + st2"; __Type = s; }
		}
		__Compare Edge {
			__Expression { __String = "anrz_on"; __Type = s; },
			__Expression { __String = "anrz_on + st5"; __Type = s; }
		}
	}
    __Row NrzNorm {
		__Alias = n, N;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
		}
        __Compare Edge {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt5"; __Type = s; }
        }
    }
    __Row Fail1 {
		__Alias = f, F;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
        __Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt5"; __Type = s; }
        }
        __Compare Edge {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
        }
    }
    __Row DrNorm {
		__Alias = 0, 1;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
		}
		__Compare Mask {
		}
    }
    __Row DrApg {
		__Alias = a,A;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
        __Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
        }
		__Compare Mask {
		}
    }
    __Row DrScan {
		__Alias = b, B;
		__Pins = __Expression { __String = "AllPins"; __Type = PIN; }
		__IOType = IOBidirect;
		__Drive NRZ {
			__Expression { __String = "0ns"; __Type = s; },
			__Expression { __String = "anrz_on + nt1"; __Type = s; }
		}
		__Compare Mask {
		}
    }
}


*/

__PatternSetup SetupVLSI {
	__Namespace = "VLSI";
	__FormatSet LTXC_Formats;
	__PatternList {
		__DefaultSourcePath = "./";
    	__DefaultBinaryPath = "./";

    	__Row PatSupportSLSimple {
        	__File = "PatSupportSLSimple";
    	}
    	__Row PatSupportSLFlat {
        	__File = "PatSupportSLFlat";
    	}
    	__Row PatSupportSLMultiplePeriods {
       		__File = "PatSupportSLMultiplePeriods";
    	}
    	__Row PatSupportSimpleLoop {
        	__File = "PatSupportSimpleLoop";
    	}
    	__Row PatSupportNestedLoop {
        	__File = "PatSupportNestedLoop";
    	}
    	__Row PatSupportMatchLoop {
        	__File = "PatSupportMatchLoop";
		}
    	__Row PatSupportRPTCpu {
        	__File = "PatSupportRPTCpu";
		}
    	__Row PatSupportLoopCpu {
        	__File = "PatSupportLoopCpu";
		}
     	__Row PatSupportSubrRef {
        	__File = "PatSupportSubrRef";
		}
    	__Row PatSupportRef {
        	__File = "PatSupportRef";
		}
    	__Row PatSupportScan {
        	__File = "PatSupportScan";
        }
    	__Row PatSupportIgnoreFails {
        	__File = "PatSupportIgnoreFails";
        }
    	__Row PatSupportSLMultiplePeriods2 {
       		__File = "PatSupportSLMultiplePeriods2";
    	}
	}
	__PatternBurstList {
		__PatternBurst Th1 {
   			__StopCount = __Expression { __String = "200"; }
    		__Row {
				__Pattern = PatSupportSLSimple;
        		__Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
			}
    	}
		__PatternBurst Th2 {
    		__IgnoreCount = __Expression { __String = "100"; }
    		__Row {
				__Pattern = PatSupportSLMultiplePeriods;
        		__Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
    		}
		}

		__PatternBurst SubrRef_Th {
    		__IgnoreCount = __Expression { __String = "100"; }
    		__Row {
				__Pattern = PatSupportSubrRef;
        		__Action = __Expression {__String = "Burst:Execute"; __Type = Burst:; }
    		}
     		__Row {
				__Pattern = PatSupportRef;
        		__Action = __Expression {__String = "Burst:Ref"; __Type = Burst:; }
    		}
		}	
	}

	__PinConfig {
 		__Row {
 			  __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
		  	  __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
			  __Pins = __Expression { __String = "ChanC"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
			  __Pins = __Expression { __String = "ChanD"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
      }
      __Clocking {
		  __AutoBasePeriod = __True;
          __DisplayPeriod = __True;
          __Row W0 {
              Waveform0;
          }
          __Row W1 {
              Waveform0;
          }
           __Row W2 {
              Waveform0;
          }
          __Row W3 {
              Waveform0;
          }
          __Row W4 {
              Waveform0;
          }
      }
}

__PatternSetup SetupVLSInn {
	__Namespace = "VLSInn";
	__FormatSet LTXC_Formats;
	__PatternList {
		__DefaultSourcePath = "./";
    	__DefaultBinaryPath = "./";

    	__Row PatSupportLoopPatCount {
        	__File = "PatSupportLoopPatCount";
    	}
    	__Row PatSupportMatchVector {
        	__File = "PatSupportMatchVector";
		}

	}


	__PinConfig {
 		__Row {
 			  __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:OFF"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
		  	  __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:OFF"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
			  __Pins = __Expression { __String = "ChanC"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
			  __Pins = __Expression { __String = "ChanD"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
      }
      __Clocking {
		  __AutoBasePeriod = __True;
          __DisplayPeriod = __True;
          __Row W0 {
              Waveform0;
          }
      }
}

__PatternSetup MPSA {
	__Namespace = "MSDI";
	__FormatSet LTXC_Formats;
    __PatternList {
		__DefaultSourcePath = "./";
		__DefaultBinaryPath = "./";
	__Row MPatSupportSLSimple {
        	__File = "MPatSupportSLSimple";
    	}
	__Row MPatBig {
        	__File = "MPatBig";
    	}
	__Row MPatBigLoops {
        	__File = "MPatBigLoops";
    	}
    	__Row MPatSupportSLMultiplePeriods {
       		__File = "MPatSupportSLMultiplePeriods";
    	}
    	__Row MPatSupportSimpleLoop {
        	__File = "MPatSupportSimpleLoop";
    	}
    	__Row MPatSupportNestedLoop {
        	__File = "MPatSupportNestedLoop";
    	} 
    	__Row MPatSupportInternalJmp {
        	__File = "MPatSupportInternalJmp";
    	}
    	__Row MPatSupportInternalCJmp {
        	__File = "MPatSupportInternalCJmp";
    	}
    	__Row MPatSupportExternalJmpTest {
        	__File = "MPatSupportExternalJmpTest";
    	}
    	__Row MPatSupportExternalJmpTestErr {
        	__File = "MPatSupportExternalJmpTestErr";
    	}
		
    	__Row MPatSupportExternalJmpDest {
        	__File = "MPatSupportExternalJmpDest";
    	}
    	__Row MPatSupportExternalJmpDestErr {
        	__File = "MPatSupportExternalJmpDestErr";
    	}
		
    	__Row MPatSupportSimpleSubr {
        	__File = "MPatSupportSimpleSubr";
	} 
    	__Row MPatSupportSubrExtDest {
        	__File = "MPatSupportSubrExtDest";
	} 


    	__Row MPatSupportSimpleSubrNoRet {
        	__File = "MPatSupportSimpleSubrNoRet";
	} 

    	__Row MPatSupportLoopNoDec {
        	__File = "MPatSupportLoopNoDecrement";
        }
     } 
    __PinConfig {
        __Row {
            __Pins = __Expression { __String = "AllPins"; }
			__Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
            __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
            __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
            __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
            __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
            __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
            __Alias = "0";
            __DrvFormat = NRZ;
            __CmpFormat = Edge;
        }
    }
    __Clocking {
        __AutoBasePeriod = __True;
        __DisplayPeriod = __True;
        __Row TS01 { TS01; }
        __Row TS02 { TS02; }
    }
}

__WaveformTable TS01 {
	__FormatSet LTXC_Formats;
	__AliasMap AliasMapCom;
    __T0 = __Expression { __String = "std_per"; }
    __Row TSR2 {
		__Alias = n, N;
        __Pins = __Expression { __String = "AllPins"; }
		__IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "t00"; __Type = s;},
            __Expression { __String = "t10"; __Type = s;}
        }
        __Compare Edge {
            __Expression { __String = "t00"; __Type = s; },
            __Expression { __String = "t40"; __Type = s;}
        }
    }
}

__WaveformTable TS02 {
	__FormatSet LTXC_Formats;
	__AliasMap AliasMapCom;
    __T0 = __Expression { __String = "std_per"; }
    __Row TSR2 {

        __Pins = __Expression { __String = "AllPins"; }
		__IOType = IOBidirect;
        __Drive NRZ {
             __Expression { __String = "t00";  __Type = s;  },
             __Expression { __String = "t10";  __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "t00";  __Type = s;},
            __Expression { __String = "t40";  __Type = s;}
        }
    }
}

__PatternSetup SetupVLSI_DMDx {
	__Namespace = "VLSI_DMDx";
	__FormatSet LTXC_Formats;
	__PatternList {
		__DefaultSourcePath = "./";
		__DefaultBinaryPath = "./";

		__Row PatSupportNestedLoopMspg {
			__File = "PatSupportNestedLoopMspg";
		}
		__Row PatSupportNestedLoopMspgSub {
			__File = "PatSupportNestedLoopMspgSub";
		}
        }
	__PatternBurstList {
		__PatternBurst PatSupportNestedLoopMspg_Th {
			__Row {
				__Pattern = PatSupportNestedLoopMspg;
				__Action = __Expression { __String = "Burst:Execute"; __Type = Burst:; }
			}
			__Row {
				__Pattern = PatSupportNestedLoopMspgSub;
				__Action = __Expression { __String = "Burst:Ref"; __Type = Burst:; }
			}
		}
	
	}

	__PinConfig {
 		__Row {
 			  __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
		  	  __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
			  __Pins = __Expression { __String = "ChanC"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
			  __Pins = __Expression { __String = "ChanD"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
      }
      __Clocking {
		  __AutoBasePeriod = __True;
          __DisplayPeriod = __True;
          __Row W0 {
              Waveform0;
          }
          __Row W1 {
              Waveform0;
          }
           __Row W2 {
              Waveform0;
          }
          __Row W3 {
              Waveform0;
          }
          __Row W4 {
              Waveform0;
          }
     }
}

__PatternSetup SetupVLSI_FX {
	__Namespace = "VLSI_FX";
	__FormatSet LTXC_Formats;
	__PatternList {
		__DefaultSourcePath = "./";
		__DefaultBinaryPath = "./";

		__Row PatSupportNestedLoopFX {
			__File = "PatSupportNestedLoopFX";
		}
        }

	__PinConfig {
 		__Row {
 			  __Pins = __Expression { __String = "ChanA"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
		  	  __Pins = __Expression { __String = "ChanB"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
			  __Pins = __Expression { __String = "ChanC"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Mask"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:Off"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
		  __Row {
			  __Pins = __Expression { __String = "ChanD"; __Type = PIN; }
              __Drive = __Expression { __String = "Drv:Pattern"; __Type = Drv:; }
              __Compare = __Expression { __String = "Cmp:Pattern"; __Type = Cmp:; }
              __Termination = __Expression { __String = "Term:VTT"; __Type = Term:; }
              __Mux = __Expression { __String = "Mux:None"; __Type = Mux:; }
              __Differential = __Expression { __String = "Diff:None"; __Type = Diff:; }
              __Clock = __Expression { __String = "Clk:T0"; __Type = Clk:; }
              __Alias = "x";
              __DrvFormat = NRZ;
              __CmpFormat = Edge;
          }
      }
      __Clocking {
		  __AutoBasePeriod = __True;
          __DisplayPeriod = __True;
          __Row W0 {
              Waveform0;
          }
          __Row W1 {
              Waveform0;
          }
           __Row W2 {
              Waveform0;
          }
          __Row W3 {
              Waveform0;
          }
          __Row W4 {
              Waveform0;
          }
     }
}

