include /vobs/build/make/base.mk
include /vobs/build/make/paths.mk

TARGET := uiiRt

CPPSOURCES := DatalogEvents.cpp ProgramEvents.cpp ProgramEventsPublisherImpl.cpp

CPPINCS := \
	-I/vobs/ui \
	-I/vobs/ltx_drivers/msd/etic -I/vobs/diags/include -I/vobs/testscape/Source -I/vobs/testscape/Source/IDrivers -I/vobs/testscape/Source/IDrivers/IDrivers -I/vobs/testscape/Source/IDrivers/Inventory -I/vobs/testscape/Source/IDrivers/Sba -I/vobs/testscape/Source/IDrivers/MeterMan -I/vobs/testscape/Source/Core -I/vobs/testscape/Source/Core/StiUtil -I/vobs/testscape/Source/Core/SolarisPort -I/vobs/cx_test_programs/Maintenance/DutSiteCommon \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_drivers \
	-I/vobs/src/include \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/src/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/source/include/dev \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/release/include \
	-isystem $(BOOST_DIR)/include \
	-I/usr/X11R6/include \
	-I/vobs \
	-I/vobs/src/phase_exec_lib/MultiSite \
	-I/vobs/src/phase_exec_lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/objects/uipc/envision/include \
	-I/vobs/objects/uipc/client_lib \
	-I/vobs/src/exec/threads \
	-I. \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-idirafter /usr/lib/$(ARCH_TYPE)-redhat-linux5E/include \
	-I/vobs/src/include/FX1 \

CPPDEFS := -DLINUX -DENABLE_DEBUG -DTRIL -DLINUX_TARGET -DENVISION -DENVISION_TC -DPHASE_EXEC_LIB -Di686 -DFORCE -DUNIFIED_BUILD -D_POSIX_C_SOURCE=199506L -D__EXTENSIONS__ -DNARROWPROTO -DXTFUNCPROTO -DC_PLUSPLUS

WOPTIONS += -Wextra -Wno-conversion -Wno-missing-field-initializers -Wno-ignored-qualifiers

LIBS := \
	-lstgcore_uipc \
    $(LICENSING_LIBRARY_ARGS)

include /vobs/build/make/compile.mk
include /vobs/build/make/library.mk

