include /vobs/lc-comp/cosmos/environment/make/base.mk

# This library will be created as libsys_static.a and not copied into the build
# This is to support tools that need some libsys code outside of the build,
# such as the CHAR documentation generation utility that is installed
# as a separate RPM package.

TARGET  	:=
AR_TARGET 	:= sys_static
LIB_DEST  	:= $(ARCH_NAME)/$(LIB)

# Avoid info messages in buildtest by building these into their own directory
LOCAL_DEST  	:= $(ARCH_NAME)_static

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/sys/include \

CPPOBJECTS := \
	$(LOCAL_DEST)/pugixml.o \
	$(LOCAL_DEST)/UnisonRev.o \

prebuild:: library

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

