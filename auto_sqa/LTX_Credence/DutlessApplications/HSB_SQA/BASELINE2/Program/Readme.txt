This test was developed along with the Baseline two versions of the DIGHSB and AWGHSB instruments we continue to use it as it provides
a marker of how far the code for the HSB instruments may have regressed if any of the test in the HSB suite start to fail.

Hardware Required for the test:

EX Tester:

AWGHSB in slot 73
DIGHSB in slot 44  

HSB SYNTAX LOADBOARD 974-1210-00

Steps to run the program:
=========================
1) Calibrate the DIGHSB and AWGHSB instruments (calibrating OVI is also recomended)
2) Install the HSB SYNTAX LOADBOARD
3) load the Dec2_08_ex2.eva
4) wait for the Bin tool to appear and make sure you Pass_Onload
5) Run the program
6) make sure data is loged to the dataviewer and that the bin tool shows both sites passing
7) unload program and save dataviewer

Criteria for test Case to Pass
==============================
1) All above steps must complete with out error
2) Both sites must pass all test and show as passing in bin tool


Original Program created by Maksim Kutsman, Program reviesed to work with HSB SYNTAX LB by James Kondel
