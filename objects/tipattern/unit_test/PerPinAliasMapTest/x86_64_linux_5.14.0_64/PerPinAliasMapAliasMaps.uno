Unison:U0.2:S4.3;

__AliasMap ConceptModelAliasMap {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = -1; __Direction = Output; __Source = Pat; }
        __Alias C { __Data = -1; __Direction = Input; __Source = Pat; }
        __Alias D { __RefAlias = 0; __Direction = Output; __Source = DPSSend; }
        __Alias R { __RefAlias = L; __Data = 1; __Direction = Output; __Source = DPSSend; }
        __ScanGroup Input = 0, 1;
        __ScanGroup Output = L, H, X;
    }
    __Group {
        __NumData = 2;
        __Alias 2 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 3 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias 4 { __Data = 2; __Direction = Input; __Source = Pat; }
        __Alias 5 { __Data = 3; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias 6 { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias 7 { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias 8 { __Data = 2; __Direction = Output; __Source = Pat; }
        __Alias 9 { __Data = 3; __Direction = Output; __Source = Pat; }
    }
}

__AliasMap AliasMap_HL10X {
    __Group {
        __NumData = 1;
        __Alias 0 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 1 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias L { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias H { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias X { __Data = -1; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias 2 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 3 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias 4 { __Data = 2; __Direction = Input; __Source = Pat; }
        __Alias 5 { __Data = 3; __Direction = Input; __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias 6 { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias 7 { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias 8 { __Data = 2; __Direction = Output; __Source = Pat; }
        __Alias 9 { __Data = 3; __Direction = Output; __Source = Pat; }
    }
}

__AliasMap AliasMap_iIoO? {
    __Group {
        __NumData = 1;
        __Alias i { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias I { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias o { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias O { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias ? { __Data = -1; __Direction = Output; __Source = Pat; }
    }
    __Group {
        __NumData = 2;
        __Alias 2 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 3 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias 4 { __Data = 2; __Direction = Input; __Source = Pat; }
        __Alias 5 { __Data = 3; __Direction = Input; __Source = Pat; }
        __Alias 6 { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias 7 { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias 8 { __Data = 2; __Direction = Output; __Source = Pat; }
        __Alias 9 { __Data = 3; __Direction = Output; __Source = Pat; }
    }
}

__AliasMap AliasMap_CDR {
    __Group {
        __NumData = 1;
        __Alias C { __Data = -1; __Direction = Input; __Source = Pat; }
        __Alias D { __RefAlias = 0; __Direction = Output; __Source = DPSSend; }
        __Alias R { __RefAlias = L; __Data = 1; __Direction = Output; __Source = DPSSend; }
    }
    __Group {
        __NumData = 2;
        __Alias 2 { __Data = 0; __Direction = Input; __Source = Pat; }
        __Alias 3 { __Data = 1; __Direction = Input; __Source = Pat; }
        __Alias 4 { __Data = 2; __Direction = Input; __Source = Pat; }
        __Alias 5 { __Data = 3; __Direction = Input; __Source = Pat; }
        __Alias 6 { __Data = 0; __Direction = Output; __Source = Pat; }
        __Alias 7 { __Data = 1; __Direction = Output; __Source = Pat; }
        __Alias 8 { __Data = 2; __Direction = Output; __Source = Pat; }
        __Alias 9 { __Data = 3; __Direction = Output; __Source = Pat; }
    }
}




