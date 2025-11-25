Unison:SyntaxRevision2023.1;
__SubFlow CharSubFlow {
    __TestGroup CharTestBlock {
        __XCoord = (-1,-1);
        __Port[0] {
        }
        __Port[1] {
        }
        __TestID = "26000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __PortExpression[0] = __Expression { __String = ".Result = TM_RESULT:TM_PASS"; }
            __PortExpression[1] = __Expression { __String = "TRUE"; }
            __Block[0] = {
                __Title = CCBlock1;
                __CharacterizationResults {
                    __Result[1] { __Name = "cchar1"; __Enable = __False; }
                    __Result[2] { __Name = "cchar2"; __Enable = __True; }
                    __Result[3] { __Name = "cchar3"; __Enable = __True; }
                    __Result[4] { __Name = "cchar4"; __Enable = __False; }
                    __Result[5] { __Name = "cchar5"; __Enable = __True; }
                    __Result[6] { __Name = "cchar6"; __Enable = __False; }
                }
            }
            __Block[1] = {
                __Title = CCBlock1_1;
                __CharacterizationResults {
                    __Result[1] { __Name = "cchar1"; __Enable = __False; }
                    __Result[2] { __Name = "cchar2"; __Enable = __True; }
                    __Result[3] { __Name = "cchar4"; __Enable = __False; }
                    __Result[4] { __Name = "cchar5"; __Enable = __True; }
                }
            }
        }
    }
}
