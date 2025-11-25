include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := encryption_e2e
CPPINCS := \
	-I/vobs/src \
	-I/vobs/sys \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/sys/include \
    -I/vobs/src/fileapi \
    -I/vobs/src/test_program/utils/export_program_cli \
    -I/vobs/src/test_program/utils \
	-isystem $(BOOST_DIR)/include \
	-isystem $(CURLPP_DIR)/include \
	-isystem $(RAPIDJSON_DIR)

LIBS := \
	-lboost_unison_unit_test_framework \
    -lboost_unison_filesystem \
	-lstgcore_keyclient \
	-lcurl \
	-lcurlpp \
	-lstgcore_keyclient \
	-lstgcore_fileapi \

WOPTIONS += -Wall -Wextra

buildtest:: $(ARCH_NAME)_$(BUILD_BITS)/BinChecker/Program/BinChecker.una

$(ARCH_NAME)_$(BUILD_BITS):
	$(MKDIR) $(ARCH_NAME)_$(BUILD_BITS)

$(ARCH_NAME)_$(BUILD_BITS)/BinChecker/Program/BinChecker.una: $(ARCH_NAME)_$(BUILD_BITS)
	$(RSYNC) -r --exclude='*.contrib' BinChecker $(ARCH_NAME)_$(BUILD_BITS)
	cd $(ARCH_NAME)_$(BUILD_BITS)/BinChecker/Program; ${MAKE} -C gnu -f BinChecker.make

include /vobs/lc-comp/cosmos/environment/make/sut.mk
