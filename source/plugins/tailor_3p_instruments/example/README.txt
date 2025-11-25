ExampleInstrument Addon Driver
---------------------------
This addon consists of the following:
- config driver.
- idrivers that creates the tailorExample resource descriptor and supports the TAILOR APIs.
- adriver plugin that supports tailorExample driver APIs.
- diagnostics that contain the diagnostics tasks and code.
- API documentation in HTML format generated from the plugin header file.
- Unit tests config/unit_test, idrivers/unit_test and adrivers/unit_test.
//- A Unison application used for the development of the APIs as an application library.
- this README.txt file

1. Source files
1.a. config
1.b. idrivers
1.c. adrivers
The header file for the tailorExample driver APIs is in the "plugin/include" subdirectory.
The tailorExample APIs are annotated with Doxygen-compliant comments to allow documentation to be
produced automatically. The tailorExample driver APIs are defined in a namespace to prevent collisions
with identical symbols.
The API methods are defined as static, similar to the Unison built-in
functions and driver APIs.

The source file is in the "adriver" subdirectory. Using global symbols for internal
purposes is discouraged and if it really has to be done, the symbols should be
defined as static in order to be kept invisible to the rest of the system.

/vobs/build/top/dependencies-doc.mk needs to be updated whenever a new directory is added that 
needs to build documentation for a 3rd-party plugin. The reason is that
/vobs/sys/api_doc/doc needs to be built before the plugin.

2. Building
UNISON_ADDON_DEV should be set to <source path>/$ARCH_NAME/plugins.

The tailorExample addon in the 3pdi kit is built and ready for packaging. In order to modify
and rebuild it or its components, copy the tailorExample directory tree and run the "make" command
in one or many of the appropriate component (config,idrivers, adriver] subdirectories.
Note that the CUSTOMER_DIR environment variable must be set prior to that. 
Using a terminal started from OpTool will ensure that variable is set correctly.

3. Packaging
The plugin library, include, and documentation files can be packaged in an RPM 
using the 3pdi_install command. For example:

    /opt/ltx/releases/U1709/3pdi/bin/3pdi_install -p /opt/ltx/releases/U1709/3pdi -n tailorExample -r 1.0

The path after the -p switch should be the location of the addon in case the
example has been copied outside of the build. The U1709 OS is used as an example
and the actual OS name should be used instead. The specified addon name (-n)
and addon revision (-r 1.0) need to match the corresponding subdirectory names under
the <source location>/$ARCH_NAME/plugins path.

The output file will be located in the temporary directory. For example:

    /tmp/rpmgen.583/RPMS/x86_64/U1709-tailorExample-1.0-1.x86_64.rpm

Note that the name of the temporary subdirectory will vary from run to run - see
the output from the 3pdi_install command.

If you run the 3pdi_install with the -h option, it will output its usage 
information.

4. Installation and removal
Installing the package requires root privileges. The following example shows how
to do that:

	rpm -ivh /tmp/rpmgen.583/RPMS/x86_64/U1709-tailorExample-1.0-1.x86_64.rpm

The package can be removed the following way:

	rpm -e U1709-tailorExample-1.0-1.x86_64

The addon documentation reference is automatically updated by the rpm installer
and it should be accessible through a link in the system documentation.	



