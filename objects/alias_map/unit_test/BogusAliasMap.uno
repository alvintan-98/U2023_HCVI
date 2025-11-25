Unison:U1.0c:S5.3;

__AliasMap BogusMap {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = 1; __Direction = Input; __Source = BOGUS_SOURCE; }
        __Alias L { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = -1; __Direction = BOGUS_DIRECTION; __Source = Pat; }
        __Alias D { __RefAlias = w; __Source = DspSend; }
        __Alias R { __RefAlias = W; __Source = DspSend; }
        __Alias Y { __RefAlias = 0; __Source = DspSend; }
        __Alias Z { __RefAlias = D; __Source = DspSend; }
        __Alias U { __RefAlias = U; __Source = DspSend; }
        __Alias x { __RefAlias = X; __Source = DspSend; }
        __ScanGroup BOGUS_SCAN_DIRECTION = 0, 1;
        __ScanGroup Input = s, S;
        __ScanGroup Output = v, V;
    }
    __Group {
        __NumData = 0;
        __Alias C { __Data = -1; __Direction = Input; __Source = Pat; }
    }
}
