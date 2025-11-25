Unison:U1.0:S3.5; /* 5.7 */
__Spec Globals 
{
    __Comment = "Table of program global variables.";
    __Category Vars {
        MF_flag.Min = "0";
        MF_flag.Typ = "1";
        MF_flag.Max = "2";
    }
    __ParamGlobals {
            MF_flag { __Type = SCALAR; __Comment = "Used to test Microflows in entry\/exit objects\/"; }
    }
}
__Mask Global_vars 
{
    MF_flag = Meas;
}
