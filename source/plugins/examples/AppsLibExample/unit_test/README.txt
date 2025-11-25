Application Library Example
---------------------------
This example consists of the following:
- A plugin that makes additional APIs available to Unison applications.
- API documentation in HTML format generated from the plugin header file.
- A Unison application used for the development of the APIs as an application library.
- Unit tests.

1. Source files
The header file for the APIs is in the "plugin/include" subdirectory.
The APIs are annotated with Doxygen-compliant comments to allow documentation to be
produced automatically. The APIs are defined in a name space to prevent collisions
with identical symbols. There are two objects holding one API each - MYMATH and
MYDRV. The former demonstrates how built-in functions can be used in the
implementation and the latter shows usage of driver APIs. 
The API methods are defined as static, similar to the Unison built-in
functions and driver APIs.

The source file is in the "plugin" subdirectory. Using global symbols for internal
purposes is discouraged and if it really has to be done, the symbols should be
defined as static in order to be kept invisible to the rest of the system.

2. Building
The example in the 3pdi kit is built and ready for packaging. In order to modify
and rebuild it, copy the AppsLibExample directory tree to $HOME/addondev and run 
the "make" command in the $HOME/addondev/AppsLibExample/plugin directory.
Note that the CUSTOMER_DIR environment variable must be set prior to that. 
Using a terminal started from OpTool will ensure that variable is set correctly or
you can use the following command:

    setenv CUSTOMER_DIR /opt/ltx/releases/<OS name>/$ARCH_NAME

The addon version is 1.0 by default. In order to change the version, set the
REVISION make variable in the Makefile. For example:
    
    REVISION := 2.0

The version is part of the path to the build products to allow multiple versions
to co-exist for for the purpose of Test Program Release Association (TPRA).

3. Unit testing
The unit_test directory under AppsLibExample/plugin contains EUT and HUT code.
EUT is a test that runs in simulated mode uning the unison_config file to 
determine the simulator configuration. Execute the "make" command to build and 
execute that test. The code is in AppsLibExampleLib.cpp and it uses the UnitTest++
framework in terms of test structure.
HUT is a test meant to run on hardware and that is not supported for 3pdi
development at this point.

4. Local installation
The addon can be installed in the path of the OS using the following command:
    
    /opt/ltx/releases/<OS name>/3pdi/bin/3pdi_install -i $HOME/addondev -n AppsLibExample -r 1.0

Note that root privileges may be required for access to the OS localtion.
The version to install is specified with the -r switch.

5. Application level testing
There are 2 ways to make the system load this application library for use with actual 
applications:
- Set the UNISON_ADDON_DEV environment variable to point to the
location where the build products are. For example:
    
    setenv UNISON_ADDON_DEV $HOME/addondev/$ARCH_NAME/plugins

- Use the 3pdi_install script as already mentioned to install the build product
at the OS path or to produce an RPM which can be installed subsequently.

A test application is provided in the application subdirectory. Use the following 
command to build it:

    MethodCompiler -f Test.una

Note that the UNA file contails an include path to the plugin's include file:

   __IncludePath = "$CUSTOMER_DIR/plugins/generic/optional/AppsLibExample/1.0/include";
              
The TestTool allows adding such paths from the build options tab for a given 
application library.

The program demonstrates how the library functions can be called. Note that the
source file requires the following include directive:

	#include <AppsLibExample.h>

The Guided Programming (ctrl+space) should be operational for the library 
functions and the html documentatuion should be accessible from the TestTool
editor as well (ctrl+click).

The plugin code can be developed as a normal application library as part of a 
program and it can be built as a plugin when the development is complete.


6. Packaging
The plugin library, include, and documentationfiles can be packaged in an RPM 
using the following command:

	/opt/ltx/releases/<OS name>/3pdi/bin/3pdi_install -p $HOME/addondev -n AppsLibExample -r 1.0

The version to package is specified with the -r switch.
The generated RPM file will be placed in the /tmp directory and its name will be
printed in the terminal. 

7. Installation and removal
Installing the RPM requires root privileges. The following example shows how
to do that:

	rpm -ivh <rpm file>

The package can be removed the following way:

	rpm -e <package name>

The addon documentation reference is automatically updated by the rpm installer
and it should be accessible through a link in the system documentation.	




