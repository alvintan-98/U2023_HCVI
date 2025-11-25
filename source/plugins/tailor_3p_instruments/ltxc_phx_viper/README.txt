VIPER Instrument Addon
---------------------------
This addon consists of the following:
- include/Viper.h register definition header file.
- config driver.
- idrivers that creates the VIPER resource descriptor and supports the TAILOR APIs.
- adrivers plugin that supports VIPER driver APIs.
- diagnostics taht contain the diagnostics tasks and code.
- API documentation in HTML format generated from the plugin header file.
- Unit tests config/unit_test, idrivers/unit_test and adrivers/unit_test.
//- A Unison application used for the development of the APIs as an application library.
- this README.txt file

1. Source files
1.a. config
1.b. idrivers
1.c. adrivers
The header file for the VIPER driver APIs is in the "$ARCH_NAME/plugin/include" subdirectory.
The VIPER APIs are annotated with Doxygen-compliant comments to allow documentation to be
produced automatically. The VIPER driver APIs are defined in a namespace to prevent collisions
with identical symbols.
The API methods are defined as static, similar to the Unison built-in
functions and driver APIs.

The source file is in the "adrivers" subdirectory. Using global symbols for internal
purposes is discouraged and if it really has to be done, the symbols should be
defined as static in order to be kept invisible to the rest of the system.

/vobs/build/top/dependencies-doc.mk needs to be updated whenever a new directory is added that 
needs to build documentation for a 3rd-party plugin. The reason is that
/vobs/sys/api_doc/doc needs to be built before the plugin.

2. Building
UNISON_ADDON_DEV should be set.

The VIPER addon in unison_addons is built and ready for packaging. In order to modify
and rebuild it or its components, copy the viper directory tree and run the "make" command
in one or many of the appropriate component U5.2.A1/Rev1/[config,idrivers,adrivers] subdirectories.
Note that the CUSTOMER_DIR environment variable must be set prior to that. 
Using a terminal started from OpTool will ensure that variable is set correctly.

3. Packaging
The plugin library, include, and documentation files can be packaged in an RPM 
using the make3rdPartyrpm command. For example:

	/opt/ltx/releases/U5.2.0/3pdi/rpmutils/make3rdPartyrpm -d /opt/ltx/releases/U5.2.0/unison_addons -n viper -u U5.2.0 -v Rev1 -pr 1 -s "viper"

The path after the -d switch should be the location of the addon in case the
example has been copied outside of the build. The U5.2.0 OS is used as an example
and the actual OS name should be used instead. The specified addon name (-n), OS name (-u),
and addon revision (-v Rev1) need to match the corresponding subdirectory names under
the path given with the -d switch.

The output file will be located in the temporary directory. For example:

	/tmp/viperRev1.31077.pkg/viper-U5.2.0-Rev1-1-1.x86_64.rpm

Note that the name of the temporary subdirectory will vary from run to run - see
the output from the make3rdPartyrpm command.

If you run the make3rdPartyrpm with the -h option, it will output its usage 
information.

4. Installation and removal
Installing the package requires root privileges. The following example shows how
to do that:

	rpm -i /tmp/viperRev1.31077.pkg/viper-U5.2.0-Rev1-1-1.x86_64.rpm

The package can be removed the following way:

	rpm -e viper-U5.2.0-Rev1-1-1.x86_64.rpm

The addon documentation reference is automatically updated by the rpm installer
and it should be accessible through a link in the system documentation.	

4. Example test program
The plugin directory contains a test program consisting of two files: Test.una 
and Test.cpp. To build that program, copy it to a writable location and use the 
MethodCompiler to build it:

	MethodCompiler -f Test.una

Note that the UNA file contails an include path to the plugin's include file:

	__IncludePath = "/opt/unison_addons/viper/U5.2.A1/latest/$ARCH_NAME/plugin/include";
              
For the test program to compile, the plugin needs to be installed first and the 
include path in the UNA needs to have the correct Unison OS name.
The TestTool allows adding such paths from the build options tab for a given 
application library.

The program demonstrates how the library functions can be called. Note that the
source file requires the following include directive:

	#include <VIPER.h>

The Guided Programming (ctrl+space) should be operational for the library 
functions and the html documentation should be accessible from the TestTool
editor as well (ctrl+click).

The plugin code can be developed as a normal application library as part of a 
program and it can be built as a plugin when the development is complete.



