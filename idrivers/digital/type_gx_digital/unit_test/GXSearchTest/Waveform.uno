Unison:SyntaxRevision7.000000;

__WaveformTable DIGT0 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "std_per0"; __Type = ANY_REAL; }
    __Row In1 {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "InPins1"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "dredge0"; __Type = s; },
        }
    }
    __Row In2 {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "InPins2"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "dredge0"; __Type = s; },
        }
    }
    __Row Out1 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "OutPins1"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "cpedge0"; __Type = s; }
        }
    }
    __Row Out2 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "OutPins2"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "cpedge0"; __Type = s; }
        }
    }
    __Row Bid {
        __Alias = 0, 1, L, H, X;
        __Pins = __Expression { __String = "BidPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "ioedge0"; __Type = s; },
            __Expression { __String = "dredge0"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "ioedge0"; __Type = s; },
            __Expression { __String = "cpedge0"; __Type = s; }
        }
    }
    __Row Clk {
        __Alias = C;
        __Pins = __Expression { __String = "Clks"; __Type = PIN; }
        __IOType = IONone;
        __Drive CLK {
            __Expression { __String = "dredge0"; __Type = s; },
            __Expression { __String = "rtedge0"; __Type = s; }
        }
    }
}
__WaveformTable DIGT1 {
    __FormatSet LTXC_Formats;
    __AliasMap LTXC_DigMap;
    __T0 = __Expression { __String = "std_per1"; __Type = ANY_REAL; }
    __Row In1 {
        __Alias = 0, 1;
        __Pins = __Expression { __String = "InPins1"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "dredge1"; __Type = s; }
        }
    }
    __Row In2 {
        __Alias = 0, 1, D;
        __Pins = __Expression { __String = "InPins2"; __Type = PIN; }
        __IOType = IONone;
        __Drive NRZ {
            __Expression { __String = "dredge1"; __Type = s; }
        }
    }
    __Row Out1 {
        __Alias = L, H, X;
        __Pins = __Expression { __String = "OutPins1"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "cpedge1"; __Type = s; }
        }
    }
    __Row Out2 {
        __Alias = L, H, X, R;
        __Pins = __Expression { __String = "OutPins2"; __Type = PIN; }
        __IOType = IONone;
        __Compare Edge {
            __Expression { __String = "cpedge1"; __Type = s; }
        }
    }
    __Row Bid {
        __Alias = 0, 1, L, H, X, D, R;
        __Pins = __Expression { __String = "BidPins"; __Type = PIN; }
        __IOType = IOBidirect;
        __Drive NRZ {
            __Expression { __String = "ioedge1"; __Type = s; },
            __Expression { __String = "dredge1"; __Type = s; }
        }
        __Compare Edge {
            __Expression { __String = "ioedge1"; __Type = s; },
            __Expression { __String = "cpedge1"; __Type = s; }
        }
    }
    __Row Clk {
        __Alias = C;
        __Pins = __Expression { __String = "Clks"; __Type = PIN; }
        __IOType = IONone;
        __Drive CLKC {
            __Expression { __String = "dredge1"; __Type = s; },
            __Expression { __String = "rtedge1"; __Type = s; }
        }
    }
}

