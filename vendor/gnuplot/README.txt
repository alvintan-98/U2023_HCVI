This README file describes how gnuplot are available in the vobs, how they 
are copied to the build, and how to upgrade the versions.

CURRENT LAYOUT IN THE VOBS

Gnuplot is stored as precompiled applications (Solaris and Linux) and is located at 
/vobs/vendor/gnuplot. As such they are not compiled in the nightly build.

/vobs/vendor/gnuplot (contents)
-------------------------------------------------------------------------------
-rw-rw-r--    1 mylene   eng1         5460 Mar 13 09:04 	README.txt 
drwxrwxr-x   4 mylene   eng1         145   Mar 13 10:13 	gnuplot4.0.0

gnuplot4.0.0:
	
	   drwxrwxr-x    5 mylene   eng1           75 	Mar 13 08:50 	  sun4
	   drwxrwxr-x    7 mylene   eng1          122 	Mar 13 08:59 	  i686
	   -rw-rw-rw     1 mylene   eng1	      43 Apr    6 11:12     ltxplot
	   -rw-rw-r--     1 mylene   eng1      8622080 Mar 13 09:03 	gnuplot-4.0.0.tar

The gnuplot binary is located in i686/bin and sun4/bin for the respective architecture.
The gnuplot_x11 driver library is located in i686/libexec and sun/libexec
	
MAKING GNUPLOT

Because we are not installing gnuplot on the machine itself, but rather in the LTX OS, several configuration
and make flags are used. NOTE: On Solaris, gmake should be used instead of make.

You will need a build that the files can actually be installed into. These commands must be run from the 
gnuplot package directory on each of the architectures.

./configure --bindir='/ltx/bin' --libexecdir='/ltx/lib' --with-gihdir='/ltx/lib'
gmake HELPFILE='/ltx/lib/gnuplot.gih' X11_DRIVER_DIR='/ltx/lib'
gmake install

Copy each of the files into the appropriate places in the /vobs.

For more information on the configuration and make arguments, see INSTALL in the gnuplot distribution.

BUILD SYSTEM

NOTE: I've put the gnuplot into the lib directory b/c cadence and envision build systems were fighting
over the common/help directory.

/vobs/src/ev_make/PHASE_SA_TOOLS.mk contains the macros on where to find gnuplot in the vobs.
/vobs/src/ST_Makefile uses these macros during the stage 1 phase SA_TOOLS to copy the 
gnuplot executable into $CUSTOMER_DIR/bin.

	/vobs/src/ev_make/PHASE_SA_TOOLS.mk
	-------------------------------------------------------------------------------
	GNUPLOT_BASE = gnuplot4.0.0
	GNUPLOT_BIN = /vobs/vendor/gnuplot/$(GNUPLOT_BASE)/$(ARCH)/bin/gnuplot
	GNUPLOT_LIB = /vobs/vendor/gnuplot/$(GNUPLOT_BASE)/$(ARCH)/libexec/gnuplot/4.0/gnuplot_x11
	GNUPLOT_HELP=/vobs/vendor/gnuplot/$(GNUPLOT_BASE)/$(ARCH)/share/gnuplot/4.0/gnuplot.gih
	
	/vobs/src/ST_Makefile (in PHASE_SA_TOOLS)
	-------------------------------------------------------------------------------
	CUSTOM_INSTALL_ACTION = install_gnuplot

	install_gnuplot:
		EV_COPY( $(GNUPLOT_BIN) , $(CUSTOMER_DIR)/bin/gnuplot );
		chmod 555 $(CUSTOMER_DIR)/bin/gnuplot
		EV_COPY( /vobs/vendor/gnuplot/ltxplot, $(CUSTOMER_DIR)/bin/ltxplot );
		chmod 555 $(CUSTOMER_DIR)/bin/ltxplot
		EV_COPY( $(GNUPLOT_LIB) , $(CUSTOMER_DIR)/lib/gnuplot_x11 );
		chmod 555 $(CUSTOMER_DIR)/lib/gnuplot_x11
		EV_COPY( $(GNUPLOT_HELP) , $(CUSTOMER_DIR)/lib/gnuplot.gih );
		chmod 444 $(CUSTOMER_DIR)/lib/gnuplot.gih

UPGRADING GNUPLOT

To upgrade to a new version of gnuplot, create the appropriate version directory and add the appropriate gnuplot 
files to this new directory. Change the GNUPLOT_BASE in /vobs/src/ev_make/PHASE_SA_TOOLS.mk to point to 
this new version.
