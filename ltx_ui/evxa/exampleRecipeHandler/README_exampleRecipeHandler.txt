exampleRecipeHandler: EVXA Client Demo
DESCRIPTION:
This is a simple EVXA client example program that registers to receive several EVXA state notifications.
It can be expaneded on to perform various tasks when the state of the tester or the test program changes.

TO BUILD THE EXECUTAGBLE:
Prerequisite:
Need CURI_1.12_2.201 or later installed to build and run this executable.

1. Copy the following files to a local directory:
    -argSwitches.cpp
    -argSwitches.h
    -cmdLineSwitches.h
    -evxaTester.cpp
    -evxaTester.h
    -exampleRecipeHandler.cpp
    -project.makefile
    -userInterface.cpp
    -userInterface.h

2. cd to that local directory

3. Create a symbolic link to the CURI makefile:
    ln -s /opt/ateTools/curi/unison/dev/makeTemplates/makefile.curi makefile

4. Verify that makefile is linked to /opt/ateTools/curi/unison/dev/makeTemplates/makefile.curi
    ls -l makefile
        - should indicate makefile is a link to the correct file

5. Start optool

6. From optool select Tools->xterm

7. In that xterm cd to the local directory containing the source files.

8. Compile the exampleRecipeHandler:
    - run this command for a 64bit Release build:
        make LIB_TYPE=TOOL MBITS_CURI=64
        creates the executable in the sub-directory Release/x86_64_3.10.0
    - alternatively run this command for a 64bit Debug build:
        make CFG=Debug LIB_TYPE=TOOL MBITS_CURI=64
        creates the executable in the sub-directory Debug/x86_64_3.10.0

9. To launch the executable:
    - in the xterm from optool cd to the directory that has the executable.
    - run the program:
        exampleRecipeHandler -t <tester_name> -c
    - to see additional debug data execute
        exampleRecipeHandler -t <tester_name> -c -d
