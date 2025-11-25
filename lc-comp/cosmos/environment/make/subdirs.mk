#------------------------------------------------------------------------------
#
# Include this makefile if you need to recursively decend into other makefiles.
#
# Note: the SUB_DIRS make variable may be set before including this file.
#
#------------------------------------------------------------------------------

ifndef SUB_DIRS
    SUB_DIRS := $(wildcard */Makefile)
endif

SUB_DIRS := $(patsubst %/Makefile,%,$(SUB_DIRS))

prebuild::   $(addsuffix /prebuild,   $(SUB_DIRS))
library::    $(addsuffix /library,    $(SUB_DIRS))
executable:: $(addsuffix /executable, $(SUB_DIRS))
postbuild::  $(addsuffix /postbuild,  $(SUB_DIRS))
buildtest::  $(addsuffix /buildtest,  $(SUB_DIRS))
serialtest:: $(addsuffix /serialtest,    $(SUB_DIRS))
runtest::    $(addsuffix /runtest,    $(SUB_DIRS))
doc::        $(addsuffix /doc,        $(SUB_DIRS))
clean::      $(addsuffix /clean,      $(SUB_DIRS))

%/prebuild::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k --directory=$(dir $@) $(notdir $@)

%/library::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k --directory=$(dir $@) $(notdir $@)

%/executable::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k --directory=$(dir $@) $(notdir $@)

%/postbuild::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k --directory=$(dir $@) $(notdir $@)

%/buildtest::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k --directory=$(dir $@) $(notdir $@)

%/serialtest::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k --directory=$(dir $@) $(notdir $@)

%/runtest::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k --directory=$(dir $@) $(notdir $@)

%/doc::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k --directory=$(dir $@) $(notdir $@)

%/clean::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k --directory=$(dir $@) $(notdir $@)

