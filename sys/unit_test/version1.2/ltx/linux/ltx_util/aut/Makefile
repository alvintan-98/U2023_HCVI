include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := LTXapplicationUT

CPPDEFS := \
	-DC_PLUSPLUS \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp

LIBS := \
	-lUnitTest++ \
	-lstgcore_uxi \
	-lstgcore_uipc \
	-lstgcore_comm_utils \

WOPTIONS := -Wno-sign-compare

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

