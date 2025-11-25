include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET    := Cap
AR_TARGET := Cap

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp/cosmos \

LIBS    := -lCosmLib

WOPTIONS := -Wno-unused-but-set-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

prebuild::	$(ARCH_DEST)/python/CAP.py

$(ARCH_DEST)/python/CAP.py:	CAP.py
	$(copy-file)

COPY_SOURCES := \
	CapArea.h \

COPY_DEST := $(TARGET_DEST)/3pdi/include/cap/area

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk
