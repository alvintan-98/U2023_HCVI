include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := RITdbTest.cpp EUIDTest.cpp

LIBS += -lboost_unison_date_time -Wl,-R,$(BOOST_DIR)/$(LIB)
LIBS += $(PAHO_C_DIR)/$(LIB)/libpaho-mqtt3a-static.a
LIBS += $(PAHO_CPP_DIR)/$(LIB)/libpaho-mqttpp3.a
LIBS += $(LICENSING_LIBRARY_ARGS)

COPY_FILES := 

include /vobs/lc-comp/cosmos/environment/make/sut.mk

CPPINCS := \
	-I/vobs/vars/include \
	-I/vobs/sys/include \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/idrivers/include \
	-I/vobs/release/3pdi/include \
	-I/vobs/release/$(ARCH_NAME)/include \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include \
	-I/vobs/lc-comp \
	-I/vobs/source/third_party/SQLiteCpp/include \
	-I/vobs/ltx_mtp \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/vobs/release/include \
	-isystem $(BOOST_DIR)/include \
	-isystem $(PAHO_C_DIR)/include \
	-isystem $(PAHO_CPP_DIR)/include \
	-isystem $(TAOCPP_DIR)
