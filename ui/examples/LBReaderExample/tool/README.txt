Loadboard Reader Example
------------------------
This example consists of the following:
- A plugin that provides the API needed by the LBReader GUI.
- The LBReader GUI providing user access to loadboard and system information.
- The LBReader user documentaiton

1. Source files
The plugin source files are located in the "plugin" subdirectory.
The GUI source files are located in the "tool" subdirectory. 

2. Building
The example in the 3pdi kit is built and ready for packaging. In order to modify
and rebuild it, copy the LBReaderExample directory tree and run the "make" command
in the plugin and tool subdirectories.
Note that the CUSTOMER_DIR environment variable must be set prior to that. 
Using a terminal started from OpTool will ensure that variable is set correctly.

3. Packaging
The plugin and tool binary files can be packaged in an RPM using the 
3pdi_install command. For example:

    /opt/ltx/releases/U1709/3pdi/bin/3pdi_install -p /opt/ltx/releases/U1709/3pdi -n LBReaderExample -r 1.0

The path after the -p switch should be the location of the addon in case the
example has been copied outside of the build. The U1709 OS is used as an example
and the actual OS name should be used instead. The specified addon name (-n)
and addon revision (-r 1.0) need to match the corresponding subdirectory names under
the <source location>/$ARCH_NAME/plugins path.

The output file will be located in the temporary directory. For example:

    /tmp/rpmgen.583/RPMS/x86_64/U1709-LBReaderExample-1.0-1.x86_64.rpm

Note that the name of the temporary subdirectory will vary from run to run - see
the output from the 3pdi_install command.

If you run the 3pdi_install with the -h option, it will output its usage 
information.

3. Installation and removal
Installing the package requires root privileges. The following example shows how
to do that:

	rpm -ivh /tmp/rpmgen.583/RPMS/x86_64/U1709-LBReaderExample-1.0-1.x86_64.rpm

The package can be removed the following way:

	rpm -e U1709-LBReaderExample-1.0-1.x86_64

The addon documentation reference is automatically updated by the rpm installer
and it should be accessible through a link in the system documentation.	
