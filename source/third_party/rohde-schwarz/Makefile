include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := libpciecontroller.so librsvisa.so libsocketcontroller.so 

COPY_SRC  := $(RSSGS_DIR)/SharedLibraries-Dlls/CentOS-$(BUILD_BITS)
COPY_DEST := $(ARCH_DEST)/lib$(subst 32,,$(BUILD_BITS))/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk
