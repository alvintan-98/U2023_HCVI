Unison:SyntaxRevision1909.12;

__SubFlow AUTSearchTestOnLoadFlow {
    __Node BoardIDTest {
        __Comment = "Says it's a FlowNode, but it's really a TestGroup";
        __XCoord = (50,50);
        __Port[0] {
            __PortPosition = 90;
        }
        __Port[1] {
            __PortPosition = 180;
        }
        __InputPosition = 270;
        __SpecPairs {
            specBoardID = __Expression { __String = "specBoardID.X_AUT"; __Type = INTEGER; }
        }
        __TestID = "4000000";
        __EnableExpression = __Expression { __String = "TRUE"; __Type = BOOLEAN; }
        __Exec = __Test {
            __Inherit = BoardIDTest_X_AUT;
        }
    }
}