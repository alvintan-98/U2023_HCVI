OVERVIEW

The "ttr.pl" script is used to capture, save and analyze the time it takes to test a PART in enVision++. This information may prove critical in enabling management make informed decisions regarding the viability of an enVision++ OS release.

The PART is tested 150 times and each test time is logged to the "testtime" database (mySQL on penguin.ltx.com). For purposes of discussion, the released version of enVision++ is labeled the previous version and the version under consideration for release is labeled the current version. The collection of test times is arranged into a data set of 150 test times.  
 

Ratio of previous to current OS :
The previous data set is averaged.  The current data set is also averaged.  The ratio between the current and the previous is defined as AVG(current) divided by AVG(previous).  
If the ratio is 1, there is no test time change release to release.  If the ratio < 1, a test time improvement is realized release to release.  If the ratio > 1, a test time penalty is realized release to release.
 
Currently, LTX management has defined the following customer devices for TTM:
1.)     C8086
2.)     R3010 (Reduced Patterns)
3.)     R3010 (Full Patterns)
4.)     Shinola
5.)     Breaker
6.)     C6201
7.)     Sap Red
8.)     TI Cobba
9.)     Philips VP40578 (OneC)
10.)    TGENY
11.)    TGENX
12.)    5406
13.)    5416
14.)    6202
15.)    6203
15.)    Houdini (5410)
17.)    Alice
18.)    ACX101
19.)    Mysticom Phi
20.)	ACX100
 
This list may change at any time. Whenever that happens, this list must be updated in the "ttr.pl" script. 

TTM Data Collection :
The Perl script then makes a connection to the "testtime" database located on penguin.ltx.com. Next, the counters are reset via:
 cex: "-command  set_exp TestProgData.CurSiteSerial 1".  

Thereafter, the data collection begins.  The TTM is posted to the "testtime" DB in real-time while the user is provided with an indication of progress including: 
1.)     The loop count (0-149), 
2.)     The return status from cex (0 - Good, all others are error condition), 
3.)     The actual test time, and 
4.)     The hardware bin count (for multi site, the number is the aggregate).
5.)	At the end of the script execution, the user is provided immediate feedback, the delta, between the current and previous enVision++ OS.



INSTALLATION

For the "ttr.pl" script to run, you need to install a valid distribution of the Perl freeware for your platform. We recommend version 5 or better. See http://www.perl.com/.




STEPS FOR USING ttr.pl

1.)     Reboot the workstation
2.)     Set OS to the desired OS to be tested
3.)     Restart Tester
4.)     Start "launcher"
5.)     Load Test Program
5.)     Press "start" a couple of times times to resolve patterns and timing
6.)     run the ttr.pl

Usage : ttm.pl <tester> 
For example: 
prompt> ttr.pl isis
will invoke the Perl script for the tester "isis" in Dallas, TX.  The script will ask the following questions presented with an explanation.
 
"Local Build ? " - is the enVision++ release local to this workstation? Y/N  
"Sun TC ? " - does this workstation have a Sun Tester Controller? Y/N 
"Is Test Program Local ? " - is the test program (.eva) on this workstation? Y/N
"Test Program ? " - which device from the list are you testing? #
"Memory Size ? " - How much memory is on the workstation? #
"CPU ? " - select the CPU type? #
"Number Of Sites ? " - how many sites on the load board? #
"Release Name ? " - enter the enVision++ release? TEXT
"Digital Type ? " - enter the FUSION type? #
"Customer Name ? " - enter the customer name? TEXT
"Previous OS ? " - enter the previous OS, if any? TEXT
"Hardware Bin Name? " - enter HW bin 1 name (see bin tool)? TEXT
 
WHERE: 	Y/N 	- For all Y/N questions (upper case only!) 
	TEXT 	- Free form text
	# 	- Enter the number corresponding to the desired answer.





OUTPUT TO STDOUT :

1.)     Prompts for user input
2.)     Indications of the status of the script execution
3.)   At the end of the script execution, the user is provided immediate feedback, the delta, between the current and previous enVision++ OS.



 
TTM WEB-BASED REPORTING
                                                                              
The Perl script performs a single report for one PART for two versions of the enVision++ OS.  A series of reports is available for a more complete view of the impact of the impending OS release.  The report is available at this URL: 
http::/pdeng.ltx.com/~sqa/cgi-bin/testtimereport.cgi

The cgi script is actually stored in 
/user/sqa/public_html/cgi-bin/testtimereport.cgi . 

Presently, four types of reports are available: 
1.)     Comparison for 2 Selected Builds
2.)     Analysis of all Datasets
3.)     CPU Comparison 
4.)     Dump a Dataset



1.)	Comparison for 2 Selected Builds :                                                                              
This report will show the PARTs test for the two selected version of the enVision++ OS. Select the previous and the current versions and press the "Run Comparison Report" button.  The compilation of this report may take some time.  Please be patient and watch the status indicator at the bottom of the browser. Upon completion, the report will list the Customer, DUT, Sites, CPU, Performance Ratio, Current OS Average, and Previous OS Average. The Performance Ratio column is of particular importance. Ratios where test times have increased are presented in red. Ratios where test times have decreased are presented in green.
 

2.)	Analysis of all Datasets :
This report will present all data sets with the program (DUT), number of sites, Min and Max test time, the average test time, the range, the range ratio, number of test iterations, the version of the enVision++ OS release, and the name of the user.
 
3.)	CPU Comparison :
This report compares the average test time for all the PARTs in selected enVision++ OSs' (currently only for 450 vs 300 MHz CPUs).

4.)	Dump a Dataset :
Choose a data set from the list provided and a graph of the data points is provided.  This is an excellent portrayal of the test times at a glance.  The user may use the graph to detect any inconsistencies in the collected data. 


SOME KNOWN BUGS/WEAKNESSES

1.)     The user is required to present input to ttr.pl only in uppercase.
2.)     Any hangs/halts/interrupts/delays that occur during the execution of the cex commands has a direct adverse effect on the recorded TTM. 
3.)     (2) above inserts a level of uncertainty over the validity of the collected data sets.
4.)     When cex hangs, there is no feedback to the user regarding the fatal event (e.g. via a time-out).
5.)     Since the user may have to halt the script
6.)     The required prompts/response embedded in the script makes running it tedious and time consuming (we may need a separate TTM for the ttr.pl script).
7.)     (4) above opens the TTM process to user errors from the user entries.
8.)     Many of the required user inputs can easily be acquired programmatically
9.)     The script does not take advantage of the TTM-related data captured in the TestProgData" data structure (which is also accessible via cex commands).
10.)    The script does not do comprehensive checks for error conditions (e.g. the check for the existence of the “nicif” process before calling the cex commands).


