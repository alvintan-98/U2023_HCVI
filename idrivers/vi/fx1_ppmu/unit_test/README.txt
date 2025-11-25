

HUT's
-----
1. Fx1PpmuHUT.ut

   Purpose  :   Test FX1 PPMU APIs
   Owner    :   Andy Day
   Created  :   11/19/2009
   Modified :   10/21/2010      Added note concerning err file.
   Modified :   02/10/2012      Common library updated for FX2.
   Modified :   03/07/2012      Common library updated for FXHV PPMU.
   Modified :   03/20/2012      Added test for group with different force values
                                and ranges per pin. More "Hardware" test can now
                                be run in simulate.
   Modified :   04/26/2012      Updated for SPR 142454 changes to driver.
   Modified:    05/03/2012      Updated to test SPR 141907 use model changes for VClamp and IClamp
                                (validation, min/max value truncation to constraint limits, and disabling
                                clamps using UTL_VOID.)
   Modified:    05/24/2012      Updated to test SPR 142454 changes where the use model has been updated to
                                execute an optimized register sequence for VI.ForceI when the FORCE_TYPE
                                and FORCE_RANGE remain the same as previously programmed. This was done to
                                eliminate glitches for all typical user scenarios.
   Modified     07/18/2012      Updated to test SPR 143587 changes where software checks to ensure that force
                                value lies within the range value specified (not just physical range), and
                                SPR 143517 changes where and error is issued if the FX Series PPMUs are used
                                withing a SEQUENCE.
   Modified     08/07/2012      SPR143587 - Test to ensure force value does not exceed range value.
                                SPR143607 - Test that VI.InitializeMeasure does not change current range while forcing current.
                                SPR142647 - Updated test for VClamp and IClamp enable and disable.
   Modified     09/17/13        SPR145651: Updated the common ppmuLIB.cpp module due to a change default value of 
                                "Invalid measure value" to UTL_FAIL_VALUE.                                

   History:
   Date       Name    Description of change
   ==================================================
   10/19/2017 tlamson SPR169782 - Changed AdapterBoard back to single site and Required Load Board to FVLB2.
   10/04/2016 KK      SPR164010 - Changed AdapterBoard to auto config & restricted Instrument to "FX1" only
                                - Refactored ppmuLIB
   08/17/2016 tlamson Updated .una file to use Standard cal
   09/17/2013 hhovakim SPR145651: Updated the common ppmuLIB.cpp module due to a change
                       default value of "Invalid measure value" to UTL_FAIL_VALUE.                                
   08/07/2012 JRM     SPR143587 - Test to ensure force value does not exceed range value.
                      SPR143607 - Test that VI.InitializeMeasure does not change current range while forcing current.
                      SPR142647 - Updated test for VClamp and IClamp enable and disable.
   07/18/2012 JRM     Updated to test SPR 143587 changes where software checks to ensure that force value
                      lies within the range value specified (not just physical range), and SPR 143517 changes
                      where and error is issued if the FX Series PPMUs are used withing a SEQUENCE.
   05/24/2012 JRM     Updated to test SPR 142454 changes where the use model has been updated to execute
                      an optimized register sequence for VI.ForceI when the FORCE_TYPE and FORCE_RANGE
                      remain the same as previously programmed. This was done to eliminate glitches for
                      all typical user scenarios.
   05/03/2012 JRM     Updated to test SPR 141907 use model changes for VClamp and IClamp
                      (validation, min/max value truncation to constraint limits, and disabling
                      clamps using UTL_VOID.)
   4/26/2012  JRM     Updated register comparisons to match for SPR 142454 changes to driver.
   3/20/2012  JRM     Added test for group with different force values and ranges per 
                      pin. More "Hardware" test are run in simulation and EUT.
   3/07/2012  JRM     Common library updated to support FXHV PPMU.
   2/10/2012  JRM     Updated for changes in SPR 140879 and SPR 138530. The common
                      ppmuLIB.cpp module was changed so that VFORCE_RANGE is tested
                      against FX2 spec of -2V to 13V during runtime. No affect for FX1.
   11/19/2010 JEP     Removed the Submitted and accepted directories
                      currently this test is not executable do to TPA removal. 
   11/19/09   aday    Created

	Supported Tester Models		: Any X series with FX1 pins
	Required HW					: 1 FX1 board
	Required Load Board			: FVLB2
	Associated Adapter Board(s)	: defined in Fx1PpmuHUT.una
	Simulation Supported		: Yes

   API's Tested:

		VI.SETCONFIG
		VI.SETCONFIGINDEPENDENT
		VI.GETCONFIGV
		VI.GETCONFIGI
		VI.GETCONFIGMODE

		VI.CONNECT
		VI.DISCONNECT
		VI.GETCONNECTPATH
		VI.GEETONNECTMODE
		VI.GETMSSTATE
		VI.SETSWITCHMODE
		VI.GETSWITCHMODE
		VI.GATE
		VI.GETGATESTATE

		VI.SETCLAMPSI
		VI.GETCLAMPIMAX
		VI.GETCLAMPIMIN
		VI.SETCLAMPSV
		VI.GETCLAMPVMAX
		VI.GETCLAMPVMIN

		VI.FORCEV
		VI.GETFORCEV
		VI.GETFORCEVRANGE
		VI.FORCEI
		VI.GETFORCEI
		VI.GETFORCEIRANGE
		VI.FORCE
		VI.GETFORCETYPE

		VI.SETINVALIDMEASUREVALUE
		VI.GETINVALIDMEASUREVALUE
		VI.SETMEASUREVRANGE
		VI.GETMEASUREVRANGE
		VI.SETMEASUREIRANGE
		VI.GETMEASUREIRANGE
		VI.SETMEASURESAMPLES
		VI.GETMEASURESAMPLES
		VI.SETMEASUREDELAY
		VI.GETMEASUREDELAY
		VI.SETMEASUREFILTER
		VI.GETMEASUREFILTERTYPE
		VI.GETMEASUREFILTERFREQUENCY
		VI.SETMEASUREMETHOD
		VI.GETMEASUREMETHOD
		VI.INITIALIZEMEASURE
		VI.MEASUREVAVERAGE
		VI.MEASUREIAVERAGE
		VI.CLEARMEASUREMENTS
		VI.STARTMEASURE
		VI.GETMEASURETYPE
		VI.GETMEASUREMODE
		VI.READMEASUREAVERAGE
		VI.READMEASUREGANGED
		VI.READMEASURECOUNT
		
		VI.SETDEFAULTBANDWIDTH
		
		VI.SETTIMEOUT
		VI.GETTIMEOUT
		VI.WAIT
		VI.WAITFORCHARGE
		VI.READALARMS
		VI.READDUTYCYCLECREDIT
		VI.SETRAILSV
		VI.GETRAILVMAX
		VI.GETRAILVMIN
		VI.SETACCURACY
		VI.GETACCURACY
		VI.INITIALIZE
		VI.GETCONSTRAINTS

   Instructions: 
   		
   		Run Fx1PpmuHUT.ut on tester or simulator

			*	syntax check done for both tester and simulator
			*	live measurements made and checked on tester only
			*	simulated measurements made and checked on simulator only
			*   Use FVLB2 loadboard to enable extended tests. Install FVLB2 loadboard before loading tests
			    (if you plan to cycle DUT power.)

     There should be no error messages in Dataviewer when running on tester. All tests must pass.
	 Errors are to be expected in ErrorTool.


	 NOTE : If running on a simulator, error messages arising due to the Fx1PpmuLIB.err file are expected 
	 		as the error checking infrastructure only allows one err file to be produced. It is not currently 
			possible to create one err file for when running on a tester and another err file for when running 
			on a simulator.
			
	 NOTE : HUT relies on tester events to initialize the PPMU hardware, to verify that tester event
			support is being handled properly. On the FX Series testers, cycling DUT power does not generate
			a tester event to tell the software to re-initialize hardware / software. Thus, the testprogram
			must be reloaded after cycling DUT power.



AUT's
-----
None


