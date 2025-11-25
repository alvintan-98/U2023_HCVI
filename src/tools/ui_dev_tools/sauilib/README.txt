If you are a non-UI envision developer, this library is not for you. Sauilib is 
a library for use in prototyping user interface features. It copies 
selected files from /vobs/src/primitives, /vobs/src/4gl/primitives, 
/vobs/src/4gl/primitives/Editorwoks and /vobs/src/4gl/primitives/Spreadsheet 
to build in a static library defeatured of envision features.

Purpose:
--------------------------------------------------------------------------------
It is more convenient to prototype user interface features using a stand 
alone version of envision files. For years, the UI group has been hand
maintaining this library with varied success. However, it is extremely 
tedious to refresh the copies of the files and often the files are very out
of date. 

This Makefile and the associeated DO_SAUILIB compiler define are 
intended to make this maintaince a little easier. It is not perfect, but it
is better than the current system.

NOTE: Solaris building is not available w/o the vobs b/c of the need for the
Sun 6.2 compiler.

The goal is to move more of the 4gl/primitives and primitives into sauilib. 

Building:
--------------------------------------------------------------------------------
Because of its limitied use, sauilib is not built in the nightly build. Instead, on an 
as needed basis, UI developers can build the library locally and then link to
their prototype. Unfortunately, because it is not built in the nightly build, there is
the chance that breakage will occur and it won't be discovered until the hapless
UI developer finds it. 

To get around some of the trivial envision features such as tr_find_file, there are
a few supplied in SaUi_Utility.cxx/SaUi_Utility.hxx which are in /vobs/src/4gl/primitives
and /vobs/src/include respectively. These files are not used with in envision,
but they take the place of envision files in sauilib.

To build sauilib:

NOTE: gmake/make is standard on linux. Whereas, you'll need to use
/vobs/compilers/gnu/gcc-2.95.3/bin/make on solaris.

1. Create the directory where you want to build the library. Ex. $HOME/saulib
2. Copy the Makefile to the directory and then cd there. Typing gmake usage will
display the list of known targets. 

## "make  [doobjs | all | dotree | docopy | dolib | dolist | realclean | clean | usage]"

In general, you'll start with gmake all and then use gmake clean  and gmake as
necessary.

- gmake    or gmake doobjs
Compiles the files found in the tree.

- gmake all

Builds the sauilib tree structure under i686 or sun4 corresponding 
to the current system architecture, copies the selected files into the tree, compiles
the objects, and links the library.

- gmake dotree
Creates the sauilib tree structure under i686 or sun4 corresponding to the current
system architecture: ./$(ARCH)/src, ./$(ARCH)/include, ./$(ARCH)/libs.

- gmake docopy 

Copies the selected files into the tree: ./$(ARCH)/src, ./$(ARCH)/include, ./$(ARCH)/libs.
NOTE: All of /vobs/src/include is copied, but most files are not used for the sauilib.
Additionally, XmHtml and expat libs are copied so that they are available outside the 
vobs.

This is the only planned target that requires the vobs.

-gmake dolib
Creates the sauilib library.

-gmake dolist
Lists the 4gl primitives files that are included in the library

-gmake realclean
Removes the i686 and sun4 directories.

-gmake clean
Removes ./$(ARCH)/src/*.o

Maintainence:
---------------------------------------------------------
The Makefile has a three special macros: MY_EXTRA_DIR, MY_EXTRA_FILES,
and MY_EXTRA_INCLUDES. You can override these macros on the gmake command
line to include into the tree and sauilib.

Ex.   gmake all MY_EXTRA_DIR=/tmp/sauilib MY_EXTRA_FILES=foo.cxx
	 MY_EXTRA_INCLUDES=foo.hxx
	 
NOTE: These files are copied after the rest of the files have been copied into
$(ARCH)/src and $(ARCH)/include.
	 
Documentation:
---------------------------------------------------------
The doxygen configuration file, /vobs/src/tools/ui_dev_tools/saulib/ewDoxConfig 
can be used to create a doxygen documentation set for the library.

doxygen ewDoxConfig

