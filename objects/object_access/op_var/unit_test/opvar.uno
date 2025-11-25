Unison:U1.0:S3.5; /* 5.7 */

__OperatorVariable Characterize_device 
{
    __Comment = "Global enable for characterization";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable Disable_Microflow_tests 
{
    __Comment = "Disable the addition of the Microflow tests to the flow/";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable Disable_Xtal_frequency 
{
    __Comment = "Disable external Xtal frequency measurements, if proper adapter board used.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable Disable_calibration 
{
    __Comment = "Skip Focus Cal if true; otherwise run Focus Cal.";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable Execute_TMU_tests 
{
    __Comment = "Execute TMU tests if true: otherwise bypass";
    __Expression = __Expression { __String = "FALSE"; }
    __UserMode = Production;
}
__OperatorVariable Static_continuity 
{
    __Comment = "Perform static OSpins tests if true: otherwise use Go/No-Go";
    __Expression = __Expression { __String = "TRUE"; }
    __UserMode = Production;
}
__OperatorVariable Selected_Cat 
{
    __Comment = "";
    __Expression = __Expression { __String = "switch(strcmp(Tester_name,'DNT')=0,1, strcmp(Tester_name,'VX500')=0,2, strcmp(Tester_name,'VX4')=0,3, strcmp(Tester_name,'VX5')=0,4, strcmp(Tester_name,'VX6')=0,5,strcmp(Tester_name,'FX1')=0,6)"; }
    __UserMode = Production;
}
__OperatorVariable Tester_name 
{
    __Comment = "";
    __Expression = __Expression { __String = "GetTesterName()"; }
    __UserMode = Production;
}
__OperatorVariable Tester_type 
{
    __Comment = "";
    __Expression = __Expression { __String = "TesterType()"; }
    __UserMode = Production;
}
__OperatorVariable Test_head_type {
    __Comment = "Returns the test head type.";
    __Expression = __Expression { __String = "evConfig.TestHeadType"; }
    __UserMode = Production;
}
__OperatorVariable Digital_type {
    __Comment = "Returns a single-valued digital option type for the entire tester.";
    __Expression = __Expression { __String = "evConfig.DigitalType"; }
    __UserMode = Production;
}
__OperatorVariable Digital_type_pins {
    __Comment = "Returns a multi-valued digital option type for the pins specified.";
    __Expression = __Expression { __String = "GetDigitalType(All_pins)"; }
    __UserMode = Production;
}
__OperatorVariable Digital_type_xtals {
    __Comment = "Returns a multi-valued digital option type for the pins specified.";
    __Expression = __Expression { __String = "GetDigitalType(Xtal1+Xtal2)"; }
    __UserMode = Production;
}
__OperatorVariable Digital_type_slot0 {
    __Comment = "Returns a single-valued digital option type for the slot specified.";
    __Expression = __Expression { __String = "GetDigitalType(0)"; }
    __UserMode = Production;
}
__OperatorVariable Digital_type_slot1 {
    __Comment = "Returns a single-valued digital option type for the slot specified.";
    __Expression = __Expression { __String = "GetDigitalType(1)"; }
    __UserMode = Production;
}
__OperatorVariable Digital_type_slot2 {
    __Comment = "Returns a single-valued digital option type for the slot specified.";
    __Expression = __Expression { __String = "GetDigitalType(2)"; }
    __UserMode = Production;
}
__OperatorVariable Digital_type_slot3 {
    __Comment = "Returns a single-valued digital option type for the slot specified.";
    __Expression = __Expression { __String = "GetDigitalType(3)"; }
    __UserMode = Production;
}
__OperatorVariable Adapter_name {
    __Comment = "Returns the name of pogo adapter if installed.";
    __Expression = __Expression { __String = "evConfig.AdapterName"; }
    __UserMode = Production;
}
__OperatorVariable Adapter_revision {
    __Comment = "Returns the revision of the pogo adapter if installed.";
    __Expression = __Expression { __String = "evConfig.AdapterRev"; }
    __UserMode = Production;
}
__OperatorVariable Action_bus_exists {
    __Comment = "Returns TRUE if Action Bus is available.";
    __Expression = __Expression { __String = "evConfig.ActionBusAvailable"; }
    __UserMode = Production;
}
__OperatorVariable Baseline {
    __Comment = "Returns the digital hardware baseline revision.";
    __Expression = __Expression { __String = "evConfig.Baseline"; }
    __UserMode = Production;
}
__OperatorVariable Low_baseline {
    __Comment = "Returns the lowest digital hardware baseline revision in a mixed baseline system.";
    __Expression = __Expression { __String = "evConfig.LowBaseline"; }
    __UserMode = Production;
}
__OperatorVariable Clamp_high_max {
    __Comment = "Returns the minimum of the high transmission clamp voltage values for the installed digital types.";
    __Expression = __Expression { __String = "evConfig.ClampHiMax"; }
    __UserMode = Production;
}
__OperatorVariable Clamp_lo_min {
    __Comment = "Returns the maximum of the low transmission clamp voltage values for the installed digital types.";
    __Expression = __Expression { __String = "evConfig.ClampLoMin"; }
    __UserMode = Production;
}
__OperatorVariable Clamp_high_max_pins {
    __Comment = "Returns a multi-valued minimum of the high transmission clamp voltage values for the pins specified.";
    __Expression = __Expression { __String = "GetClampHiMax(All_pins)"; }
    __UserMode = Production;
}
__OperatorVariable Clamp_lo_min_pins {
    __Comment = "Returns a multi-valued maximum of the low transmission clamp voltage values for the pins specified.";
    __Expression = __Expression { __String = "GetClampLoMin(All_pins)"; }
    __UserMode = Production;
}
__OperatorVariable Clamp_high_max_slot {
    __Comment = "Returns a single-valued minimum of the high transmission clamp voltage values for the slot specified.";
    __Expression = __Expression { __String = "GetClampHiMax(0)"; }
    __UserMode = Production;
}
__OperatorVariable Clamp_lo_min_slot {
    __Comment = "Returns a single-valued maximum of the low transmission clamp voltage values for the pins specified.";
    __Expression = __Expression { __String = "GetClampLoMin(0)"; }
    __UserMode = Production;
}
__OperatorVariable Max_digital_pin {
    __Comment = "Returns the maximum number of digital pins for the tester.";
    __Expression = __Expression { __String = "evConfig.MaxDigitalPin"; }
    __UserMode = Production;
}
__OperatorVariable Max_sync_bus_freq {
    __Comment = "Returns the maximum operating frequency for the Sync Bus.";
    __Expression = __Expression { __String = "evConfig.MaxSyncBusFreq"; }
    __UserMode = Production;
}
