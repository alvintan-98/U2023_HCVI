include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := evxaRITdb.ut

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/src/include \
	-I/vobs/ui \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/lc-comp/cosmos \

LIBS := \
	-levxa \
	-luxi \
	-luipc \
	-lCosmLib \
	-lboost_unit_test_framework-unison \
	-lboost_system-unison \
	-lboost_filesystem-unison \
	-lboost_system-unison \


LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=$(ARCH_DEST)/$(LIB) \

include /vobs/lc-comp/cosmos/environment/make/unittest.mk

