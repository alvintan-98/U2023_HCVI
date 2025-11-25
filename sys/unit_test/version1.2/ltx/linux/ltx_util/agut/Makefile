include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := LTXAGUT

CPPDEFS := \
	-DC_PLUSPLUS=1 \
	-DENVISION_TC \
	-DPHASE_EXEC_LIB=1 \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \

LIBPATHS := \
	-L/vobs/sys/unit_test/version1.2/ltx/linux \

LIBS := \
	-lUnitTest++ \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

