Unison:Unison:SyntaxRevision7.000000;
__SubFlow TranslateFlow {
    __Node PassNode {
        __XCoord = (404,144);
        __InputPosition = 0;
        __TestID = "";
        __Exec = Pass;
    }
    __TestGroup UTestTranslate1 {
        __XCoord = (110,49);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = TranslateMethod;
                    Param2 = __Expression { __String = "1.0"; }
                }
            }
        }
    }
}
__TestGroup UTestTranslate2 {
    __XCoord = (110,49);
    __Port[0] {
        __PortPosition = 160;
    }
    __Port[1] {
        __PortPosition = 180;
    }
    __InputPosition = 0;
    __Exec = __Test {
        __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
        __PortExpression[1] = __Expression { __String = "TRUE"; }
        __Block[0] = {
            __Title = Block_0;
            __TestMethod {
                __Name = TranslateMethod;
                Param2 = __Expression { __String = "2.0"; }
            }
        }
    }
}
__SubFlow TranslateFlowErr {
    __TestGroup UTestTranslateErr {
        __XCoord = (110,49);
        __Port[0] {
            __PortPosition = 160;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 0;
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = Block_0;
                __TestMethod {
                    __Name = Method0;
                    Param = __Expression { __String = "1.0"; }
                }
            }
        }
    }
}
