Unison:U1.0:S3.1; /* 5.7 */
__BinMap Hand_test 
{
    __Bin Pass_7MHz = 1;
    __Bin Pass_5MHz = 2;
    __Bin Pass_4MHz = 3;
    __Bin Fail_pin_opens = 4;
    __Bin Fail_power_opens = 4;
    __Bin Fail_pin_shorts = 5;
    __Bin Fail_power_shorts = 5;
    __Bin Fail_static_IDD = 7;
    __Bin Fail_In_lkg = 6;
    __Bin Fail_functional = 7;
    __Bin Fail_levels = 7;
    __Bin Fail_Out_lkg = 6;
    __Bin Fail_Out_levels = 6;
    __Bin Fail_cap_diff = 7;
    __Bin Fail_freq = 7;
    __Bin Fail_microflows = 8;
    __Bin Fail_high_speed = 7;
    __Bin Fail_timing = 6;
    __Bin Fail_init = 8;
    __Bin Fail_board_id = 8;
    __Bin Fail_board_select = 8;
    __Bin Pass_all_tests = 1;
    __Bin Pass_focus_cal = 1;
    __Bin Fail_focus_cal = 8;
    __Bin Pass_load_tests = 1;
    __Bin evResetBin = 0;
}
__Bin Fail_In_lkg 
{
    __Number = 20;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Out_levels
{
    __Number = 41;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_Out_lkg 
{
    __Number = 40;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_cap_diff 
{
    __Number = 51;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_focus_cal 
{
    __Number = 103;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin Fail_freq 
{
    __Number = 52;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_functional 
{
    __Number = 30;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_high_speed 
{
    __Number = 60;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_init 
{
    __Number = 100;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin Fail_board_id 
{
    __Number = 105;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 5;
}
__Bin Fail_board_select 
{
    __Number = 106;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 6;
}
__Bin Fail_levels 
{
    __Number = 31;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_microflows 
{
    __Number = 53;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_pin_opens 
{
    __Number = 10;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_pin_shorts 
{
    __Number = 12;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_power_opens 
{
    __Number = 11;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_power_shorts 
{
    __Number = 13;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_static_IDD 
{
    __Number = 14;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Fail_timing 
{
    __Number = 70;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 2;
}
__Bin Pass_4MHz 
{
    __Number = 3;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Pass_5MHz 
{
    __Number = 2;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Pass_7MHz 
{
    __Number = 1;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Pass_all_tests 
{
    __Comment = "Used for Wafer flow.  No speed binning.";
    __Number = 101;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 0;
}
__Bin Pass_focus_cal 
{
    __Comment = "Forces binning after calibration";
    __Number = 102;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 8;
}
__Bin Pass_load_tests 
{
    __Comment = "Provides a bin at the end of loading.";
    __Number = 104;
    __Result = __True;
    __CheckOverFlow = __True;
    __Color = 3;
}
__Bin evResetBin 
{
    __Comment = "Default system bin.";
    __Number = 200;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
__Bin My_new_bin
{
    __Comment = "My new bin.";
    __Number = 300;
    __Result = __False;
    __CheckOverFlow = __True;
    __Color = 1;
}
