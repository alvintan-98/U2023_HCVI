#------------------------------------------------------------------------------
#
# Include this makefile if you need to build an envision directory.
# It basically just extends the normal library.mk makefile.
#
# The CPPDEFS, CPPINCS, CPPSOURCES and TARGET variables may be set before
# including this file.
#
#------------------------------------------------------------------------------

# Special rules.

GetLibraryRevision.cpp:
	$(RM) -f $@
	echo 'const char* ev_GetLibraryRevision() { return "600.0"; };' > GetLibraryRevision.cpp

clean::
	$(RM) -rf GetLibraryRevision.cpp

%ludge.hxx:	%ludge.symbols
	$(RM) -f $@
	/vobs/src/tools/scripts/mangle $< $@ $(CXX)

%Vptr.hxx:	%Vptr.symbols
	$(RM) -f $@
	/vobs/src/tools/scripts/mangle $< $@ $(CXX)

# Everything else is the same as a normal library.

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

