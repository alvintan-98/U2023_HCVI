ifeq "$(OSTYPE)" "linux"

include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libpaho-mqttpp3.so \
	libpaho-mqttpp3.so.1 \
	libpaho-mqttpp3.so.1.0.0

COPY_SRC := /vobs/release/$(ARCH_NAME)/$(LIB)/vendor
COPY_DEST := $(ARCH_DEST)/$(LIB)/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/$(LIB)/vendor/%: $(PAHO_CPP_DIR)/$(LIB)/%
	$(copy-file-or-directory-or-link)

.NO_CONFIG_REC: \
	libpaho-mqttpp3.so \
	libpaho-mqttpp3.so.1

else

include ../../../build/make/base.mk

COPY_SOURCES := \
	paho-mqttpp3.dll \
	paho-mqttpp3.exp \
	paho-mqttpp3.ilk \
	paho-mqttpp3.lib \
	paho-mqttpp3.pdb \

COPY_SRC     := $(PAHO_CPP_DIR)/$(ARCH_NAME)/lib
COPY_DEST    := $(VOBS)/release/bin

include $(VOBS)/build/make/copy.mk

endif
