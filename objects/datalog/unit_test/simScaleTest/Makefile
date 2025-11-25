include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := ScaleTest.cpp

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB
CPPINCS := \
	-I/vobs/src/include/FX1 \
	-I/vobs/ui \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/source/third_party/SQLiteCpp/include \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-isystem $(BOOST_DIR)/include \
	-isystem $(PAHO_C_DIR)/include \
	-isystem $(PAHO_CPP_DIR)/include \
	-isystem $(TAOCPP_DIR) \

LIBS += -lstgcore_uipc
LIBS += $(PAHO_C_DIR)/$(LIB)/libpaho-mqtt3a-static.a
LIBS += $(PAHO_CPP_DIR)/$(LIB)/libpaho-mqttpp3.a

COPY_FILES := $(wildcard *.una *.uno *.err *.csv *.xml)
COPY_FILES += LimitTableLib.cpp 
COPY_FILES += ${ARCH_NAME}/libApplicationLibrary_0.un.so

ifeq ($(origin UNA_SOURCE), undefined)
        UNA_SOURCE := $(wildcard *.una)
endif

${ARCH_NAME}/libApplicationLibrary_0.un.so:
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -force -f "$(UNA_SOURCE)"

clean::
	rm -rf ${ARCH_NAME}

include /vobs/lc-comp/cosmos/environment/make/sut.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk
