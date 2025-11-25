fademo README

fademo - tool that acts like host for SECS-GEM interface.
hcfg - directory needed at same level as fademo.  Contains configuration files needed by fademo.

Need to append to LD_LIBRARY_PATH to add lib from fademo_dir
setenv LD_LIBRARY_PATH ${LD_LIBRARY_PATH}:path_to_lib


fademo runs on linux platform.  This version was compiled on Cnt6.2 workstation and runs on a Cnt6.2 workstation.

Inside hcfg directory are configuration files.

hostcfg.xml
	The HostData section needs to be modified for your use.
	EqNetAddress - IP address of the equipment to talk to.
		     if fademo is run on same workstation as equipment then use  "127.0.0.1"
	EqNetPort - Port address to talk to the equipment.
	ProcessStateVID - Equipment ProcessState State Variable ID.
	ProcessStateChangeCEID - Equipment Process State Change Collection Event ID.
	ProcessStates - Equipment List of Process State Description
	ControlStateVID - Equipment Control State Variable ID.
	ControlStateLocalCEID - Equipment Control State Local Collection Event ID
	ControlStateRemoteCEID - Equipment Control State Remote Collection Event ID
	ECChangedCEID - Equipment constant value change Collection Event ID.
	PPExecNameVID - Equipment currently selected Process Program State Variable ID
	PPChangeCEID - Equipment Process Program change Collection Event ID

smlmsg.xml
	This file allows you to add any Message to send to the equipment.
	Within the Body section of the file you can add messages.
	Follow the format of the existing messages


When fademo is started a fademo.log file is generated. This captures all transactions by fademo.

To start fademo
from the command line type ./fademo.
The fademo gui should appear.
Use the equipment to generate a recipe to be loaded from fademo.
"Select equipment process programs" has a pulldown to select recipe to load.
Use the PP-SELECT button to load the recipe onto the equipment.

Click the Send SML button to get a panel to send SML commands.
From the panel use the pulldown to see the list of commands that can be sent.
The commands come from the smlmsg.xml file.

There are somei issues with fademo but for the most part it works good.
Exiting fademo does not work all the time if connected to the equipment.
Better to shutdown the equipment and then exit fademo.  Or kill fademo from command line.

