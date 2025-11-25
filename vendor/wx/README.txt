This README file describes how wxWidgets and related 3rd party libraries 
(such as wxSheet) are available in the vobs, how they are copied to the
build, how to upgrade the versions or add new libraries, and how to 
access them in the application.

The easiest way to build the wx library set used in the Unison builds, is to use the 
/vobs/vendor/wx/makewx.pl script. To use it, you must be in a view.

For an optimized build:

./makewx.pl -prefix <full path of where you're going to install it>

For a debug build:

./makewx.pl -prefix <full path of where you're going to install it> -g

What happens in the makewx.pl process is that, it copies the wxGTK zipped tar file from the vobs
to the current directory and unzips/untars it. Next, it copies the patch files and places them in the 
necessary locations. 

I first builds the main wx library distributons and then the contribs. Finally, it installs the libraries 
to the location provided. It copies the setup.h file to the appropriate location.  The libraries can
now be copied into the vobs or into a build as needed.


CURRENT LIBRARY LAYOUT IN THE VOBS

The wxWidget and wxSheet are stored as precompiled librares. The main wx 
branch is located at /vobs/vendor/wx.

/vobs/vendor/wx (contents)
-------------------------------------------------------------------------------
	[this file]
	-r--r--r--  1 mmarquez eng1    14449 Aug 28  2008 README.txt
	
	[perl script to make the stuff for you]
	-r--r--r--  1 mmarquez eng1    14449 Aug 28  2008 makewx.pl
	
	[obsolete]
	drwxrwxr-x  2 mmarquez eng1       85 Oct 21  2005 src
	drwxrwxr-x  3 mmarquez eng1       74 Oct 21  2005 docs
	drwxrwxr-x  5 mmarquez eng1       73 Oct 21  2005 linux
	drwxrwxr-x  3 umfg     eng1       24 Sep 10  2007 wxGTK-2.8.5
	-r--r--r--  1 umfg     eng1   292344 Sep 10  2007 wxsheet_2006_04_28.tar.gz
	-r--r--r--  1 umfg     eng1 12480294 Sep 10  2007 wxGTK-2.8.5.tar.gz
	-r--r--r--  1 umfg     eng1 13811324 Feb 20  2008 wxGTK-2.8.7+.tar.gz
	drwxrwxr-x  4 umfg     eng1       56 Feb 10  2009 wxGTK-2.8.7
	
	[tars of current modules being used]
	drwxrwxr-x  2 mmarquez eng1      180 Mar 24  2009 wx_extras
	-r--r--r--  1 mmarquez eng1 14742315 Mar 24  2009 wxGTK-2.8.9+.tar.gz
	
	[links that need to be maintained]
	lrwxrwxrwx  1 mmarquez eng1       11 Feb 13  2009 wxGTK -> wxGTK-2.8.9
	lrwxrwxrwx  1 mmarquez eng1       39 Mar 18  2009 propgrid_latest.tar.gz -> wx_extras/contrib_propgrid_1_4_4.tar.gz
	lrwxrwxrwx  1 mmarquez eng1       33 Mar 18  2009 wxsheet_latest.tar.gz -> wx_extras/contrib_wxsheet+.tar.gz
	lrwxrwxrwx  1 mmarquez eng1       26 Mar 18  2009 aui_latest.tar.gz -> wx_extras/aui+_ltxc.tar.gz
	
	[ all added packages (i.e., propgrid, aui, and sheet are included in this tar)]
	-rw-rw-r--  1 mmarquez eng1 14809571 Dec  2 08:30 wxGTK-2.8.9+.tar.gz

	[ where the binaries and headers are pulled from during a build]
	drwxrwxr-x  4 mmarquez eng1       56 Mar 24  2009 wxGTK-2.8.9


BUILD SYSTEM

/vobs/src/ev_make/LINUX.mk contains the macros for wxWidgets and wxSheet. /vobs/src/ST_Makefile uses
these macros during the stage 1 phase BUILD_PREP to copy the libraries into $CUSTOMER_DIR/lib and
then to make symbolic links to the libraries. Note that there is now a wxGTK clearcase symbolic link. When
the next version of wx is installed in the vobs, this link should be moved to point to the new version. There 
will no longer be the need to fix the individual makefiles.

enVision BUILD SYSTEM WX Macros:

GCC3.2.3.mk:WX_COMPILER_VERSION=i686_323
GCC3.4.6.mk:WX_COMPILER_VERSION=i686_346
LINUX.mk:# WX_COMPILER_VERSION is defined in the various GCC3.X.X.mk files
LINUX.mk:WX_GTK_RELEASE = gtk2-ansi-release-2.8
LINUX.mk:WX_INCLUDE_DIR = /vobs/vendor/wx/wxGTK/$(WX_COMPILER_VERSION)/include
LINUX.mk:WX_LIB_DIR     = /vobs/vendor/wx/wxGTK/$(WX_COMPILER_VERSION)/lib
LINUX.mk:WX_LIB         = libwx_gtk2-2.8.so.0.5.0
LINUX.mk:WX_STC_LIB     = libwx_gtk2_stc-2.8.so.0.5.0
LINUX.mk:WX_GIZMOS_LIB  = libwx_gtk2_gizmos-2.8.so.0.5.0
LINUX.mk:WX_SHEET_LIB   = libwx_gtk2_sheet-2.8.so.1.0.0
LINUX.mk:WX_PROPGRID_LIB   = libwx_gtk2_propgrid-2.8.so.1.0.0
LINUX.mk:WX_LIBS = -lwx_gtk2-2.8 -lwx_gtk2_sheet -lwx_gtk2_propgrid-2.8 -lwx_gtk2_propgrid -lwx_gtk2_stc -lwx_gtk2_gizmos


UPGRADING OR ADDING LIBRARIES -- makewx.pl will do most of this work for you.

1. Overlaid packages [ only needed if updating the packages ]
Unless you are adding a new package, wxGTK-2.8.9+.tar.gz contains all the source files needed to build the libraries.
However, propgrid, aui, and sheet are also held in separate tar files in the event they must be updated.

2. THIS SECTION IS ONLY NEEDED IF YOU ARE CHANGING PACKAGES. NOT IF YOU ARE JUST COMPILING IT!
Some files in the tar have been modified. If you are adding a new or updated package you may need to modify
the following:

	2a. STC 

    		STILL BORKEN stc.h (v280) (v282) (v283) (v287)

   		 x- ./contrib/include/wx/stc/stc.h, lines 3589, 3590
    		x- Need to fix the help viewer too, to swat the error while bringing up the file browser, grrr.
       		( grep for wxFileSelector in .../utils/helpview/src/helpview.cpp
         	wxLogNull NoMoreErrorMessages;  /// stop stupid warning about broken link... VG (2 places)
	
	2b. AUI
		aui/framemanager.h: line 39 add class wxAuiFloatingFrame; 
		wxGTK main Makefile.in has to have all of the aui objects added into it.
	
	2c. Sheet
		Besure to have a configurable Makefile.in in the contrib/src/sheet directory.
		Besure that contrib/src/Makefile.in includes sheet
		- I've updated the tar file to the correct LTX-Credence modification to sheet.cpp and sheet.h.
		These changes are to allow us to have any mouse cursor mode rather than be limited
		to the enum. This is required to change the mouse cursor when hovering over a clickable
		icon. The previous tar was update to the CVS version, but the modified source and header
		files were mistakenly left out.

	2d. Propgrid
		Besure to have a configurable Makefile.in in the contrib/src/propgrid directory.
		Besure that contrib/src/Makefile.in includes propgrid		
	 
3. Building the main wxWidgets and elements handled by it:

	wxWidgets
	-------------------------------------------------------------------------------
	
	wxWidgets was configured, built, and installed as follows:
	
	USING makewx.pl:
	   makewx.pl  --prefix <local place to install>  [ -g for debug  and -gcc4 for the 412 compiler] 
	
	BUILDING MANUALLY
		1. Copy the compressed tar files to where you will be building:
		/vobs/vendor/wx/wxGTK-2.8.9+.tar.gz 
		2. unzip and untar it.
		3. cd into wxGTK-2.8.9.
		4. configure --prefix=<local place to install> --enable-monolithic
		5. make 
		6. make install
	
		7. manually link <local place to install>/include/wx/setup.h
			lrwxrwxrwx   69 Oct 19 15:26 <local place to install>/include/wx/setup.h -> 
							<local place to install>/include/gtk2-ansi-release-2.6/wx/setup.h
		8. cd contrib
		9. make
		10. make install
		
	Note that wxWidgets contains .h and .cpp files in its include directory. Be sure to 
	check for changes in all include files.	Also, manually link /vobs/vendor/wx/linux/include/wx/setup.h
			lrwxrwxrwx   69 Oct 19 15:26 /vobs/vendor/wx/linux/include/wx/setup.h -> 
							/vobs/vendor/wx/linux/lib/wx/include/gtk2-ansi-release-2.6/wx/setup.h					

You will need to add all of the includes, binaries, and libs into the vob being sure to maintain the directory structure.	
	


UPDATE for AlmaLinux / GCC10 (or any newer GCC in general):
The wx code has non-standard cases of comparisons of pointers to null that normally 'can never be null'. To get around this, use the following:
1. enable the gcc-toolset: scl enable gcc-toolset-10 bash
2. Modify Makefile.in to replace:
WXPNG_CFLAGS =       $(__INC_ZLIB_p)  $(____SHARED) $(CPPFLAGS) $(CFLAGS)
With:
WXPNG_CFLAGS =       $(__INC_ZLIB_p)  $(____SHARED) $(CPPFLAGS) $(CFLAGS) -fvisibility=hidden
3. Do the normal stuff above, except for configure use the following:
	LDFLAGS=-Bsymbolic CFLAGS=-fno-delete-null-pointer-checks CXXFLAGS='-fPIC -std=c++20 -Wno-narrowing -Wno-error -fno-delete-null-pointer-checks' \
	configure --prefix=<local place to install> --enable-monolithic --enable-optimize --with-libpng=builtin
(enable optimize added for good measure).

-fno-delete-null-pointer-checks which tells GCC not to optimize away the null pointer checks.

