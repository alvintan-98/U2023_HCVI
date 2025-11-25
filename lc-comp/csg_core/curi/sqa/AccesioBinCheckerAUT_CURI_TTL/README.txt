AccesioBinCheckerAUT_CURI_TTL
Requires: USB-TTL
Unison Release: U1803+
Operating System: C7+
64-bit required? (when applicable): 64b
Configuration File:  
Compile Directory/Makefile:  

==========================================================================================
DO NOT EDIT THE HEADER OF THIS FILE - The information is used by the run.py script
Any additions/modifications should go below this point!!!
==========================================================================================

AccesioBinChecker CURI ACCESIO TTL-USB TESTING INSTRUCTIONS:

Summary
This test procedure is for SQA to make sure that the Current Software works with both the CURI driver 
and the Accesio TTL-USB interface correctly. This test should be run with every qualification tests pass for 
a new Software release. It should also be run to verify a new version of the CURI or TTL-USB drivers with existing releases. 
There are two sections to this test: a Parallel and a Serial option. Both sections need to be tested for the Test 
to be considered valid. However They can be run at separate times, as the flows are not dependant on each other.

Requirements

- Workstation with Accesio TTL-USB interface

- The latest CURI and USB-TTL Driver Packages

- (UHIB Testing Box with updated firmware)

- Unison U1803 or later (U1709 can work, but you will need to copy the BinChecker program from a U1803 build locally and compile and use that instead of the one in the build)

Preliminary Setup

1 Install the latest CURI and USB-TTL drivers on the workstation

2 The release manager or SQA Manager is responsible for provided the information on which TTL and CURI drivers should be tested.

- CURI driver can be found on the network in the following location: /csc/proj/atetools/curi/
- TTL driver can be found on the network in the following location: /user/sw-opt/LTXCpkgs/LTXCusbttl/LTXCusbttl-2.0-1.x86_64.rpm

3 Please see the Documentation in Installing unison on Linux section of the manual set.

4 Remove the Current CURI and TLL driver if they need to be updated

  - Install new versions of CURI and TLL if needed

5 Hook the UHIB Test Box up to the Workstation

6 Set_os to the target release

7 Launch optool

8 Load the BinChecker.una program from /ltx/test_programs/BinChecker/Program

9 From the optool gui select "Setup"->"External Equipment"

  - In the pop gui find and select UHIB_Accesio_LLevel_Binary in the External Interface Object Window

  - Insure that UHIB_Accesio_LLevel_Binary is then selected in the  Equipment in Object Window

  - Select ok in the setup External Equipment gui

  - Press the Start Prober/Handler button in optool

Test Execution

Serial Testing

1.       Set the UHIB Test Box switches as follows:

a.       Config 4:D, 3:U, 2:D, 1:D

           i.      (position number: switch setting)

          ii.      (D = Down, U=Up)

b.      Start H/L = L

c.      Start LVL/PLS = LVL

d.      EOT H/L = L

e.      Single/Repeat = SINGLE

f.        Site Select 4:U, 3:U, 2:U, 1:U

2.       Select Operator Variables button in optool

a.       Set The Following Parameters

b.      Max HardwareBin = 31

c.       RandomBinning = False

d.      Site1ConstBin = 2

e.      Site2ConstBin = 1

f.       Site3ConstBin = 4

g.       Site4ConstBin = 8

3.       Click Apply in the Operator Variable Window

4.       Press START on the UHIB Test Box

5.       Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 2  ON

c.      Bin 2 LED 1 ON

d.      Bin 3 LED 3 ON

e.      Bin 4 LED 4 ON

 

6.       Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 2

b.      Site2ConstBin = 4

c.       Site3ConstBin = 8

d.      Site4ConstBin = 16

7.       Click Apply in the Operator Variable Window

8.       Press START on the UHIB Test Box

9.       Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 2  ON

c.       Bin 2 LED 3 ON

d.      Bin 3 LED 4 ON

e.      Bin 4 LED 5 ON

 

10.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 4

b.      Site2ConstBin = 8

c.       Site3ConstBin = 16

d.      Site4ConstBin = 1

11.   Click Apply in the Operator Variable Window

12.   Press START on the UHIB Test Box

13.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 3 ON

c.       Bin 2 LED 4 ON

d.      Bin 3 LED 5 ON

e.      Bin 4 LED 1 ON

 

14.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 8

b.      Site2ConstBin = 16

c.       Site3ConstBin = 1

d.      Site4ConstBin = 2

15.   Click Apply in the Operator Variable Window

16.   Press START on the UHIB Test Box

17.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 4 ON

c.       Bin 2 LED 5 ON

d.      Bin 3 LED 1 ON

e.      Bin 4 LED 2 ON

 

18.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 16

b.      Site2ConstBin = 1

c.       Site3ConstBin = 2

d.      Site4ConstBin = 4

19.   Click Apply in the Operator Variable Window

20.   Press START on the UHIB Test Box

21.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 5 ON

c.       Bin 2 LED 1 ON

d.      Bin 3 LED 2 ON

e.      Bin 4 LED 3 ON

 

22.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 31

b.      Site2ConstBin = 31

c.       Site3ConstBin = 31

d.      Site4ConstBin = 31

23.   Click Apply in the Operator Variable Window

24.   Press START on the UHIB Test Box

25.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LEDs 1-5 ON

c.       Bin 2 LEDs 1-5 ON

d.      Bin 3 LEDs 1-5 ON

e.      Bin 4 LEDs 1-5 ON

 

26.   Change the following switches on the UHIB Test Box

a.       Site Select 4:D

27.   Press START on the UHIB Test Box

28.   Verify results on UHIB Test Box

a.       EOT 1-3 LEDs ON

b.      Bin 1 LEDs 1-5 ON

c.       Bin 2 LEDs 1-5 ON

d.      Bin 3 LEDs 1-5 ON

e.      Bin 4 LEDs 1-5 OFF

 

29.   Change the following switches on the UHIB Test Box

a.       Site Select 3:D

30.   Press START on the UHIB Test Box

31.   Verify results on UHIB Test Box

a.       EOT 1-2 LEDs ON

b.      Bin 1 LEDs 1-5 ON

c.       Bin 2 LEDs 1-5 ON

d.      Bin 3 LEDs 1-5 OFF

e.      Bin 4 LEDs 1-5 OFF

 

32.   Change the following switches on the UHIB Test Box

a.       Site Select 2:D

33.   Press START on the UHIB Test Box

34.   Verify results on UHIB Test Box

a.       EOT 1 LEDs ON

b.      Bin 1 LEDs 1-5 ON

c.       Bin 2 LEDs 1-5 OFF

d.      Bin 3 LEDs 1-5 OFF

e.      Bin 4 LEDs 1-5 OFF

 

35.   Change the following switches on the UHIB Test Box

a.       Site Select 2:U

b.      Site Select 1:D

36.   Press START on the UHIB Test Box

37.   Verify results on UHIB Test Box

a.       EOT 2 LEDs ON

b.      Bin 1 LEDs 1-5 OFF

c.       Bin 2 LEDs 1-5 ON

d.      Bin 3 LEDs 1-5 OFF

e.      Bin 4 LEDs 1-5 OFF

 

38.   Change the following switches on the UHIB Test Box

a.       Site Select 3:U

b.      Site Select 2:D

39.   Press START on the UHIB Test Box

40.   Verify results on UHIB Test Box

a.       EOT 3 LEDs ON

b.      Bin 1 LEDs 1-5 OFF

c.       Bin 2 LEDs 1-5 OFF

d.      Bin 3 LEDs 1-5 ON

e.      Bin 4 LEDs 1-5 OFF

 

41.   Change the following switches on the UHIB Test Box

a.       Site Select 4:U

b.      Site Select 3:D

42.   Press START on the UHIB Test Box

43.   Verify results on UHIB Test Box

a.       EOT 4 LEDs ON

b.      Bin 1 LEDs 1-5 OFF

c.       Bin 2 LEDs 1-5 OFF

d.      Bin 3 LEDs 1-5 OFF

e.      Bin 4 LEDs 1-5 ON

 

44.   Unload Program

Switch to Parallel Testing

1.       Load the BinChecker.una program from /ltx/test_programs/BinChecker/Program

2.       From the optool gui select "Setup" -> "External Equipment"

a.       In the pop gui find and select "UHIB_Accesio_LPulse_Parallel" in the External Interface Object  Window

         i.      Insure that UHIB_Accesio_LPulse_Parallel is then selected in the Equipoment in Object Window

b.       Select ok in the setup External Equipment gui

3.       Press the Start Prober/Handler button in optool

4.       Change the following switches on the UHIB Test Box

a.       Config 2:U

b.       Config 1:U

c.       Start LVL/PLS = PLS

d.       Site Select 3:U

e.       Site Select 2:U

f.        Site Select 1:U

5.       Select Operator Variables button in optool

a.       Set The Following Parameters

b.      Max HardwareBin = 31

c.       RandomBinning = False

d.      Site1ConstBin = 2

e.      Site2ConstBin = 1

f.        Site3ConstBin = 3

g.       Site4ConstBin = 4

6.       Click Apply in the Operator Variable Window

7.       Press START on the UHIB Test Box

8.       Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 2  ON

c.       Bin 2 LED 1 ON

d.      Bin 3 LED 3 ON

e.      Bin 4 LED 4 ON

 

9.       Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 2

b.      Site2ConstBin = 1

c.       Site3ConstBin = 1

d.      Site4ConstBin = 1

10.   Click Apply in the Operator Variable Window

11.   Press START on the UHIB Test Box

12.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 2  ON

c.       Bin 2 LED 1 ON

d.      Bin 3 LED 1 ON

e.      Bin 4 LED 1 ON

 

13.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 2

b.      Site2ConstBin = 2

c.       Site3ConstBin = 2

d.      Site4ConstBin = 2

14.   Click Apply in the Operator Variable Window

15.   Press START on the UHIB Test Box

16.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 2 ON

c.       Bin 2 LED 2 ON

d.      Bin 3 LED 2 ON

e.      Bin 4 LED 2 ON

 

17.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 3

b.      Site2ConstBin = 3

c.       Site3ConstBin = 3

d.      Site4ConstBin = 3

18.   Click Apply in the Operator Variable Window

19.   Press START on the UHIB Test Box

20.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 3 ON

c.       Bin 2 LED 3 ON

d.      Bin 3 LED 3 ON

e.      Bin 4 LED 3 ON

 

21.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 4

b.      Site2ConstBin = 4

c.       Site3ConstBin = 4

d.      Site4ConstBin = 4

22.   Click Apply in the Operator Variable Window

23.   Press START on the UHIB Test Box

24.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 4 ON

c.       Bin 2 LED 4 ON

d.      Bin 3 LED 4 ON

e.      Bin 4 LED 4 ON

 

25.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 5

b.      Site2ConstBin = 5

c.       Site3ConstBin = 5

d.      Site4ConstBin = 5

26.   Click Apply in the Operator Variable Window

27.   Press START on the UHIB Test Box

28.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 5 ON

c.       Bin 2 LED 5 ON

d.      Bin 3 LED 5 ON

e.      Bin 4 LED 5 ON

 

29.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 6

b.      Site2ConstBin = 6

c.       Site3ConstBin = 6

d.      Site4ConstBin = 6

30.   Click Apply in the Operator Variable Window

31.   Press START on the UHIB Test Box

32.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 6 ON

c.       Bin 2 LED 6 ON

d.      Bin 3 LED 6 ON

e.      Bin 4 LED 6 ON

 

33.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 7

b.      Site2ConstBin = 7

c.       Site3ConstBin = 7

d.      Site4ConstBin = 7

34.   Click Apply in the Operator Variable Window

35.   Press START on the UHIB Test Box

36.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 7 ON

c.       Bin 2 LED 7 ON

d.      Bin 3 LED 7 ON

e.      Bin 4 LED 7 ON

 

37.   Change the Following Setting in Operator Variable Window

a.       Site1ConstBin = 8

b.      Site2ConstBin = 8

c.       Site3ConstBin = 8

d.      Site4ConstBin = 8

38.   Click Apply in the Operator Variable Window

39.   Press START on the UHIB Test Box

40.   Verify results on UHIB Test Box

a.       EOT 1-4 LEDs ON

b.      Bin 1 LED 8 ON

c.       Bin 2 LED 8 ON

d.      Bin 3 LED 8 ON

e.      Bin 4 LED 8 ON

 

41.   Change the following switches on the UHIB Test Box

a.       Site Select 4:D

42.   Press START on the UHIB Test Box

43.   Verify results on UHIB Test Box

a.       EOT 1-3 LEDs ON

b.      Bin 1 LED 8 ON

c.       Bin 2 LED 8 ON

d.      Bin 3 LED 8 ON

e.      Bin 4 LED 8 OFF

 

44.   Change the following switches on the UHIB Test Box

a.       Site Select 3:D

45.   Press START on the UHIB Test Box

46.   Verify results on UHIB Test Box

a.       EOT 1-2 LEDs ON

b.      Bin 1 LED 8 ON

c.       Bin 2 LED 8 ON

d.      Bin 3 LED 8 OFF

e.      Bin 4 LED 8 OFF

 

47.   Change the following switches on the UHIB Test Box

a.       Site Select 2:D

48.   Press START on the UHIB Test Box

49.   Verify results on UHIB Test Box

a.       EOT 1 LED ON

b.      Bin 1 LED 8 ON

c.       Bin 2 LED 8 OFF

d.      Bin 3 LED 8 OFF

e.      Bin 4 LED 8 OFF

 

50.   Change the following switches on the UHIB Test Box

a.       Site Select 1:D

b.      Site Select 2:U

51.   Press START on the UHIB Test Box

52.   Verify results on UHIB Test Box

a.       EOT 2 LED ON

b.      Bin 1 LED 8 OFF

c.       Bin 2 LED 8 ON

d.      Bin 3 LED 8 OFF

e.      Bin 4 LED 8 OFF

 

53.   Change the following switches on the UHIB Test Box

a.       Site Select 2:D

b.      Site Select 3:U

54.   Press START on the UHIB Test Box

55.   Verify results on UHIB Test Box

a.       EOT 3 LED ON

b.      Bin 1 LED 8 OFF

c.       Bin 2 LED 8 OFF

d.      Bin 3 LED 8 ON

e.      Bin 4 LED 8 OFF

 

56.   Change the following switches on the UHIB Test Box

a.       Site Select 3:D

b.      Site Select 4:U

57.   Press START on the UHIB Test Box

58.   Verify results on UHIB Test Box

a.       EOT 4 LED ON

b.      Bin 1 LED 8 OFF

c.       Bin 2 LED 8 OFF

d.      Bin 3 LED 8 OFF

e.      Bin 4 LED 8 ON

 

59.   Unload the Program and close Optool

Conditions For a Passing Test:

  - All steps in this procedure need to be executed

  - In Any step only the LEDs indicated should be on

  - There should be no messages going to dataviewer or Error Tool
