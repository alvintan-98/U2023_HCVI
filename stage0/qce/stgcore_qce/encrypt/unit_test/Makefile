include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := encrypt_test

STGCORE_QCE_DIR := ../..
STGCORE_QCE_OBJ_DIR := $(STGCORE_QCE_DIR)/$(ARCH_NAME)_$(BUILD_BITS)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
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
	$(STGCORE_QCE_OBJ_DIR)/encrypt/EncryptedBytes.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/EncryptedDevice.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/EncryptedStream.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/EncryptionKeyContext.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/Encryption_AES256CTR.o \
	$(STGCORE_QCE_OBJ_DIR)/encrypt/ImportCallback.o \

LIBS += \
	-ldl \
	-lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	-lboost_unison_iostreams \
	-lstgcore_uipc \
	$(OPENSSL_DIR)/lib64/libcrypto.a \

WOPTIONS += -Wall -Wextra

COPY_SOURCES := Encrypted_V2.una UnsupportedEncrypted_V1.una
COPY_DEST := $(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
