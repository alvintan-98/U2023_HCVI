include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPINCS += \
    -isystem $(BOOST_DIR)/include

LIBS += -ldl -pthread -lboost_unison_filesystem -lstgcore_comm_utils

COPY_SOURCES := \
	$(wildcard BIFTest/*.cpp) \
	$(wildcard testFiles/*.cpp) \
	$(wildcard gold/*.gold) \

COPY_DEST := $(LOCAL_DEST)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/sut.mk

