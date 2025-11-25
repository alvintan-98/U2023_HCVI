include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := type1

LIB_DEST := /vobs/idrivers/common/unit_test/MTPerformance/$(ARCH_NAME)/idrivers/required/gperf/type1/1.0

CPPDEFS := \
	-DC_PLUSPLUS \
	-DGCC \
	-DV3 \

CPPFLAGS += \
	-fnon-call-exceptions \
	-fmessage-length=0 \
	-fcheck-new \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/src/include \
	-I/vobs/vars/include \
	-I/vobs/vars/include/dev \
	-I/vobs/vars/include/user \

WOPTIONS := -Wno-sign-compare -Wno-unused-but-set-variable -Wno-maybe-uninitialized

include /vobs/lc-comp/cosmos/environment/make/idriver.mk

