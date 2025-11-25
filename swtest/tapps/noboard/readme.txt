

                      The "noboard" program
                      ---------------------


Purpose: The noboard program is meant to test basic PWT functions. It
does not use a loadboard. All pins are run in bi-directional mode such
that each pin measures it's own stimulus signal.  The tester may 
require that a dummy loadboard be installed on the testhead.

Patterns: The program is setup to be run with epf pattern binaries. It
should be run with enVision++ version R10.9.0 and beyond.

Instructions: To run this program from the vob you need to change dir
to the noboard directory. Then launch enVision++. At the Operator Tool,
launch a xterm from the Tools menu (this is the easiest way to execute
the correct version of the epc command. In this xterm, execute the 
following command:

    % epc -c noboard.eva

This should create the patterns binaries in the "epfs" directory.

