include /vobs/lc-comp/cosmos/environment/make/base.mk
USER := $(shell /usr/bin/whoami)

# determine if we should be packaging this build...
PACKAGE_BUILD := NO
SKIP_OPT :=

# must be an optimized/release build
ifeq "$(BUILD_TYPE)" "opt"
# must be run by user build
ifeq "$(USER)" "build"

# must be either in a _BN project
ifneq "$(findstring $(RELEASE)_BN,$(PROJECT))" ""
  PACKAGE_BUILD := YES
  SKIP_OPT := -s
endif

# or in a project named the same as the LTS
ifeq "$(RELEASE)" "$(PROJECT)"
  PACKAGE_BUILD := YES
endif

endif
endif

#------------------------------------------------------------------------------
# Runs the autocheck scripts
#------------------------------------------------------------------------------

autocheck:
	$(MAKE) $(CGNU) -k --directory=/vobs/build/autocheck autocheck


#------------------------------------------------------------------------------
# Ensure nobody else can overwrite our build. But testcases need write
# permission so that SQA testers can build the patterns, etc.
# First need to check if unit test directories exist (they may be missing
# if build has been run with -noart or -skip buildtest,runtest
#------------------------------------------------------------------------------

# gnu make compatibility - note the careful placement of the \; ;\ on the two FIND commands within the if TEST below
wrapup:
	# Clearcase private file checker:
	/user/tools/linux/Development/ccase_cstate_tools/private_file_checker
	$(FIND) $(ARCH_DEST) ! -type l -perm /go+w -user `whoami` -exec $(CHMOD) go-w '{}' \;
	if $(TEST) -d $(ARCH_DEST)/unit_test; then \
	  $(FIND) $(ARCH_DEST)/unit_test -type d ! -perm -g+w -user `whoami` -exec $(CHMOD) g+w '{}' \; ;\
	fi
	if $(TEST) -d $(UNIT_TEST_DEST); then \
	  $(FIND) $(UNIT_TEST_DEST) -type d ! -perm -g+w -user `whoami` -exec $(CHMOD) g+w '{}' \;  ;\
	fi
ifeq "$(PACKAGE_BUILD)" "YES"
	/vobs/ltx_libs/install/Packages/unison/make-unison-rpms -b $(TARGET_NAME) -n $(RELEASE) -o $(SKIP_OPT)
endif

#------------------------------------------------------------------------------
# Lets build everything
#------------------------------------------------------------------------------

ifeq "$(PRODUCT)" "unison"
include dirlist.mk
else
include $(PRODUCT).mk
endif

include dependencies-prebuild.mk
include dependencies-library.mk
-include dependencies-generated.mk
include dependencies-postbuild.mk
include dependencies-doc.mk

include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
