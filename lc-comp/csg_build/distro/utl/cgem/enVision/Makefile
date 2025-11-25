include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := cgem
BIN_DEST := $(ARCH_DEST)/com

CPPDEFS := \
	-DLINUX_TARGET \
	-D_TEST_CGEM_BASE_INCLUDES_ \
	-DINCLUDE_STDF_VERSION_4 \
	-DSTDF_USE_FD_IN \
	-DHAVE_CGEM_ENVISION \
	-D_Linux_ \
	-DBUILD_OS=\"cnt6.2\" \
	-DTESTER_TYPE=\"unison\" \
	-D_unison_ \

CPPINCS := \
	-I/vobs/lc-comp/csg_platform/enVision/cgem \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_mtp \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/vobs/sys/include \
	-I/vobs/lc-comp/csg_core/cgem/cgemapi2 \
	-I/vobs/lc-comp/csg_core/cgem/common \
	-I/vobs/lc-comp/csg_core/cgem/equipLib/common \
	-I/vobs/lc-comp/csg_core/cgem/secsapi \
	-I/vobs/lc-comp/csg_core/cgem/hsmslib \
	-I/vobs/lc-comp/csg_core/cgem/amcl_threads \
	-I/vobs/lc-comp/csg_core/cgem/cgemNoGuiLib \
	-isystem /usr/include/libxml2 \
	-I/vobs/lc-comp/csg_core/utilities/stdf \
	-I/vobs/lc-comp/csg_platform/unison/include \
	-I/vobs/lc-comp/csg_platform/enVision/cgem/cgem/cgemBare \
	-I/vobs/lc-comp/csg_core/curi/controller/common/native \
	-I/vobs/release/include \

CPPFLAGS += -Wall -pthread -fno-strict-aliasing

LIBS := \
	-Wl,--no-undefined \
	$(LICENSING_LIBRARY_ARGS) \
	-lhsms \
	-lsecsapi \
	-lcgem2 \
	-lamcl_threads \
	-lcgemCtrl \
	-levxa \
        -lstgcore_uxi_servants \
        -lstgcore_uxi \
	-pthread \
	-ldl \
	-lrt \
	-lxml2 \
	-lclasslib \
	-lsys \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
