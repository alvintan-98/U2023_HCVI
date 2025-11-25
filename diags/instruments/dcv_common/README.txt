Mon Apr 15 13:53:07 PDT 2013 - Lew Mullen

This directory is intended for diags tasks which are both instrument-independent and system-independent.

There should be no calls to instrument drivers,
and no calls to system-specific functions such as DMD services or StiIDrivers (Testscape).


2015-09-30 - Ben White
Purpose amended to allow instrument drivers that are common to all
testers, such as DMM.  Although drivers such as VI and DIGITAL offer
generic user APIs, they end up having dependencies to tester-specific
libraries (e.g.  libvis16.so), and such dependencies are not allowed
here.

