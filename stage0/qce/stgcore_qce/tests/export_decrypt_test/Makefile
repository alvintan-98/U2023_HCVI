include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := export_decrypt_test

STGCORE_QCE_DIR := ../..
STGCORE_QCE_OBJ_DIR := $(STGCORE_QCE_DIR)/$(ARCH_NAME)_$(BUILD_BITS)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I$(STGCORE_QCE_DIR) \
	-I$(STGCORE_QCE_DIR)/tests \
	-I/vobs/sys/include \
	-I/vobs/lc-comp/cosmos \

LIBS += \
	-ldl \
	-lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	-lCosmLib \
	-lstgcore_comm_utils \

WOPTIONS += -Wall -Wextra

BINCHECKER_FROM := /vobs/sys/unison_test/AUT/BinChecker
BINCHECKER_DEST := $(LOCAL_DEST)/BinChecker
BINCHECKER_FILES := \
	Program/BinChecker.una \
	Program/enVisionCoords.def \
	Libraries/AppsLib/BinChecker.cpp \

$(BINCHECKER_DEST)/%: $(BINCHECKER_FROM)/%
	$(copy-file-or-directory-or-link)

BINCHECKER_DEST_FILES := $(addprefix $(BINCHECKER_DEST)/, $(BINCHECKER_FILES))

$(BINCHECKER_DEST)/Libraries/AppsLib/$(ARCH_NAME)/libBinCheckerAppLib.un.so: $(BINCHECKER_DEST_FILES)
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -force -f $(BINCHECKER_DEST)/Program/BinChecker.una

buildtest:: $(BINCHECKER_DEST)/Libraries/AppsLib/$(ARCH_NAME)/libBinCheckerAppLib.un.so

COPY_SOURCES := CsvTest/CsvTest.una CsvTest/limit.csv
COPY_DEST := $(LOCAL_DEST)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
