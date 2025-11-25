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
and rebuild it, copy the AppsLibExample directory tree and run the "make" command
in the U5.1.A1/Rev1/plugin subdirectory.
Note that the CUSTOMER_DIR environment variable must be set prior to that. 
Using a terminal started from OpTool will ensure that variable is set correctly.

3. Packaging
The plugin library, include, and documentationfiles can be packaged in an RPM 
using the make3rdPartyrpm command. For example:

	/opt/ltx/releases/U5.1.0/3pdi/rpmutils/make3rdPartyrpm -d /opt/ltx/releases/U5.1.0/3pdi/x86_64_linux_2.6.32 -n AppsLibExample -u U5.1.0 -v Rev1 -pr 1 -s "Apps library example"

The path after the -d switch should be the location of the addon in case the
example has been copied outside of the build. The U5.1.0 OS is used as an example
and the actual OS name should be used instead. The specified addon name, OS name,
and addon revision (Rev1) need to match the corresponding subdirectory names under
the path given with the -d switch.

The output file will be located in the temporary directory. For example:

	/tmp/AppsLibExampleRev1.6316.pkg/AppsLibExample-U5.1.0-Rev1-1-1.x86_64.rpm

Note that the name of the temporary subdirectory will vary from run to run - see
the output from the make3rdPartyrpm command.

If you run the make3rdPartyrpm with the -h option, it will output its usage 
information.

4. Installation and removal
Installing the package requires root privileges. The following example shows how
to do that:

	rpm -i /tmp/AppsLibExampleRev1.6316.pkg/AppsLibExample-U5.1.0-Rev1-1-1.x86_64.rpm

The package can be removed the following way:

	rpm -e AppsLibExample-U5.1.0-Rev1-1-1.x86_64

The addon documentation reference is automatically updated by the rpm installer
and it should be accessible through a link in the system documentation.	

4. Example test program
The plugin directory contains a test program consisting of two files: Test.una 
and Test.cpp. To build that program, copy it to a writable location and use the 
MethodCompiler to build it:

	MethodCompiler -f Test.una

Note that the UNA file contails an include path to the plugin's include file:

	__IncludePath = "/opt/unison_addons/AppsLibExample/U5.1.A1/latest/$ARCH_NAME/plugin/include";
              
For the test program to compile, the plugin needs to be installed first and the 
include path in the UNA needs to have the correct Unison OS name.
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



