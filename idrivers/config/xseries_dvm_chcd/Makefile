include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers/config \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \

TESTER_TYPE:= Xseries
TARGET:= LTXC_DVM_CHCD
PLUGIN_LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/$(TESTER_TYPE)/dvm_chcd/$(IDRIVERS_REVISION)

LIBS:= -lXseriesInfrastruc -lXseriesInit

LIBPATHS:= \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
