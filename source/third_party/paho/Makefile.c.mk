ifeq "$(OSTYPE)" "linux"

include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libpaho-mqtt3a.so \
	libpaho-mqtt3a.so.1	\
	libpaho-mqtt3a.so.1.3.0 \
	libpaho-mqtt3c.so \
	libpaho-mqtt3c.so.1 \
	libpaho-mqtt3c.so.1.3.0

COPY_SRC := /vobs/release/$(ARCH_NAME)/$(LIB)/vendor
COPY_DEST := $(ARCH_DEST)/$(LIB)/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/$(LIB)/vendor/%: $(PAHO_C_DIR)/$(LIB)/%
	$(copy-file-or-directory-or-link)

.NO_CONFIG_REC: \
	libpaho-mqtt3a.so \
	libpaho-mqtt3a.so.1	\
	libpaho-mqtt3c.so \
	libpaho-mqtt3c.so.1

else

include ../../../build/make/base.mk

COPY_SOURCES := \
	paho-mqtt3a.dll \
	paho-mqtt3a.exp \
	paho-mqtt3a.ilk \
	paho-mqtt3a.lib \
	paho-mqtt3a.pdb \
	paho-mqtt3c.dll \
	paho-mqtt3c.exp \
	paho-mqtt3c.ilk \
	paho-mqtt3c.lib \
	paho-mqtt3c.pdb \

COPY_SRC     := $(PAHO_C_DIR)/$(ARCH_NAME)/lib
COPY_DEST    := $(VOBS)/release/bin

include $(VOBS)/build/make/copy.mk

endif
