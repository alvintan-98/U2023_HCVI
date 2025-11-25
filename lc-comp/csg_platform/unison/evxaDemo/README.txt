DESCRIPTION:
This is an evxa example program. It listens to StateNotifications,
EvxioStreamsClient messages, and CommandNotifications.

The user can add functionality by adding code to the userInterface.cpp file
inside the given member functions.

TO BUILD THE EXECUTABLE
This makefile system builds the evxaDemo directory outside the vobs.
Prerequisite:
Need CURI installed to build and run this executable.

1) Copy the evxaDemo directory to a local area on a computer
that has CURI installed.
cp -rfL evxaDemo local_evxademo
2) in the local evxaDemo remove makefile.
3) Link the makefile from CURI into the local evxadem directory.
if unison: ln -s /opt/ateTools/curi/unison/dev/makeTemplates/makefile.curi makefile
if enVision: ln -s /opt/ateTools/curi/CURI/dev/makeTemplates/makefile.curi makefile

From optool select Tools->xterm
In that xterm cd to the evxaDemo directory.
In the evxaDemo directory run the command 
Default Debug build:
make
Release build:
make CFG=Release

This will build evxaDemo in the sub-directory Debug or Release

TO LAUNCH THE EXECUTABLE:
In the xterm from optool cd to the directory that has the executable.
You can rename the executable to something more meaningful to you.
Execute the command to run the evcxaDemo executable.
evxaDemo -t <tester_name> -c
This should be done after restart_tester.

