include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := IniRead

LIBS := \
    -lboost_unison_unit_test_framework \
    -lboost_unison_filesystem \

LIBS += -Wl,-R,$(BOOST_DIR)/$(LIB)

CPPSOURCES := \
	/vobs/ima/system/src/oicUnison/CSCOICNonGuiUtils.cpp \
	/vobs/ima/system/src/oicUnison/ini.cpp \
	IniRead.cpp \

CPPINCS := \
	-I/vobs/ima/system/src/oicUnison \
	-I/vobs/sys/include \
    -isystem $(BOOST_DIR)/include \

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
