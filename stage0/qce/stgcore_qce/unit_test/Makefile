include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := qce_test

CPPSOURCES := TestRunner.cpp RemoteDebugTest.cpp APITest.cpp

STGCORE_QCE_DIR := ..
STGCORE_QCE_OBJ_DIR := $(STGCORE_QCE_DIR)/$(ARCH_NAME)_$(BUILD_BITS)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I$(STGCORE_QCE_DIR) \
	-I$(STGCORE_QCE_DIR)/tests \
	-I/vobs/src/encryption \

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
	$(STGCORE_QCE_OBJ_DIR)/Damage.o \
	$(STGCORE_QCE_OBJ_DIR)/InterfaceImpl.o \
	$(STGCORE_QCE_OBJ_DIR)/KeyUipcServer.o \
	$(STGCORE_QCE_OBJ_DIR)/RemoteDebugCallbacks.o \
	$(STGCORE_QCE_OBJ_DIR)/RemoteDebugTimeout.o \
	$(STGCORE_QCE_OBJ_DIR)/idl/EncryptedKeys.o \

LIBS += \
	-ldl \
	-lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	-lboost_unison_iostreams \
	-lstgcore_uipc \
	$(OPENSSL_DIR)/lib64/libcrypto.a \

WOPTIONS += -Wall -Wextra

$(LOCAL_DEST)/api_test_child: $(LOCAL_DEST)/TestRunner.o $(LOCAL_DEST)/APITestChild.o
	$(RM) -f $@
	$(MKDIR) -p $(dir $@)
	$(PRELD) $(INSTR) $(LD) $(LDFLAGS) $(SANITIZER_HELPER) $(LIBPATHS) $^ $(LIBS) -o $@

buildtest:: $(LOCAL_DEST)/api_test_child

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
