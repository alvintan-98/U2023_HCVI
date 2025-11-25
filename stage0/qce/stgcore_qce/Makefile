OPTIMIZATION_LEVEL := -O3

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := stgcore_qce

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-isystem $(RAPIDJSON_DIR) \
	-isystem $(OPENSSL_DIR)/include \
	-isystem $(VALGRIND_DIR)/include \
	-I/vobs/release/include \
	-I/vobs/src/encryption \
	-I. \

CFLAGS += -fvisibility=hidden
CPPFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden

CPPSOURCES := \
	encrypt/cryptography/Error.cpp \
	encrypt/cryptography/Cryptography.cpp \
	encrypt/cryptography/ImportExport.cpp \
	encrypt/cryptography/Versions.cpp \
	encrypt/cryptography/algorithms/AES.cpp \
	encrypt/cryptography/algorithms/KDF.cpp \
	encrypt/cryptography/algorithms/PKeyHolder.cpp \
	encrypt/cryptography/algorithms/OpenSSLErrors.cpp \
	encrypt/EncryptedBytes.cpp \
	encrypt/EncryptedDevice.cpp \
	encrypt/EncryptedStream.cpp \
	encrypt/EncryptionKeyContext.cpp \
	encrypt/Encryption_AES256CTR.cpp \
	encrypt/ImportCallback.cpp \
	Damage.cpp \
	InterfaceImpl.cpp \
	KeyUipcServer.cpp \
	RemoteDebugCallbacks.cpp \
	RemoteDebugTimeout.cpp \
	idl/EncryptedKeys.cpp \

LIBS := \
	-Wl,--version-script=symbols.list \
	-Wl,--no-undefined \
	-Wl,-Bsymbolic \
	-Wl,--exclude-libs,ALL \
	-gsplit-dwarf \

ifneq "$(BUILD_TYPE)" "dbg"
LIBS += -s
endif

LIBS += \
	-ldl \
	-lstgcore_uipc \
	-lboost_unison_filesystem \
	-lboost_unison_iostreams \
	$(OPENSSL_DIR)/lib64/libcrypto.a \

idl/EncryptedKeys.h: idl/EncryptedKeys.cpp

idl/EncryptedKeys.cpp: idl/EncryptedKeys.idl /vobs/release/$(ARCH_NAME)/bin/idlc
	/vobs/release/$(ARCH_NAME)/bin/idlc idl/EncryptedKeys.idl

prebuild:: idl/EncryptedKeys.cpp

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
