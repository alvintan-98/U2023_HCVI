Unison:SyntaxRevision2023.1;
__FunctionCall MyArrayFuncCall {
    __Function = MultipleArrayOfGroups2;
    __ArrayOfGroup {
        __ArrayOf = intArray1;
        __ArrayOf = intArray2;
        __Row newint1 {
            intArray1 = __Expression { __String = "1"; }
            intArray2 = __Expression { __String = "2"; }
        }
        __Row int2 {
            intArray1 = __Expression { __String = "111"; }
            intArray2 = __Expression { __String = "222"; }
        }
        __Row int3 {
            intArray1 = __Expression { __String = "11"; }
            intArray2 = __Expression { __String = "22"; }
        }
    }
    simpleInt = __Expression { __String = "3"; }
    __ArrayOfGroup {
        __ArrayOf = stringArray1;
        __ArrayOf = stringArray2;
        __Row  {
            stringArray1 = __Expression { __String = "'string1'"; }
            stringArray2 = __Expression { __String = "'string2'"; }
        }
    }
    simpleString = __Expression { __String = "'mySimpleString'"; }
}
