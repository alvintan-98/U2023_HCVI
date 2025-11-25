#------------------------------------------------------------------------------
#
# Common stuff that all Unison makefiles include at the start.
#
#------------------------------------------------------------------------------

export VOBS := /vobs

# The location of executables that we use. Set absolute paths so that
# we don't depend on the user's path environment variable.
ARCH        := /bin/arch
AWK         := /usr/bin/awk
BISON       := /user/tools/LINUX/Development/bison-3.6/bin/bison
CAT         := /bin/cat
CHMOD       := /bin/chmod
CP          := /bin/cp
CT          := /usr/atria/bin/cleartool
CUT         := /usr/bin/cut
FIND        := /usr/bin/find
GMAKE       := /usr/bin/gmake
GNU_STRIP   := /usr/bin/strip
GREP        := /bin/grep
GWCC        := /user/tools/bld_utils/bin/gwcc    
JAVA        := /usr/bin/java
LN          := /bin/ln
LEX         := /usr/bin/flex
LSB_RELEASE := /usr/bin/lsb_release
MKDIR       := /bin/mkdir
MV          := /bin/mv
PERL        := /usr/bin/perl
RM          := /bin/rm
RSYNC       := /usr/bin/rsync
SED         := /bin/sed
TAR         := /bin/tar
TEST        := /usr/bin/test
TOUCH       := /bin/touch
TR          := /usr/bin/tr
UNAME       := /bin/uname
WHOAMI      := /usr/bin/whoami
YACC        := /vobs/vendor/Yacc++/Version2.4/linux/ltx/bin/yxx

ifndef OS_NAME
    export OS_NAME := $(shell $(LSB_RELEASE) -is)_$(shell $(LSB_RELEASE) -rs)
endif

ifeq "$(OS_NAME)" "AlmaLinux_8.3"
    GCC_PATH    := /opt/rh/gcc-toolset-10/root/usr/bin
else ifeq "$(OS_NAME)" "CentOS_7.9.2009" # for building uxi2evxa on CentOS
    GCC_PATH    := /user/tools/linux/Development/cern-slc/devtoolset-11/root/usr/bin
else
    GCC_PATH    := /usr/bin
endif

CC          := $(GCC_PATH)/gcc
CXX         := $(GCC_PATH)/g++
LD          := $(GCC_PATH)/g++
AR          := $(GCC_PATH)/ar
#------------------------------------------------------------------------------
# Pre-defined variables
#------------------------------------------------------------------------------

ifndef OS_NAME
    export OS_NAME := $(shell $(LSB_RELEASE) -is)_$(shell $(LSB_RELEASE) -rs)
endif

# gnu make compatibility - -J and -C are not the same in gnu make vs. clearmake
ifneq (,$(findstring clearmake,$(MAKE)))
    CGNU := -C gnu
    JOPT := -J 0
else
    CGNU :=
    JOPT := -j 1

    # clearmake sets this MAKEFILE automatic variable but gnu make does not, so we do
    MAKEFILE := $(word 1,$(MAKEFILE_LIST))

    # This .SECONDARY special target with no prerequisites causes all targets to be
    # treated as secondary (i.e., no target is removed because it is considered intermediate). 
    # If not here, gnu make will do an rm on intermediate targets and lots of stuff that
    # relies on them will fail to build with gnu make. -brinaldo 2019-12-13

.SECONDARY:

endif

# What is the architecture name?

# gnu make compatibility -- do not use tabs before "export" statements or setting of variables
ifndef ARCH_TYPE 
	export ARCH_TYPE := $(shell $(ARCH))
endif

ifndef KERNEL_RELEASE
    export KERNEL_RELEASE := $(shell $(UNAME) -r | $(CUT) -d- -f1)
endif

ifndef ARCH_NAME
	export ARCH_NAME := $(ARCH_TYPE)_$(shell $(UNAME) | $(TR) "[A-Z]" "[a-z]")_$(KERNEL_RELEASE)
endif

# What release are we?

ifndef PROJECT
	export PROJECT := $(shell $(CT) lsproj -cview -short)
endif

	# RELEASE_NUMBER_FILE is used as a dependency in some makefiles
	# For example, various /vobs/ui/unison_tools dirs

ifndef RELEASE_NUMBER_FILE
	RELEASE_NUMBER_FILE := /vobs/source/include/release_numbers/$(PROJECT)-number
	export RELEASE := $(shell cat $(RELEASE_NUMBER_FILE))
endif

ifndef RELEASE
	export RELEASE := $(shell cat $(RELEASE_NUMBER_FILE))
endif

include /vobs/build/ComponentRevs/core.mk

ifndef MAJOR_REVISION
	MAJOR_REVISION := $(subst U,,$(basename $(RELEASE)))
endif

# 1709.1 for example, if U1709 and core rev 1

ifndef UNISON_REVISION
	UNISON_REVISION := $(MAJOR_REVISION).$(CORE_REVISION)
endif

ifndef CYDOY_VERSION
ifeq ($(shell $(WHOAMI)),build)
        export CYDOY_VERSION := $(shell /user/tools/bld_utils/bin/view2bldate -p -n)
else
	export CYDOY_VERSION := 1.0.0
endif
endif

ifndef CURI_PLATFORM_RELEASE
    CURI_PLATFORM_RELEASE := cnt$(shell $(LSB_RELEASE) -rs)
endif

# Centos 6 uses GCC 4.4, so we need GCC_VERSION to get the path to
# BOOST and other stuff which may depend on the compiler version.

ifndef GCC_VERSION
    export GCC_VERSION := $(shell $(CXX) -dumpversion)
endif

ifndef CXX_IS_CLANG
	ifeq ($(findstring clang, $(CXX)), clang)
		export CXX_IS_CLANG := 1
		# If compiling with clang, pretend we're the native GCC version
		export GCC_VERSION := $(shell /usr/bin/g++ -dumpversion)
	else
		export CXX_IS_CLANG := 0
	endif
endif

# Extract 4 from 4.8.5 (GCC 8 and 10 just output '8' and '10' instead)
ifndef GCC_MAJOR_VERSION
    export GCC_MAJOR_VERSION := $(shell echo $(GCC_VERSION) | cut -d. -f1)
endif

# GCC10 has 20, GCC8 has partial 20, GCC4 has partial 14
ifndef CXX_STD_VERSION
    export CXX_STD_VERSION=23
endif

# Set some standard location variables. It is normal to
# have TARGET_NAME already set in the environment.
# Override the environment which is usually set to DNT.

export TESTER := FX1

ifndef RELEASE_DIR
    export RELEASE_DIR := /opt/ltx/releases
endif

ifndef TARGET_NAME
    export TARGET_NAME := $(shell $(CT) pwv -s)
endif
ifeq "$(TARGET_NAME)" "development"
    export TARGET_NAME := $(shell $(CT) pwv -s)
endif

ifndef TARGET_BASE
	export TARGET_BASE :=  $(RELEASE_DIR)/$(TARGET_NAME)
endif

ifndef TARGET_BASE_ARCH
	export TARGET_BASE_ARCH :=  $(RELEASE_DIR)/$(TARGET_NAME)/$(ARCH_NAME)
endif

ifndef WORKING_DEST
    export WORKING_DEST := $(TARGET_BASE)/working/$(ARCH_NAME)
endif

ifndef UTL_TPRA_BUILD_NUMBER
	export UTL_TPRA_BUILD_NUMBER := $(shell /vobs/build/scripts/BuildNumber.py $(WORKING_DEST)/BuildNumber)
endif

ifndef TARGET_DEST
    export TARGET_DEST := $(TARGET_BASE)/updates/$(UTL_TPRA_BUILD_NUMBER)
endif

ifndef ARCH_DEST
    export ARCH_DEST := $(TARGET_DEST)/$(ARCH_NAME)
endif

ifndef INHOUSE
    export INHOUSE := $(TARGET_DEST)/inhouse/$(ARCH_NAME)
endif

ifndef UNIT_TEST_DEST
    export UNIT_TEST_DEST := $(TARGET_DEST)/sqa_tests/$(ARCH_NAME)/unit_test
endif

# Note: documentation is built into the top-level, not under the updates
ifndef UNISON_DOC_DEST
	export UNISON_DOC_DEST := $(TARGET_BASE)/common/unison_doc
endif

BUILD_BASE := /vobs/release

ifndef LTXC_CONFIG_OVERRIDE
	export LTXC_CONFIG_OVERRIDE := /vobs/build/scripts/options.cfg
endif

ifndef UNISON_TOOLS
    export UNISON_TOOLS := $(TARGET_DEST)/unison_tools
endif

ifndef UNISON_TOOLS_DEST
    export UNISON_TOOLS_DEST := $(UNISON_TOOLS)/$(ARCH_NAME)
endif

# Are we doing a debug or an optimized build?

ifndef BUILD_TYPE
    ifeq ($(wildcard $(WORKING_DEST)/DebugBuild), $(WORKING_DEST)/DebugBuild)
        export BUILD_TYPE := dbg
    else
        export BUILD_TYPE := opt
    endif
endif

ifndef BUILD_BITS
    ifeq ($(wildcard $(WORKING_DEST)/64bitBuild), $(WORKING_DEST)/64bitBuild)
        export BUILD_BITS := 64
    else
        export BUILD_BITS := 32
    endif
endif

ifeq "$(BUILD_BITS)" "64"
    LIB        := lib64
	LOCAL_DEST := $(ARCH_NAME)_64
    MBITS      := -m64
else
    LIB        := lib
    LOCAL_DEST := $(ARCH_NAME)
    MBITS      := -m32
endif

ifndef PRODUCT
	export PRODUCT := $(shell cat $(WORKING_DEST)/Product)
endif

# The paths.mk must be included *after* MBITS definition,
# because MBITS is used in paths.mk

include /vobs/lc-comp/cosmos/environment/make/paths.mk

# c++1y (partial 14) for GCC4.8
CXX += -std=c++$(CXX_STD_VERSION)
# TODO: Get rid of this variable once awtCore stuff uses the normal make files
CXX_STDFLAG := -std=c++$(CXX_STD_VERSION)

# Tell GCC where the correct tool paths are
CC += -B$(GCC_PATH)
CXX += -B$(GCC_PATH)
LD += -B$(GCC_PATH)

# Use the newer LD for newer compilers
LD += -fuse-ld=gold

ifndef OPTIMIZATION_LEVEL
    export OPTIMIZATION_LEVEL := -O3
endif

ifndef OPTIMIZATION_ARCH
    export OPTIMIZATION_ARCH := -march=sandybridge
endif

ifeq "$(BUILD_TYPE)" "dbg"
    OPTIMIZATION_OPTIONS := -g -fvar-tracking-assignments -DDEBUG -DBOOST_CONTAINER_DISABLE_FORCEINLINE
else
    OPTIMIZATION_OPTIONS := $(OPTIMIZATION_LEVEL) -DNDEBUG
endif

# Sandy Bridge is the best we can enable (DMDx PC-D2 is sandy bridge with the Xeon E5-2630)
OPTIMIZATION_OPTIONS += $(OPTIMIZATION_ARCH)

ifeq "$(CXX_IS_CLANG)" "yes"
    CC  := $(LLVM_DIR)/bin/clang
    CXX := $(LLVM_DIR)/bin/clang++
    LD  := $(LLVM_DIR)/bin/clang++
    LLVM_CONFIG := $(LLVM_DIR)/bin/llvm-config
endif

# Always link in pthread
LD += -pthread

# GuardIt needs these
LD += -Wl,--hash-style=both -Wl,--no-demangle

# Newer versions of LD reverse the order that files are linked in to the "correct" order
# cosmlib depends on the link order for initialization, so on newer compilers/centos 7
# we need to reverse the .o order or we'll crash
# This is needed specifically for CosmLib and CapWorker

# NOTE: Do not use printf or other shell built-ins in $(shell) macros in Makefiles for gnu make compatibility
# reverse_if_modern_ld = $(shell printf "%s\n" $(strip $1) | tac)

reverse_if_modern_ld = $(shell echo $(strip $1) | tr ' ' '\n' | tac)

CFLAGS := \
	$(MBITS) \
	-fPIC \
	-fmessage-length=0 \
	-fnon-call-exceptions \
	-Wall \
	-Werror \
	-Wno-strict-aliasing \

CFLAGS += \
    -Wno-stringop-truncation \
    -Wno-format-truncation \
    -Wno-int-in-bool-context \

# GCC 11 has a false positive issue with -Wstringop-overflow, fixed in gcc 12
ifeq ($(GCC_MAJOR_VERSION), 11)
    CFLAGS += -Wno-stringop-overflow
endif

# Clearcase assumes .o's compiled with AlmaLinux 8.3 are winkinable for 8.5
# But this breaks precompiled headers or other things as system headers do not match exactly
CFLAGS += -DOS_NAME=$(OS_NAME)

CPPFLAGS := \
	$(CFLAGS) \
	-Wno-reorder \

LDFLAGS  := $(MBITS) -Wl,--gc-sections -Wl,--fatal-warnings

CLEARCASE_BLD_UMASK := 002

LICENSING_LIBRARY_ARGS := \
	-Wl,--exclude-libs,libstgcore_licensing_client.a -Wl,--exclude-libs,libstgcore_licensing_client.a.1 -lstgcore_licensing_client \
	-u _Z10__TMP592__v -u __TMP593__ -u __TMP594__

ENCRYPTION_LIBRARY_ARGS := \
    -lstgcore_qce \

# Map files generated by LD used for license checks and otherwise
# This is important, do not disable
OBJECT_MAPS_DEST := /vobs/release/object_maps

# This is to pass to valgrind commands (valgrind, helgrind, callgrind)
# Skip anything we don't care about, but make sure not to skip things like
# shells/gmake/perl/etc which can invoke things we do care about
VALGRIND_TRACE_CHILDREN_SKIP := --trace-children-skip=/usr/bin/g++,/usr/bin/mv,/usr/bin/cp,/usr/bin/rm,/usr/bin/mkdir,/bin/tar,/usr/bin/tar,/usr/bin/touch,/usr/bin/ls,*/bin/ps,/usr/bin/echo,/usr/bin/diff,/usr/bin/ldd,/usr/bin/nm,/usr/bin/getopt,/usr/bin/lsb_release,/usr/bin/git,/usr/bin/svn,/usr/bin/svnlook,/usr/bin/rsync,/usr/bin/zenity,/usr/sbin/lsof,*/bin/grep,/bin/tr,*/QtWebEngineProcess,$(CT),*/clangd,${EXTRA_VALGRIND_TRACE_CHILDREN_SKIP}

# Disable boost test colors during the automated build - they'll show up when running the test manually
export BOOST_TEST_COLOR_OUTPUT := no

MALLOC_LIBS :=
ifeq "$(BUILD_TYPE)" "opt"
ifneq "$(OS_NAME)" "CentOS_7.9.2009"
MALLOC_LIBS += -ljemalloc
endif
endif
