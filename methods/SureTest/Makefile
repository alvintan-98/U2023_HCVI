include /vobs/lc-comp/cosmos/environment/make/base.mk

METHOD := UnisonSureTests

# Do not copy any sources to destination area
COPY_SOURCES :=
METHOD_COMPILER_CFLAGS := -I/vobs/objects/include/dev -I/vobs/objects/include -I/vobs/source/include/dev -I/vobs/src/include -I/vobs/vars/include -I/vobs/idrivers/include -I/vobs/source/include/ -I/vobs/lc-comp/cosmos -I/vobs/lc-comp/core

include /vobs/lc-comp/cosmos/environment/make/method_common.mk

dumpy::
	echo "LOCAL_DIR " $(LOCAL_DIR)
	echo "METHOD_DIR " $(METHOD_DIR)
	echo "METHOD_LIB_VOBS " $(METHOD_LIB_VOBS)
	echo "METHOD_LIB_DEST " $(METHOD_LIB_DEST)
	echo "TARGET_DIR " $(TARGET_DIR)

