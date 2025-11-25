The purpose of this directory is to have a test bed to try out when
switching to a new version of Doxygen. The files used here as doxygen
mark-up source are meant to be a short version representative of the
API help that we create, using all of the mark-up commands we use.

To try a new doxygen version, first set up the makefile to run using
the existing version. Run the build by using "make" in the shell from
this directory. Then change the makefile to point to the new version,
and run again. You can compare the outputs in the two
sample_html-${VERSION}/html directories. You can compare the results
using the CompareDoxOut.ksh script, and you can examine the output in
two browsers side-by-side. It is easier to see if text content has been
changed by comparing the man page output.

When setting up for the new version you can use doxygen to update the 
configuration file:
    cp old.cfg new.cfg
    new_doxygen -s -u new.cfg
    
