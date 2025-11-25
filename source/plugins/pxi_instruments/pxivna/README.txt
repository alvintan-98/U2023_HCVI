PXIVNA Plugin Instrument
-----------------------
This addon consists of the following:
- config driver.
- idriver (physical driver) 
- no adriver, because PXIVNA does not define any new user APIs.
- diagnostics that contain the diagnostics tasks and code.
- 
- this README.txt file

1. Source files
1.a. config
1.b. idrivers

2. Building
CUSTOMER_DIR should be set to /opt/ltx/releases/<release name>/$ARCH_NAME
(or appropriate architecture sub-dir)

There are two ways to build the plugin code:

1.  Output goes into developer's private build output area:
    mkdir  -p  <output path>/$ARCH_NAME/plugins
    setenv  UNISON_ADDON_DEV  <output path>/$ARCH_NAME/plugins

2.  Output overlays directly into the installed Unison release.
    do NOT setenv UNISON_ADDON_DEV
    do set appropriate write permissions in the $CUSTOMER_DIR/plugins area.

For both cases, REL_DEST must be set to the desired build output area
in all Makefile.3pdi in the plugin.

Run the command "gmake -f Makefile.3pdi" in all of the appropriate
component (config,idrivers, adriver) subdirectories.  Note that the
CUSTOMER_DIR environment variable must be set prior to running gmake.  Using a
terminal started from OpTool will ensure that variable is set correctly.

3. Testing
For simulation purposes, add the following line to your unison_config file:
S129  = PXI_M9037A              , 118-8429-00-?-?, n/a

Launch SMC+, select the M9037A instrument, loadboard "removed" and then PxiVna
Checker.  Then click start.

4. Packaging
TBD.

5. Installation and removal
TBD


