# Set PURE_SKIP to any other value or unset if you want this directory
# to be instrumented by Purify/PureCov/Quantify. base.mk must be included
# **after** PURE_SKIP if it's defined because it's used by base.mk
PURE_SKIP := yes

include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	Argument.cpp \
	CompileMethod.cpp \
	EVSOStatus.cpp \
	MethodCompiler.cpp \

# To dump the internal data of MethodCompiler you may
# use -DSHIRLEY_DEBUG macro both for release and debug builds

CPPDEFS := \
	-DLINUX  \
	-DENABLE_DEBUG  \
	-DTRIL \
	-DLINUX_TARGET \
	-DENVISION \
	-DSTAND_ALONE \
	-DPHASE_SA_TOOLS \
	-Di686  \
	-DFORCE\
	-DUNIFIED_BUILD \
	-DNARROWPROTO \
	-DXTFUNCPROTO   \
	-DC_PLUSPLUS \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \

CPPINCS := \
	-I. \
	-I/vobs/release/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/vobs/src/include/DNT \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/core/instrument_generic \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/usr/X11R6/include \
	-I/vobs/src \

CPPFLAGS += \
	-Bstatic \

LIBPATHS := \
	-Wl,--enable-new-dtags \
	-Wl,-z,origin \

LIBS := \
	-lltx_com \
	-lCosmLib \
	-lsys \
	-lstgcore_tpra \
 	-lboost_unison_filesystem \
	-lxml2 \
	-pthread \
	-lstgcore_ascii_io \
	-lstgcore_program_data \
	-lstgcore_comm_utils \

TARGET := MethodCompiler

prebuild:: dirs-and-links $(ARCH_DEST)/customer $(WORKING_DEST)/customer $(WORKING_DEST)/Stage1/customer $(WORKING_DEST)/Stage3.TRIL.FX1/customer

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable -Wno-class-memaccess

include /vobs/lc-comp/cosmos/environment/make/compile.mk

# When the MethodCompiler is run, it checks for this customer directory to
# make sure that the releases' directory hierarchy is valid. We probably don't
# need all of these so it should be simplified sometime.

$(TARGET_DEST)/$(ARCH_NAME):
	$(MKDIR) -p $@

$(WORKING_DEST)/Stage1:
	$(MKDIR) -p $@

$(WORKING_DEST)/Stage3.TRIL.VX6:
	$(MKDIR) -p $@

$(WORKING_DEST)/Stage3.TRIL.FX1:
	$(LN) -s Stage3.TRIL.VX6 $@

$(WORKING_DEST)/FX1:
	$(LN) -s Stage3.TRIL.VX6 $@

$(WORKING_DEST)/VX6:
	$(LN) -s -f Stage3.TRIL.VX6 $@

$(ARCH_DEST)/customer:
	$(LN) -s -f . $@

$(WORKING_DEST)/customer:
	$(LN) -s -f  ../../$(ARCH_NAME)/customer $@

$(WORKING_DEST)/Stage1/customer:
	$(LN) -s -f  ../../../$(ARCH_NAME)/customer $@

$(WORKING_DEST)/Stage3.TRIL.FX1/customer:
	$(LN) -s -f  ../../../$(ARCH_NAME)/customer $@


include /vobs/lc-comp/cosmos/environment/make/executable.mk

# We need this built before the executable phase.
library:: $(BIN_DEST)/$(TARGET)

dirs-and-links: $(TARGET_DEST)/$(ARCH_NAME) $(WORKING_DEST)/Stage1 $(WORKING_DEST)/Stage3.TRIL.VX6 $(WORKING_DEST)/Stage3.TRIL.FX1 $(WORKING_DEST)/FX1 $(WORKING_DEST)/VX6 $(ARCH_DEST)/customer /vobs/release/$(ARCH_NAME)/customer $(ARCH_DEST)/bin/make_dynamic $(ARCH_DEST)/bin/CompileApplLib $(ARCH_DEST)/bin/make-syms.pl

/vobs/release/$(ARCH_NAME)/customer:
	$(LN) -s -f . $@

$(ARCH_DEST)/bin/make_dynamic: /vobs/release/$(ARCH_NAME)/bin/make_dynamic
	$(copy-file)

/vobs/release/$(ARCH_NAME)/bin/make_dynamic: make_dynamic
	$(copy-file)

$(ARCH_DEST)/bin/CompileApplLib: /vobs/release/$(ARCH_NAME)/bin/CompileApplLib
	$(copy-file)

/vobs/release/$(ARCH_NAME)/bin/CompileApplLib: CompileApplLib
	$(copy-file)

$(ARCH_DEST)/bin/make-syms.pl: /vobs/release/$(ARCH_NAME)/bin/make-syms.pl
	$(copy-file)

/vobs/release/$(ARCH_NAME)/bin/make-syms.pl: make-syms.pl
	$(copy-file)

# gnu make compatibility
.NOTPARALLEL: dirs-and-links
