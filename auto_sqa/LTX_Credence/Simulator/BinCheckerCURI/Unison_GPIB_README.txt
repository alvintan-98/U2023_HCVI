*******************************************************************************
            Unison GPIB CURI BinChecker Test Program Instructions
		                          v1.0 
*******************************************************************************
-- This file provides the instructions for running the Unison GPIB CURI BinChecker test program.
-- Updated: 2012-12-06
*******************************************************************************

CPU Setup:
  A. Tester CPU: 
     1. Needs GPIB card
     2. Install latest CURI 
     3. cd /opt/ateTools/curi.
     4. The "unison" link needs to point to the correct CURI version (e.g CUR_1.11_2.100) for testing Unison.
     5. The "CURI" link needs to point to the correct CURI version (e.g. CURI_1.11_1.100) for testing ITE/enVision.

  B. Phemu CPU:
     1. Needs GPIB card
     2. Must be RedHat4 or CentOS 4.6
     3. Install PHEMU software in /usr/local/phemu if not already installed
	      1. Login as root
	      2. Set an autosqa view.
	      3. cp /vobs/auto_sqa/LTX_Credence/CuriGPIB/phemu.tgz /usr/local
	      4. tar -xvzf phemu.tgz
	      5. rm phemu.tgz

  C. Connect GPIB cable between the Tester CPU and the Phemu CPU (can piggyback onto other GPIB connections)

Execution:
 A. PHEMU:
    1. Login to the PHEMU CPU. 
    2. #cd /usr/local/phemu/UOD.20101127D
    3. #phemu -lc -o CRLF,port:10 -r ns6000_gpib.sim gpib0 

 B. Tester: 
    1. cd to test program: $TRILLIUM_DIR/unit_test/AUT/BinChecker/Program.
    2. Start launcher, use Production mode, the LTXC-Operator Control UI starts.
    3. Click "Load", select the BinChecker.una file.
    4. On the tester system, Click "New Lot".
    5. Type in "1"s in each available field.
    6. For the Probe Handler ID field, select "EPSON_NS_SERIES".
    7. Click Apply in the "New Lot" dialog.
	NOTE: The LTXC-Operator Control UI has a set of sites that look like boxes. These will change 
	colors based on the following testing steps.
    8. Click Start.
       (be patient waiting for startup, could take as long as 2 minutes)
    9. Both the LTXC-Operator Control UI (tester system) and the console on the PHEMU system show activity.
    10. You can ignore error messages in the PHEMU system consule. As long as the test is running, we are fine.
    11. Click Pause, the test should pause - no sites should change colors.
	The LTXC-Operator Control shows a "Paused" status in the bottom left corner.
    12. Click Resume, the test continues - sites actively change colors. 
	The LTXC-Operator Control shows a "Testing..." status in the bottom left corner.
    13. Click Stop, the test stops, all LTXC-Operator Control UI sites go white, the streaming console data on the PHEMU system stops.
    14. Click New Lot. 
    15. Change the Lot ID from 1 to 2, click Apply.
    16. Click Start, again the testing activity should be active on both systems.
       (be patient waiting for startup, could take as long as 2 minutes)
    17. Click Stop, the testing activity should stop.
    18. On PHEMU system, click Ctrl-C to stop the console
    19. On LTXC-Operator Control UI, click File->Exit.
    20. No logs need to be saved, just verify that all test actions result in expected UI/console activity.

Note: For further questions, see the LTX-Credence SQA Manager.
