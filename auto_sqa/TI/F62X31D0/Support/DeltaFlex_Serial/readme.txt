If you have 10.3.1 or later copy the Makefile.timers to Makefile.
Otherwise use the Makefile.notimers which has by default been
copied to Makefile.

To compile for your release:
	setenv TARGET_NAME <enVision release>
	source enVenv
	make

Then make sure the evso file is in the directory where enVision starts or
in the path where it searches for dynamic link libraries. The ti_handler.cfg
file is a text file which controls operation of the EIM. This should be placed
in the directory wher enVision starts or have a path specified to it by
setting the TI_HANDLER_CFG_FILE envronment variable. The environment variable
is recommended to ensure that the file is loaded, otherwise defaults will be
used (which will work fine in any case.)
	setenv TI_HANDLER_CFG_FILE /node/mydir/cfgfiles/ti_handler.cfg

You can also simply place all the files in your tm_src directory and use
the auto-compile feature of enVision. (The Makefile requirements still apply.)

In order to see messages from the EIM you should source the runeim file. The
terminal window that you do this in will then receive output from the EIM.
This requirement will be eliminated soon.

Until 10.3.1 is available the Handler_Ready_Timeout parameter in the cfg file
controls the time in ms that the EIM will wait for a ready to test condition
from the handler. After that it times out and goes into an error state. If this
happens, reset enVision to clear the error and continue. You may find the 2 min
setting too short; feel free to increase it. If you have 10.3.1+ then you may
feel free to greatly increase this timeout as the polling loop will no longer
be tying up the EIM process while waiting for parts.


If there are any questions contact me in Dallas TX, USA:
	Michael Holman
	michael_holman@ltx.com
	972 578-1006

