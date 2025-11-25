#------------------------------------------------------------------------------
#
# Common stuff that all Unison makefiles include at the start.
#
#------------------------------------------------------------------------------
include /vobs/lc-comp/cosmos/environment/make/variables.mk

#------------------------------------------------------------------------------
# Purify etc.
#------------------------------------------------------------------------------

# Define variable PURE_SKIP in particular make files if you want them not be 
# instrumented (cases like Method Compiler, Pattern Compiler, etc...)

ifneq "$(GWCC_SKIP)" "yes"
ifeq "$(DO_GWCC)" "yes"
     PRECXX := $(GWCC) -all
endif
endif

ifneq "$(PURE_SKIP)" "yes"
ifneq "$(DO_VALGRIND)" "" 
include /vobs/lc-comp/cosmos/environment/make/valgrind.mk
endif

ifneq "$(DO_CALLGRIND)" "" 
include /vobs/lc-comp/cosmos/environment/make/callgrind.mk
endif


endif

ifneq "$(DO_UNUSED)" ""
    INSTRUMENTATION_CPPFLAGS += -fno-inline
    export PRECXX:=/user/tools/bld_utils/bin/make-asm.pl
endif

ifneq "$(CXX_IS_CLANG)" "yes"
    ifeq "$(DO_GCOV)" "text"
    	ifndef SKIP_GCOV
        	# Switched to dwarf-4 as our gcc11 version has this bug: https://sourceware.org/bugzilla/show_bug.cgi?id=27246
        	# -Og causes many maybe uninitialized errors, ignore them for now (Though they should be fixed someday)
        	INSTRUMENTATION_CPPFLAGS += -Og --coverage -fprofile-abs-path -fprofile-update=atomic -fprofile-exclude-files='/usr/*;/user/*' -gdwarf-4 -Wno-maybe-uninitialized
        	INSTRUMENTATION_LDFLAGS  += --coverage -fprofile-abs-path -fprofile-update=atomic -gdwarf-4
    	endif
    endif

    ifeq "$(DO_GPROF)" "text"
        include /vobs/lc-comp/cosmos/environment/make/gprof.mk
    endif
endif

ifneq "$(DO_HELGRIND)" "" 
include /vobs/lc-comp/cosmos/environment/make/helgrind.mk
endif

# We use separate flag names here so method_common.mk can use the INSTRUMENTATION_ vars
# without pulling in the rest of CPPFLAGS and LDFLAGS
CPPFLAGS += $(INSTRUMENTATION_CPPFLAGS)
LDFLAGS += $(INSTRUMENTATION_LDFLAGS)

#------------------------------------------------------------------------------
# Macros
#------------------------------------------------------------------------------

define copy-file
    $(MKDIR) -p $(dir $@)
    $(CP) --force --remove-destination --preserve=mode $< $@
endef

define copy-file-or-directory
    $(MKDIR) -p $(dir $@)
    $(RSYNC) -Ldpgo $< $(dir $@)
endef

define copy-file-or-directory-or-link
    $(MKDIR) -p $(dir $@)
    $(RSYNC) -ldpgo $< $(dir $@)
endef

define copy-file-without-doxygen
    $(MKDIR) -p $(dir $@)
    $(RM) -f $@
    $(PERL) /vobs/sys/api_doc/bin/Doxy_clean -f $< -o $@
    $(CHMOD) g-w $@
endef


#------------------------------------------------------------------------------
#
# Highest level targets.
#
# The order is important so that things build in the correct sequence when
# performing parallel builds. For example, if we just defined
#
#     rebuild: clean install
#
# Then the install could run while clean is still running in parallel.
#
#------------------------------------------------------------------------------

all:
	$(MAKE) $(CGNU) -k prebuild
	$(MAKE) $(CGNU) -k library
	$(MAKE) $(CGNU) -k executable
	$(MAKE) $(CGNU) -k postbuild
	$(MAKE) $(CGNU) -k buildtest
	$(MAKE) $(CGNU) -k serialtest
	$(MAKE) $(CGNU) -k runtest
	$(MAKE) $(CGNU) -k doc

build:
	$(MAKE) $(CGNU) -k prebuild
	$(MAKE) $(CGNU) -k library
	$(MAKE) $(CGNU) -k executable
	$(MAKE) $(CGNU) -k postbuild

test:
	$(MAKE) $(CGNU) -k prebuild
	$(MAKE) $(CGNU) -k buildtest
	$(MAKE) $(CGNU) -k serialtest
	$(MAKE) $(CGNU) -k runtest

rebuild:
	$(MAKE) $(CGNU) -k clean
	$(MAKE) $(CGNU) -k prebuild
	$(MAKE) $(CGNU) -k library
	$(MAKE) $(CGNU) -k executable
	$(MAKE) $(CGNU) -k postbuild

retest:
	$(MAKE) $(CGNU) -k clean
	$(MAKE) $(CGNU) -k buildtest
	$(MAKE) $(CGNU) -k serialtest
	$(MAKE) $(CGNU) -k runtest

# Double-colon targets. These can be augmented in the individual makefiles.
# Build targets...

prebuild::

library::

executable::

postbuild::

# Test targets...

buildtest::

serialtest::

runtest::

# Other stuff...

doc::

clean::

#------------------------------------------------------------------------------
# We want these targets to be executed serially even in a parallel build.
#------------------------------------------------------------------------------

# gnu make does not do parallel if this is in here, it pays no attention
# to the targets mentioned and simply disables parallelism
#.NOTPARALLEL: all build test rebuild retest

# We want these targets to be executed even if there happens to be a file or
# directory with the same name.

.PHONY: prebuild library executable postbuild buildtest serialtest runtest
.PHONY: all build test rebuild retest clean

