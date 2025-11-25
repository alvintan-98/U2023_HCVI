include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := impl_test
STGCORE_QCE_DIR := ../../..
STGCORE_QCE_OBJ_DIR := $(STGCORE_QCE_DIR)/$(ARCH_NAME)_$(BUILD_BITS)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-isystem $(RAPIDJSON_DIR) \
	-I$(STGCORE_QCE_DIR) \

LIBS += \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/cryptography/Error.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/cryptography/Cryptography.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/cryptography/ImportExport.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/cryptography/Versions.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/cryptography/algorithms/AES.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/cryptography/algorithms/KDF.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/cryptography/algorithms/PKeyHolder.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/cryptography/algorithms/OpenSSLErrors.o \

LIBS += \
	-ldl \
	-lboost_unison_unit_test_framework \
	$(OPENSSL_DIR)/lib64/libcrypto.a \

WOPTIONS += -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
