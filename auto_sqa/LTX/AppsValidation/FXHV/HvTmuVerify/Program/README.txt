  The program HvTmyVerify was created to verify the overall accuracy of the PEC-HV card. It runs on the FVLB2 loadboard. The program HvTmyVerify_16_112.eva in vobs is setup to test FX pins 16-31 and HV pins 112-127. There is a mkprog program in the Program directory that will create a program for different test channels. Simply enter the following:

mkprog FX_Pin HV_Pin

  Make sure FX_Pin and HV_Pin are the first pin in a 16 pin group. Both cards must be in the same crate.

  If the program is not compiled for your system, symply enter the following

c++ -o mkprog mkprog.c

Here is a list of important Specs, OperatorVariables and SubFlows.

Specs

  There are two spec paramenters that all the rest are setup from:

Test_Frequency : The test period is 1/Test_Frequency
Vmult          : The skew tests are tested at this percentage to eliminate standing wave issues.

OperatorVariables

TestUpper   : If true, pins 0-7 drive pins 8-16.
DriverTerm  : If true, compare pins are set to drive low no load.
DoFocusCal  : If true, CalMode is set to Execute_Calibration, otherwise it's set to Load_From_File.
TestOneVolt : If true, the one volt tests are performed.
Attenuate   : Not yet implemented.

Test SubFlows

hv_skew_tests        : +- 2nS
hv_rise_fall_tests   : 10% - 90%
hv_pulse_width_tests : 1/2 the period
hv_duty_cycle_tests  : 50%
hv_max_freq_tests    : 5MHz

** Specs have only been applied to the skew tests. The rest should be tightened when they are published.
