Test Case: PPMU_Glitch_Test (originated from /u/jolee/ltx/SPR/ChrisGlitch/PPMU_UsesCases; it has been attached to SPR132544)

Valid Releases: => R15.6.0 and later versions

Responsible Engineer: Jongseo Lee

Hardware needed: 
            - X series Tester with FX1 Digital or FX2, HS, HV hardware (EX or LX models)
            - TDS7254B Tek Digital Oscilloscope
            - Probes with 1 input, 1 output, and 1 trigger signals
	    - Small socket board and MC14503B device
            - C8086 native (18 sites) device loadboard
	    - GPIB from CPU to Oscilloscope 
	    - Ehernet cable
	    - A jumper cable to connect VCC to site6 from site 1. (It is only for the FX1 test on s50016 system) 

		Site assignment:
          		FX1 Ppmu : Site 6
          		FX2 Ppmu : Site 1
          		HS Ppmu : Site 5
          		HV Ppmu : Site 1
     		Associated Adapter Board(s):
          		FX1 using FX1_s50016_Site6_128to159
          		FX2 using FX2_s40010_s50016_Site1_0to31
          		HS using HS_s50016_Site5_64to95
          		HV using HV_dcvlx_Site1_0to31

     Channels, pins, pin groups,
     C8086       FX1      HS   FX2/HV         MC14503B
     -------------------------------------------------------------
                 site6  site5  site1    Socket Pin Out SBoard
        2        141    HS-76    13      12      IN5
        3        139    HS-77    11       9     OUT4   
        4        133    HS-74     5       4      IN2
        5        136    HS-75     8       3     OUT1   DIFF 2
        6        135    HS-72     7      10      IN4   
        7        134    HS-73     6       6      IN3   SE 1
        8        132    HS-70     4       2      IN1   DIFF 1
        9        140    HS-71    12      11     OUT5   
       10        137    HS-68     9       5     OUT2
       11        138    HS-69    10       7     OUT3   SE 2
       12        155    HS-85    27   
       13        149    HS-84    21      13     OUT6
       14        152    HS-87    24  
       15        151    HS-86    23      15     DIS B
       16        148    HS-89    20      14     IN6    TRIG
       17        150    HS-88    22       1     DIS A   
       VDD    HCOVI73  HCOVI13  HCOVI9   16
       GND                                8
     -------------------------------------------------------------

    PPMU mode tested
       FVMI, FIMV, and FNMV
       Connect and Disconnect 
       Re-Range V, Re-Range I
       FV Step, FI Step 
       DCL_MBB, DCL_BBM
       MEAS_DCL_MBB
       MEAS_DCL_BBM
       MEAS_DCL_CLOSED
       VM
       FI_1pA
       PAR_MEAS, SER_MEAS
         
    Test Limits
       Case 1 : If the scope vertical division is 1V.
         If glitches are greater than 0.3V or less than -0.3V, dump scope screen
         and log raw data into Dataviewer.  
       Case 2 : If the scope vertical division is 2V.
         If glitches are greater than 0.5V or less than -0.5V, dump scope screen
         and log raw data into Dataviewer.  

Purpose:
	Test PPMU Glitches on FX1, FX2, and HS X-Series Instruments.	
	File: Main_Glitch_Verify_Description_0329.xls in detail.
	Test Limits
       		Case 1 : If the scope vertical division is 1V.
         		 If glitches are greater than 0.3V or less than -0.3V, dump scope screen and log raw data into Dataviewer.
       		Case 2 : If the scope vertical division is 2V.
         		 If glitches are greater than 0.5V or less than -0.5V, dump scope screen and log raw data into Dataviewer.



Instructions:

This test should be run durring every pass of SQA for major releases. 

1. Set up testing environment with the following:
	  a. Turn on Oscilloscope
          b. Connect GPIB cable between Scope and CPU PC
          c. Connect Ethernet cable to scope
          d. Plug a probe into scope channel 1 to get waveform from input or output pin
          e. Plug a probe into scope channel 4 for Trigger
          f. Put C8086 Device Loadbaord on the tester
          e. Put small socket board at the site you want to test and make sure MC14503B is in the socket.
          g. Connect Trig probe to trigger pin on the small socket
          h. Connect input or output probe to input/output pin on the small socket
2. Check Scope setup
          Make sure the below 4 setups (used for this program) are in the setup menu.
               5 : p400uS_1V.set
               6 : p4mS_1V.set
               7 : p4mS_2V.set
               8 : p10mS_2V.set

3. Load test program (a. PPMU_UseCases_R01_MCsp.eva for FX1, FX2, and HS or b. PPMU_UseCases_R01_MCsp_HV.eva for HV)
4. Change AdapterBoard using Setup tab -> Active Object ->AdapterBoard
5. Open Operator variables Window and select the test flow type
          TestFlowType 0  : FVMI flow
                       1  : FIMV flow
                       2  : FVMI + FIMV flows
                       3  : No test or skip test
6. Clean Dataviewer window
7. Click Start button on the optool
          If a test fails, we need to have the following two transactions.
          a. Dump current screen and save it to the C:\Tekscope\images\Glitch\*.jpg
	  b. Raw test data in Dataviewer window
          Test Time
            FVMI Flow : About 0.7 hours, it is depended upon how many test are failed.
            FIMV Flow : About 1.2 hours, it is depended upon how many test are failed.
8. Post data comparison
          a. Save screen dump data for further investigation
          b. Save Dataviewer data into a file and replace it into the xls template.
             Data Template location : http://wiki.credence.com/wiki/index.php/GXG
                Section : Glitch Verification
                ....
                DataTemplate : Template for post data comparison.
          c.  Download the xls file and replace it with new data.


Note:

The data viewer should be examined to ensure no driver or error messages where loged
durring the loading or running of the program. There should also be no errors logged
to the error tool.

Upon running the program on a tester,receiving the good Passing bins, and noting that no
error messages where logged to the dataviewer or error tool, this program is considered
to be a Pass and should be logged as such in the SQA spreedsheet for a given release. 

Differences between FXx and HV :
    - HV PPMU doesn't have 2uA FI/MI Current Range
    - HV Voltage setup is little bit different from FXx.

=========================================================================================
Review documents: http://wiki.credence.com/wiki/index.php/GXG
2 issues  : 
1. Overshoot and/or undershoot during Connect FVMI at lower current ranges(200uA/20uA/2uA)
    - Even HSIO and DMD96 PE have this issue.
2. Positive and negative glitches during Connect FIMV    -> HW group confirmed that it is hot switching issue.
    - I didn't here that HW group will fix the problem.

Also we can't say it is Go-NoGo process. It is a kind of monitoring process.  
I think it should be something like this.

1.Take some data
2.Check failing waveforms one bye one    
3.Check any other problem except known issues
4.If we find another issue, report it to HW or SW group.

It is 100% my opinion so Stuart will have another idea.

Regards,
JS

This would be a good subject for our test strategy meeting.  Some ideas:
     1. Set the limits in the program to the Maxim spec, and report 
failures every SQA run.
         a. Perhaps create a waiver system, where each SQA failure is 
recorded and the core team presents this waiver list at the phase gate 
review
     2. Set the limits empirically so they pass reliably, and file SPRs 
for all limits that are over the Maxim glitch spec.

Since the goal of SQA is to accurately report the state of the system 
for each release it is not necessary to fix all of the glitch problems 
before accepting an SQA program.  However, it is necessary to provide 
visibility to the business of the issues.

Even if #2 is what we choose, there is value in running the program.  If 
a very large glitch is introduced that would definitely blow up parts, 
the program would still discover it.  We did have 7V glitches before, so 
those are possible.  Now the glitches are all <1V.

I think option #1 is a better way to go.  The downside is that it means 
implementing a new process, and that is a significant amount of work.

Please comment,
Stuart
