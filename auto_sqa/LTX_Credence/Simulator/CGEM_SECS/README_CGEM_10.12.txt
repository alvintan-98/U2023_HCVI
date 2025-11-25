CGEM
----
Purpose: Test CGEM interface using Fademo tool .Controlling Unison operations from Fademo by CGEM.
Owner:   Naira Yezekyan
Created: 04/30/2013

History:
Date:		Name		Description of change
=============================================================
04/30/2013	nyezekya	Created
04/30/2013 aharutyu	Reviewed/Updated
06/12/2013 nyezekya	Updated Instructions according to R15.8.X

-------------------------------------------------------------
 Launching CGEM in simulation mode:

. Run launcher -f
. In opened “enVision Launcher” window push “New…” button.
. “Create New Simulator …” dialog should appear.
. In opened “Create New Simulator …” dialog from “Default Simulator” list select “EX_FX1_sim” insert some name if you want and push “Create”.
. “Status” dialog should appear which should say that simulator is successfully created.
. In opened “Status” dialog push “Ok” to close it and then push “Dismiss” to close “Create New Simulator …” dialog.
. In opened “enVision Launcher” window push “Cancel” button to close this window.
. Copy /ltx/sys/gem_config to created simulator's “pwrup” directory.
. Copy /ltx/sys/cgemEvxa-1.0.0.0.xml to created simulator's “pwrup” directory.
. Edit local copy of gem_config(in your simulator)
.              a. Change START_GEM to YES
. For old simulators only delete equipDC directory from simulator to reset variables. It should be in “~/synchro_sim/<sim_name>/pwrup” .
. Run launcher –f.
. In opened “enVision Launcher” window from “Simulator” list select simulator for CGEM. 
. Press Launch button
. “EVX Operator Tool” dialog should appear.
. In opened “EVX Operator Tool” dialog push "Restart Tester" button.
-------------------------------------------------------------
Launching Fademo under view:

. Choose a R15.8.X public build
. Set appropriate view (> ct setview <viewname>)
. Set environment (> target … , > set_os … , tester FX1)
. cd /vobs/lc-comp/csg_core/cgem
. cgmake
. cd fademo
. cgmake 
. fademo binary path is what comes after –o option from the build log

/vobs/lc-comp/csg_build/target/Linux/cnt4.6/common/debug/fademo
. copy /vobs/lc-comp/csg_core/cgem/hcfg directory to directory where from Fademo should be launched
-------------------------------------------------------------
Testing CGEM:

Test-Cases for  testing CGEM described in TM_CGEM.xls file.

Instructions: 
 . For test-case execution there is need to repeat Action field step by step . 
 . "Expected results"  is what we should get after executing test-case. 
 . "Results" column is what we get after execution. 
 . Cases with Pass results are colored in green and marked 1. 
 . Cases with Fail results are colored in red and marked 2.
 . Cases with regression failures are colored in red and marked 3.
 . Untested cases are colored in orange and marked 0.
 . Untested and Failed cases can have Notes field where desribed the failure.