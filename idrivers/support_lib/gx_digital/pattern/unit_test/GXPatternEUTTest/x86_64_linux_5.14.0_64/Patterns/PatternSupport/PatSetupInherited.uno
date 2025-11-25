Unison:SyntaxRevision7.000000;

__PatternSetup InheritedSetup1 {
    __Namespace = "MSDI2";
    __PatternList {
        __DefaultSourcePath = "../../Patterns/PatternSource";
        __DefaultBinaryPath = "../../Patterns/PatternBinary";

        __Inherit MasterSetup1.CompPat1; 
        __Inherit MasterSetup1.CompPat2; 
        __Row CompPat3 {
            __File = "CompPat3";
        }
    }
}
