This README describes the process of updating the pattern used for the SPEAR clk200 (2.5ns) training.

Description:
  When the SPEAR is powered on or reset, sections of the SPEAR ASIC sync to the 200Mhz clock. However, it could sync to either the leading edge or falling edge. Unless all SPEAR's are sync'ed to the same edge of the clock, then a 2.5ns error will exist between these SPEAR's.
  In order to guarantee that all the SPEAR's are sync'ed to the same clock edge, a pattern is sent on channel 4 of each SPEAR while the comparator is connected to the system clkref50. The pattern performs a strobe at two different times, time N and N+1.25ns. N is then incremented by 0.625ns for a total of 16 steps, thus searching for the clkref50 edge in a 10ns sweep. If a SPEAR is out of sync it can be detected by its position. It is possible to force it to invert the clock edge it is sync'ed to, thus lining all SPEAR's on the same edge.

Procedure:
  The file that contains the compiled pattern is SpearTrainPattern.h. This is checked into the VOB and it is not necessary to regenerate this file unless the alignment process needs to be changed.
  1.) Check out the file SpearTrainPattern.h and SpearTrainPattern.xml
  2.) Make the desired changes to SpearTrainPattern.xml
  3.) set target to your build
  4.) In /vobs/idrivers/support_lib/gx_digital/diag/unit_test there is a file that normally is not built, GX1DiagExec.donotbuild. Rename this file to GX1DiagExec.cpp and build it with "clearmake -C gnu buildtest". This will generate the executable in the x86_64_linux_2.6.32 directory.
  5.) cd to /vobs/idrivers/support_lib/gx_digital/diag/unit_test and execute the program "./<arch>/GX1DiagExec.ut -server"
  6.) In another terminal, set target, and cd back to the directory this README is in
  7.) Execute the python script GenSpearTrainPattern.py
  8.) Kill the server started in step 4
  9.) Build the instrument plugin library and verify functionality
  10.) Check in SpearTrainPattern.h and SpearTrainPattern.xml
