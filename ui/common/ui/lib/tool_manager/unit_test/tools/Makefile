include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := tool
BIN_DEST := $(LOCAL_DEST)

COPY_SOURCES := config.xml
COPY_DEST := $(LOCAL_DEST)

CPPINCS := \
        -I/vobs/ui/include \

#Temporary solution for 64 bit support.Discussed with Ruben Ghafadaryan.
ifeq "$(MBITS)" "-m64"
LIBPATHS := \
	-L$(ARCH_DEST)/lib64 \
        -Wl,-rpath=$(ARCH_DEST)/lib64 \

else
LIBPATHS := \
	-L$(ARCH_DEST)/lib \
        -Wl,-rpath=$(ARCH_DEST)/lib \

endif
LIBS := \
        -lui \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
include /vobs/lc-comp/cosmos/environment/make/copy.mk
