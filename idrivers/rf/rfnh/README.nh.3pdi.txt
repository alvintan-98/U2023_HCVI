This is the third party unison package for the NIGHTHAWK instrument.
Contents
- Overview
- How to Create a development environment:
- How to build from development area
- How to Install or Update 3rd party package on a tester from development area:
- How to load NIGHTHAWK 3rd party libraries
- 3pdi_install_nighthawk -h

-------------------------------------------------------------
Overview
The build will copy NIGHTHAWK config, driver, and diagnostic source files to the 3rd party area of the build into these directories:

$CUSTOMER_DIR/../addons/<arch>/NIGHTHAWK/<release>/<revision>/config
$CUSTOMER_DIR/../addons/<arch>/NIGHTHAWK/<release>/<revision>/idrivers
$CUSTOMER_DIR/../addons/<arch>/NIGHTHAWK/<release>/<revision>/diagnostics

The NIGHTHAWK driver and diagnostic libraries are then built in the 3rd party area of the build into these directories:

$CUSTOMER_DIR/../addons/<arch>/NIGHTHAWK/<release>/<revision>/<arch>/config
$CUSTOMER_DIR/../addons/<arch>/NIGHTHAWK/<release>/<revision>/<arch>/idrivers
$CUSTOMER_DIR/../addons/<arch>/NIGHTHAWK/<release>/<revision>/<arch>/diagnostics

where
release = /vobs/source/include/release_numbers/$(PROJECT)-number
revision = /vobs/idrivers/rf/rfnh/NIGHTHAWK.3pdiRevString

Note that NIGHTHAWK.3pdiRevString contains the revision (a single string with no carriage return, i.e. Rev1) and will be managed by the NIGHTHAWK team.

When the UNISON_ADDON_DEV environment variable is set to point to the addon directory, 
setenv UNISON_ADDON_DEV <addon_dir> 

i.e: 
setenv UNISON_ADDON_DEV $CUSTOMER_DIR/../addons/i686_linux_2.6.9

These library paths will be searched first over those in the build:
* The rules are revision has the highest precedence and developer wins over the /opt/unison_addon if they are equal.
$UNISON_ADDON_DEV/NIGHTHAWK/<release>/<revision>/<arch>/config
$UNISON_ADDON_DEV/NIGHTHAWK/<release>/<revision>/<arch>/idrivers
$UNISON_ADDON_DEV/NIGHTHAWK/<release>/<revision>/<arch>/diagnostics
/opt/unison_addon/<release>/<revision>/<arch>/config
/opt/unison_addon/<release>/<revision>/<arch>/idrivers
/opt/unison_addon/<release>/<revision>/<arch>/diagnostics

Instrument paths in build are searched next:
$CUSTOMER_DIR/plugins/hw/optional/ICPI/
$CUSTOMER_DIR/idrivers/rf/rfnh/
$CUSTOMER_DIR/idrivers/dsp/awgnh/
$CUSTOMER_DIR/idrivers/dsp/dignh/
$CUSTOMER_DIR/idrivers/clock/nh_clock/

-------------------------------------------------------------
How to Create a development environment:
* set_os <release>
* target <release>
* ct setview <your view>
* Change to /vobs/idrivers/rf/rfnh/ directory
cd /vobs/idrivers/rf/rfnh/

* Create a development area for NIGHTHAWK in /home/mickey/UnisonDev using 3pdi_install_nighthawk script

3pdi_install_nighthawk -c /home/mickey/UnisonDev
or
3pdi_install_nighthawk -c /home/mickey/UnisonDev -n NIGHTHAWK  -r Rev1

This will copy NIGHTHAWK fpga, config, idriver and dcv files from vobs to create 
/home/mickey/UnisonDev/NIGHTHAWK/U4.4.B2/Rev1

Note that -r is optional and takes precedence over the revision in NIGHTHAWK.3pdiRevString revision file.
If the revision file does not exit, the revision defaults to Rev1 unless the -r option is used.

Example
3pdi_install_nighthawk -c /home/mickey/UnisonDev

Will create development dir /home/mickey/UnisonDev/NIGHTHAWK/U4.1.B2/Rev1/


-------------------------------------------------------------
How to build from development area
* set_os <release>
* target <release>
* ct setview <your view>
* setenv UNISON_ADDON_DEV <addon_dir> 
* to build all libraries at once (drivers and diagnostics)
* change to directory $UNISON_ADDON_DEV/NIGHTHAWK/<release>/<revision>/
* gmake
* or
* gmake BUILD_TYPE=dbg
* libraries are installed in $UNISON_ADDON_DEV/NIGHTHAWK/<release>/<revision>/<arch>/

Example:
set_os <release>
target <release>
ct setview <your view>
setenv UNISON_ADDON_DEV /home/mickey/UnisonDev 

cd $UNISON_ADDON_DEV/NIGHTHAWK/U4.1.B2/Rev1

gmake
or
gmake BUILD_TYPE=dbg
  libraries are installed in $UNISON_ADDON_DEV/NIGHTHAWK/U4.1.B2/Rev1/<arch>/

* to clean all at once

cd $UNISON_ADDON_DEV/NIGHTHAWK/U4.1.B2/Rev1/
gmake clean

-------------------------------------------------------------
How to Install or Update 3rd party package on a tester from development area:
* log onto tester
* set_os <release>
* target <release>
* ct setview <your view>
* Change to /vobs/idrivers/rf/rfnh/ directory
* Become root to Install or Update revision of NIGHTHAWK for release from development area /home/mickey/UnisonDev using 3pdi_install_nighthawk script.
* Note the -u option is functionally identical to -i except that existing directories will be overwritten after a warning.

3pdi_install_nighthawk -i /home/mickey/UnisonDev/ -n NIGHTHAWK  -r Rev1
or
3pdi_install_nighthawk -i /home/mickey/UnisonDev/ -n NIGHTHAWK

Will install libraries from /home/mickey/UnisonDev/NIGHTHAWK/U4.1.B2/Rev1/<arch>/ 
into /opt/unison_addons/  directory.

Note that -r is optional and takes precedence over the revision in NIGHTHAWK.3pdiRevString revision file.
If the revision file does not exit, the revision defaults to Rev1 unless the -r option is used.

Example
3pdi_install_nighthawk -i /home/mickey/UnisonDev -n NIGHTHAWK -r Rev1

3pdi_install_nighthawk -u /home/mickey/UnisonDev -n NIGHTHAWK -r Rev1

Will install or update libraries in /opt/unison_addons/ with libraries from /home/mickey/UnisonDev/NIGHTHAWK/U4.1.B2/Rev1/<arch>/ 
directory.

-------------------------------------------------------------
How to load NIGHTHAWK 3rd party libraries
* log onto tester
* set_os <release>
* target <release>
* setenv UNISON_ADDON_DEV <addon_dir> 

i.e.
setenv UNISON_ADDON_DEV /home/mickey/UnisonDev
or 
setenv UNISON_ADDON_DEV $CUSTOMER_DIR/../addons/<arch>

* These library paths will be searched first over those in the build.
* The rules are revision has the highest precedence and developer wins over the /opt/unison_addon if they are equal.
$UNISON_ADDON_DEV/NIGHTHAWK/<release>/<revision>/<arch>/config
$UNISON_ADDON_DEV/NIGHTHAWK/<release>/<revision>/<arch>/idrivers
$UNISON_ADDON_DEV/NIGHTHAWK/<release>/<revision>/<arch>/diagnostics
/opt/unison_addon/<release>/<revision>/<arch>/config
/opt/unison_addon/<release>/<revision>/<arch>/idrivers
/opt/unison_addon/<release>/<revision>/<arch>/diagnostics


-------------------------------------------------------------
* 3pdi_install_nighthawk -h

3pdi_install_nighthawk                              LTXC                               3pdi_install_nighthawk

NAME
   3pdi_install_nighthawk - Install 3rd party unison addons

SUMMARY
   3pdi_install_nighthawk -c <dir> -n <name> -r <rev> 
   3pdi_install_nighthawk -i <dir> -n <name> -r <rev> 
   3pdi_install_nighthawk -u <dir> -n <name> -r <rev> 

SUMMARY
   3pdi_install_nighthawk -c <dir> [ -n <name> -r <rev> ] 
   3pdi_install_nighthawk -i <dir> [ -n <name> -r <rev> ] 
   3pdi_install_nighthawk -u <dir> [ -n <name> -r <rev> ] 

DESCRIPTION
   The 3pdi_install_nighthawk utility allows unison add-on developers to manage,
   develop, and install their addons for use with the Unison
   Driver Manager(UDM). Note that a vew and target must be set.

OPTIONS
   3pdi_install_nighthawk will prompt for any options that are required but not supplied.

   -c <dir>   Create a private development area.  Dir should be the 
              top level development area and not include the instrument
              or add-on name.  Those will be created underneath
              dir.  

   -i <dir>   Install the files in the specifed directory to /opt/unison_addon.
              Must be run as root.  The -i switch also requires -r, -n
              along with their respective arguments. The program
              will warn if /opt/unison_adons/<dir>/<name>/<rev>
              exists.

   -u <dir>   Install the files in the specifed directory to overwriting
              any existing files in /opt/unison_addon.

              Must be run as root.  The -u switch also requires -r 
              and -n along with their respective arguments.  This is 
              functionally identical to -i except that existing directories 
              will be overwritten after a warning.  

   -r <rev>   Addon revision i.e. Rev2.3.  It is important to have
              consistency with revision names since the UDM
              will use the highest number in left to right
              precedence. 
	      Note -r is optional. 
	      If the /vobs/source/idrivers/rf/rfnh/NIGHTHAWK.3pdiRevString revision file exists,
	      the -r option takes precedence.

   -n <name>  Addon name 
	      Note -n is optional. 
	      Default name is "NIGHTHAWK".


   -h         Print this help message.

EXAMPLES
  Assume NIGHTHAWK.3pdiRevString revision file contains Rev1.

  Create a development area for NIGHTHAWK in /home/mickey/UnisonDev
    # 3pdi_install_nighthawk -c /home/mickey/UnisonDev
    or
    # 3pdi_install_nighthawk -c /home/mickey/UnisonDev -n NIGHTHAWK  -r Rev1
     This will copy NIGHTHAWK fpga, config, idriver and dcv files from vobs to create 
     /home/mickey/UnisonDev/NIGHTHAWK/U4.4.B2/Rev1
    
  Install Rev1 of NIGHTHAWK for release U4.4.B2
    # 3pdi_install_nighthawk -i /home/mickey/UnisonDev/
    or
    # 3pdi_install_nighthawk -i /home/mickey/UnisonDev -n NIGHTHAWK -r Rev1
     This will copy library files from /home/mickey/UnisonDev/NIGHTHAWK/U4.2.B2/Rev1/<arch>  to create 
     /opt/unison_addons/NIGHTHAWK/U4.4.B2/Rev1

  Update Rev1 of NIGHTHAWK for release U4.4.B2
    # 3pdi_install_nighthawk -u /home/mickey/UnisonDev/
    or
    # 3pdi_install_nighthawk -u /home/mickey/UnisonDev -n NIGHTHAWK -r Rev1
     This will update library files from /home/mickey/UnisonDev/NIGHTHAWK/U4.2.B2/Rev1/<arch>  to overwriting 
     /opt/unison_addons/NIGHTHAWK/U4.4.B2/Rev1

FILES
  3pdi_install_nighthawk



