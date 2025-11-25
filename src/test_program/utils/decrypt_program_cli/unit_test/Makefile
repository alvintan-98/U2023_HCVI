include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := decryptProgramTest
CPPINCS := \
	-I/vobs/src \
	-I/vobs/sys \
	-I/vobs/src/fileapi \
	-I/vobs/src/test_program/utils/export_program_cli \
	-I/vobs/src/test_program/utils \
	-isystem $(BOOST_DIR)/include \
	-isystem $(RAPIDJSON_DIR) \
	-isystem $(CURL_DIR)/include \
	-isystem $(CURLPP_DIR)/include \

LIBS := \
	-lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \

WOPTIONS += -Wall -Wextra

buildtest:: $(ARCH_NAME)_$(BUILD_BITS)/BinChecker/Program/BinChecker.una

$(ARCH_NAME)_$(BUILD_BITS):
	$(MKDIR) $(ARCH_NAME)_$(BUILD_BITS)

$(ARCH_NAME)_$(BUILD_BITS)/BinChecker/Program/BinChecker.una: $(ARCH_NAME)_$(BUILD_BITS)
	$(RSYNC) -r --exclude='*.contrib' ../../export_program_cli/unit_test/BinChecker $(ARCH_NAME)_$(BUILD_BITS)

COPY_SOURCES :=  encLogFile.log  logFile.gold

COPY_DEST := $(ARCH_NAME)_$(BUILD_BITS)


include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
