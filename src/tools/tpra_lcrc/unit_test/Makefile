include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := TpraRevCompare.ut

CPPINCS += \
        -I/vobs/sys/include \
        -I/vobs/sys \
        -isystem $(BOOST_DIR)/include \
        -isystem $(RAPIDJSON_DIR) \


LIBPATHS := \

LIBS := \
        -lboost_unison_unit_test_framework \
        -lboost_unison_filesystem \
        -lboost_unison_system \
        -lstgcore_uxi \

LIBS +=  -Wl,--Bdynamic -Wl,--no-whole-archive

DIFFARGS := -r "CURR_TARGET_NAME" "$(TARGET_NAME)"

include /vobs/lc-comp/cosmos/environment/make/unittest.mk
