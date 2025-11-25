include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := testProgramUtilsTest

CPPINCS := \
	-I/vobs/src \
	-I/vobs/sys \
    -I/vobs/sys/include \
    -I/vobs/src/fileapi \
	-I/vobs/src/program_data \
	-isystem $(BOOST_DIR)/include \

LIBS := \
	-lstgcore_program_data \
	-lstgcore_ascii_io \
	-lTestProgramUtils \
	-lboost_unison_unit_test_framework \
	-lboost_unison_filesystem \
	-lsys \

WOPTIONS += -Wall -Wextra

COPY_SOURCES := EncryptedV1.una EncryptedV2.una Watermark.txt ExportHeaderDir/Header.una ExportHeaderDir/PlusOne.tpra ExportHeaderDir/PlusOne.una ExportHeaderDir/Watermark.txt

COPY_DEST := $(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/unittest.mk
