Command Line Test Scripts
=========================
Revision History:
7/7/03		dh	initial 

The cmdLineTest directory contains the c-shell scripts necessary
to run a command line test under the unit test framework using 
the appropriate config file(s) in unitTest/bin.

Interface commands to be tested:
================================
This is a listing of all functions that need to be tested, taken 
from the 'Test Executive Software requirement Specification'.

load <jobfile.job> <myjob>

run
run continues
run loop <number>

pause fct
pause dct
pause fail
pause API <api_name>

eot

log <all/fail/off>
log count <number>
log setOutput <file name>
log getOutput

site <on/off> <site number>
site status

setPeriod <timing> <waveform table> <signal> <value>
getPeriod <timing> <waveform table> <signal>
setTiming <Timing> <waveform table> <signal> <wfc> <edge1> <edge2> <edge3>
getTiming <Timing> <waveform table> <signal> <wfc>

setVih <dc levels> <signal> <value>
getVih <dc levels> <signal>
setVil <dc levels> <signal> <value>
getVil <dc levels> <signal>
setVol <dc levels> <signal> <value>
getVol <dc levels> <signal>
setVoh <dc levels> <signal> <value>
getVoh <dc levels> <signal>
setVforce <dc levels> <signal> <value>
getVforce <dc levels> <signal>
setIforce <dc levels> <signal> <value>
getIforce <dc levels> <signal>
setIrange <dc levels> <signal> <value>
getIrange <dc levels> <signal>
setVClamp <dc levels> <signal> <value>
getVClamp <dc levels> <signal>
setIClamp <dc levels> <signal> <value>
getIClamp <dc levels> <signal>

ftest

setDelay pmu <delay time>
ppmuTest

setDelay DPS <DPS number> <delay time>

setPattern <pattern file> <signal> <start_vec> [stop_vec] <pattern_data>
getPattern <signal> <start_vec> [stop_vec]

override <on/off>

summary setOutput <file name>
summary

exit

Strategy
========
Write in all possible tests, then comment out those not supported in Sept.
After Sept. demo, start running those that are suuported in next release.

Run from a shell script, return numbers which will allow some interpretation
in the test itself and log detailed error information into the error file, 
EH_errorLog, using append >>, so extra information will be picked up and added
into the test log at the end.  Echo in the test name and date, then the
message.

Return the following values:
0 = everything OK
1 = failed at least one test
2 = couldn't find the executable
3 = not implemented

Will need to set up at least two config files, one for things which run on 
hardware and those which can be tested in offline mode.  This will require
one test for each, and a number of scripts to be called by each in some kind
of logical grouping.

Everything appears to require a working test program to initially load 
waveform and other tables.  

First, run a script which tests the basic ability to run a test program.
The commands tested here should be run, pause, eot, ftest, exit, load,
summary, override, site.

Second, check the datalog functionality.  Check the log functions.

Third, check DC levels, ie Vih, Vil, Voh, Vol, Vforce, Iforce, Irange,
VClamp, IClamp.

Fourth, check timing, ie set and get period and timing.

Fifth, check set and get pattern.

Sixth, miscellaneous stuff, such as setDelay and ppmuTest.
