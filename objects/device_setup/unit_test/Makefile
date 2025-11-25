include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/sys \
	-isystem $(BOOST_DIR)/include

LIBPATHS += \
	-L$(ARCH_NAME)/$(LIB) \
	-L$(BOOST_DIR)/$(LIB) \

LIBS := \
	-lCosmLib \
	-lstgcore_comm_utils \
	-lboost_unison_filesystem \

UNSO_SOURCES := \
    SureTestSource.cpp

UNSO_CFLAGS := \
    -I/vobs/src/include \
    -I/vobs/ltx_mtp \
    -I/vobs/source/include \
    -I/vobs/source/include/dev \
    -I/vobs/objects/include/dev

include /vobs/lc-comp/cosmos/environment/make/sut.mk
