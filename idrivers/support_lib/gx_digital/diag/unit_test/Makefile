include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

# Library section
CPPDEFS:= -DC_PLUSPLUS
CPPINCS := \
	-I/vobs/idrivers \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/idrivers \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-isystem $(BOOST_DIR)/include \


COPY_FILES := $(wildcard *.gold *.xml *.err)

#warning: inverse dependency order is important
LIBPATHS := \
	-L$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/global_phx/$(IDRIVERS_REVISION) \
	-L$(ARCH_DEST)/plugins/config/optional/PHX/gx1/$(IDRIVERS_REVISION) \
	-Wl,-rpath=$(ARCH_DEST)/plugins/config/optional/PHX/gx1/$(IDRIVERS_REVISION) \
	-Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

LIBS:=	-lgx_config_support -lglobal_phx_digital \
	-lGX1DiagPatternParser -lGX1DiagPatternLoader -lCapWorker -lCap -lCosmLib -lTesterBus

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk

