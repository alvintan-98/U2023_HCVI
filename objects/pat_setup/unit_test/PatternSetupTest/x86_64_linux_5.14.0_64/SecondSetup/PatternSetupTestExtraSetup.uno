Unison:U1.0c:S5.3;

__PatternSetup MPSB {
    __Namespace = "MSDI";
    __PatternList {
        __DefaultSourcePath = "./Patterns";
        __DefaultBinaryPath = "./Patterns";
	__Row MPatC2 {
            __PerSite = __True;
	    __File = "MPatC_UD";
	}
	__Row MPatD2 {
            __PerSite = __False;
	    __File = "MPatD_UD";
	}
	__Inherit MPSA.MPatA;
    }
    __PatternBurstList {
	__PatternBurst AnotherBurst {
	    __Row MPatCRow {
		__Action = __Expression { __String = "Burst:Start"; }
		__Pattern = MPatC2;
		__StartLabel = __Expression { __String = "MPatC2.first_vector_label"; }
            }
            __Row {
                __Action = __Expression { __String = "Burst:End"; }
                __Pattern = MPatD2;
                __EndLabel = __Expression { __String = "MPatD2.last_vector_label"; }
            }

            __PatternRow = __Expression { __String = "0"; __Type = INTEGER; } 
            __StopCount =  __Expression { __String = "100"; __Type = INTEGER; }
            __IgnoreCount =  __Expression { __String = "99"; __Type = INTEGER; }
        }
	__Inherit MPSA.MPSABurst;
    }
}

__PatternSetup MPSetup1 {
    __Namespace = "MPSetup";
    __PatternList {
        __DefaultSourcePath = ".";
        __DefaultBinaryPath = ".";
	__Row MPatC {
	    __File = "MPatC_UD";
	    __Path = "./Patterns";
	    __CachePath = "./Patterns";
	}
	__Row MPatD {
	    __File = "MPatD_UD";
	    __Path = "./Patterns";
	    __CachePath = "./Patterns";
	}
    }
    __PatternBurstList {
	__PatternBurst Burst1 {
	    __Row MPatCRow {
		__Action = __Expression { __String = "Burst:Start"; }
		__Pattern = MPatC;
		__StartLabel = __Expression { __String = "MPatC.first_vector_label"; }
            }
            __Row {
                __Action = __Expression { __String = "Burst:End"; }
                __Pattern = MPatD;
                __EndLabel = __Expression { __String = "MPatD.last_vector_label"; }
            }
            __PatternRow = __Expression { __String = "0"; __Type = INTEGER; } 
            __StopCount =  __Expression { __String = "100"; __Type = INTEGER; }
            __IgnoreCount =  __Expression { __String = "99"; __Type = INTEGER; }
        }
    }
}
