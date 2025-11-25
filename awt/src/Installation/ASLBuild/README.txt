Jesse Block, 2005.03.30


Updated the project to utilize the following aliases.  These are configured through Tools > Aliases.

IS_HOME -- Install location of InstallShield.  This is an automatic alias and will be already defined.

AWT_VIEW_ROOT -- Drive location containing the awt view to use.  
  For example, "Z:".

XTOS_TOOLS_DELIVERY_DIR -- Root directory containing the latest awt and fct files.
  For example, "C:/xTOS_Tools_Delivery_Dir".

AWT_VER -- current version (corresponding to the directory name) of AWT.  
  For example, "v3.0.8".

FCT_VER -- curretn version (corresponding to the directory name) of FCT.
  For example, "v2.0.13".


Other notes from 2004.10.09 (#2 and 3) still apply.

-----

(Rod Roberson, 2004.10.09)

Please Note: As of 10/9/04, this project has a couple of dependencies that 
need to be addressed to make the build more generic.

1) In the ASLAWTFCT.xml file (InstallShield project file) we are 
hard-coding the paths to obtain the required files for both awt and fct. 
This needs to be addressed, but until it is, if you do this build you need 
to modify the xml file to find the latest awt and fct files. Generally, 
this should just be a path change. For example, awt files are being 
found in C:/xTOS_Tools_Delivery_Dir/awt/v3.0.6. This needs to be modified. 
The same holds true for fct. 

2) ComponentRegistry.xml resides in the directory where this README 
exists. If there are changes required for that file, then modify it here 
and do not use the one for the sapphire build. We will try to address this 
issue at a later time. (This is a rush order.)

You must build this, at least at this time, through the InstallShield 
Multi-platform 4.5 user interface.
