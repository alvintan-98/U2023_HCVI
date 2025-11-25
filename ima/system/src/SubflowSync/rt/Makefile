include /vobs/build/make/base.mk
include /vobs/build/make/paths.mk

TARGET := stgcore_subflowsyncRT

CPPSOURCES := SubflowSyncPublisherImpl.cpp

CPPINCS := \
	-I/vobs/release/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_sys \
	-I/vobs/src/include \
	-I/vobs/source/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \
	-I/vobs \
	-I/vobs/src/phase_exec_lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/objects/uipc/envision/include \
	-I/vobs/objects/uipc/client_lib \
	-I/vobs/src/exec/threads \
	-I. \
	-I/vobs/objects \
	-I/vobs/src \

CPPDEFS := -DLINUX -DENABLE_DEBUG -DTRIL -DLINUX_TARGET -DENVISION -DENVISION_TC -DPHASE_EXEC_LIB -Di686 -DFORCE -DUNIFIED_BUILD -D_POSIX_C_SOURCE=199506L -D__EXTENSIONS__ -DNARROWPROTO -DXTFUNCPROTO -DC_PLUSPLUS

WOPTIONS += -Wextra -Wno-conversion -Wno-missing-field-initializers -Wno-ignored-qualifiers

LIBS := \
    -lstgcore_uipc \
    $(LICENSING_LIBRARY_ARGS)

include /vobs/build/make/compile.mk
include /vobs/build/make/library.mk

