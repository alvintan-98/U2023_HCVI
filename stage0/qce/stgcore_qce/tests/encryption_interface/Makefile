include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := encryption_interface_test

STGCORE_QCE_DIR := ../..
STGCORE_QCE_OBJ_DIR := $(STGCORE_QCE_DIR)/$(ARCH_NAME)_$(BUILD_BITS)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I$(STGCORE_QCE_DIR) \
	-I$(STGCORE_QCE_DIR)/tests \
	-I/vobs/src/encryption \

LIBS += \
	-ldl \
	-lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	-lboost_unison_iostreams \
	$(ENCRYPTION_LIBRARY_ARGS)

WOPTIONS += -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
