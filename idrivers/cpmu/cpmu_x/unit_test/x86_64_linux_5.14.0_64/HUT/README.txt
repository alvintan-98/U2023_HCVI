HUT's
-----
1. TestCpmuXHUT.una

   Purpose: Test the property control and runtime functions of the CPMU
   Owner: Ken Basque
   Created: 06-29-2011

   History:
   Date:	Name		Description of change			
   ================================================
   06-29-2011	kbasque     Created
   08-08-2011	tpetrov     Corrected pin types in the UNA.
   06-05-2013 	dgoddard    Modified the adapter board to support the new SQA_UT_LOADBOARD.
   09/19/2013   hhovakim    SPR145651: Updated due to a change default value of 
                            "Invalid measure value" to UTL_FAIL_VALUE.                                
   10/09/2017   tlamson     SPR169634: TEST(FIMV_MSRB) 
                            Add TIME.Wait(0.1) after CPMU.Connect() statements.

   Supported Tester Model: MX/EX
	Required HW:
        OVI 	1,2
        FX1  	0,1,3,4,5,6,8,129,165,166,168,180
        DigHSB  25,26
        AwgHSB  27,28

	Load Board Name: SQA_xUT_LOADBOARD
	Simulation Supported: YES

   API's Tested:

        X       CPMU.CONNECT
        X       CPMU.DISCONNECT
        X       CPMU.GETCONNECTSTATE
        X       CPMU.SETSWITCHMODE
        X       CPMU.GETSWITCHMODE
        X       CPMU.GATE
        X       CPMU.GETGATESTATE
        X       CPMU.SETCLAMPSI
        X       CPMU.GETCLAMPIMAX
        X       CPMU.GETCLAMPIMIN
        X       CPMU.SETCLAMPSV
        X       CPMU.GETCLAMPVMAX
        X       CPMU.GETCLAMPVMIN

        X       CPMU.FORCEV
        X       CPMU.GETFORCEV
        X       CPMU.GETFORCEVRANGE
        X       CPMU.FORCEI
        X       CPMU.GETFORCEI
        X       CPMU.GETFORCEIRANGE
        X       CPMU.FORCE
        X       CPMU.GETFORCETYPE

        X       CPMU.SETINVALIDMEASUREVALUE
        X       CPMU.GETINVALIDMEASUREVALUE
        X       CPMU.SETMEASUREVRANGE
        X       CPMU.GETMEASUREVRANGE
        X       CPMU.SETMEASUREIRANGE
        X       CPMU.GETMEASUREIRANGE
        X       CPMU.SETMEASURESAMPLES
        X       CPMU.GETMEASURESAMPLES
        X       CPMU.SETMEASUREDELAY
        X       CPMU.GETMEASUREDELAY
        X       CPMU.SETMEASUREMETHOD
        X       CPMU.GETMEASUREMETHOD
        X       CPMU.INITIALIZEMEASURE
        X       CPMU.MEASUREVAVERAGE
        X       CPMU.MEASUREVSAMPLES
        X       CPMU.MEASUREIAVERAGE
        X       CPMU.MEASUREISAMPLES
        X       CPMU.CLEARMEASUREMENTS
        X       CPMU.MEASURE
        X       CPMU.GETMEASURETYPE
        X       CPMU.GETMEASUREMODE
        X       CPMU.READMEASUREAVERAGE
                CPMU.READMEASUREGANGED
                CPMU.READMEASURESAMPLES

        X       CPMU.INITIALIZE
        X       CPMU.GETCONSTRAINTS
