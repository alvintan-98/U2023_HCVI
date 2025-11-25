#------------------------------------------------------------------------------
#
# Include this makefile if you need to buidl other makefiles in the same
# directory.
#
# Note: the MAKESIBLINGS make variable may be set before including this file.
#
#------------------------------------------------------------------------------

ifeq ($(origin MAKESIBLINGS), undefined)
    MAKESIBLINGS := $(sort $(wildcard Makefile.*.mk))
endif

prebuild::   $(addsuffix .prebuild,   $(MAKESIBLINGS))
library::    $(addsuffix .library,    $(MAKESIBLINGS))
executable:: $(addsuffix .executable, $(MAKESIBLINGS))
postbuild::  $(addsuffix .postbuild,  $(MAKESIBLINGS))
buildtest::  $(addsuffix .buildtest,  $(MAKESIBLINGS))
serialtest:: $(addsuffix .serialtest, $(MAKESIBLINGS))
runtest::    $(addsuffix .runtest,    $(MAKESIBLINGS))
doc::        $(addsuffix .doc,        $(MAKESIBLINGS))
clean::      $(addsuffix .clean,      $(MAKESIBLINGS))

%.prebuild::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k -f $(basename $@) $(subst .,,$(suffix $@))

%.library::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k -f $(basename $@) $(subst .,,$(suffix $@))

%.executable::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k -f $(basename $@) $(subst .,,$(suffix $@))

%.postbuild::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k -f $(basename $@) $(subst .,,$(suffix $@))

%.buildtest::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k -f $(basename $@) $(subst .,,$(suffix $@))

%.serialtest::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k -f $(basename $@) $(subst .,,$(suffix $@))

%.runtest::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k -f $(basename $@) $(subst .,,$(suffix $@))

%.doc::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k -f $(basename $@) $(subst .,,$(suffix $@))

%.clean::
	/vobs/build/scripts/throttle $(MAKE) $(CGNU) -k -f $(basename $@) $(subst .,,$(suffix $@))

.NOTPARALLEL:   %.prebuild %.library %.postbuild %.buildtest %.serialtest %.runtest

