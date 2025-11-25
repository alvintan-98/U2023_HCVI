This program is setup to run in R11.2.x and above 
with the dpro4 drivers installed. (The following
line must be in the sys_pwr_up file of the tester/simulator:

install_tc_extm dpro


The program was verified to work in

R11.2.4
R12.0.4

as of 09/10/2004 on a VX250, VX3, and VX4 platform.


SCM selection should not affect this program.


This program requires a WireDiag board to be used.
(WireDiag board connects digital channels:
 0 to 16
 1 to 17
 2 to 18
 3 to 19
    .
    .
    .
)

Sunny tested the program successfully against R14.5.0 on ex_fx1_sim 
on both Linux and Solaris platforms
