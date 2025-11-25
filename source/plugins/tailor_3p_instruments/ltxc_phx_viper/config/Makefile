include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

TARGET := LTXC_PHX_VIPER
LIB_DEST:= $(ARCH_DEST)/plugins/config/optional/PHX/viper/$(VIPER_REVISION)

# Library section
CPPDEFS :=
CPPINCS := \
	-isystem $(BOOST_DIR)/include \
    -I/vobs/idrivers \
    -I/vobs/lc-comp/core \
    -I/vobs/lc-comp/cosmos/ \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers/ \

COMMON_DIR := $(LIB_DEST)/fpga

LIBS := -lPhxTailorInfra

LIBPATHS:= \
    -Wl,-rpath='$$ORIGIN'/../../../../../../$(LIB) \

LDFLAGS += -O2 -Werror

include /vobs/lc-comp/cosmos/environment/make/copy_fpga.mk
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
