include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET	:= DCVLoadboard

CPPSOURCES := \
	$(wildcard dcv_loadboard/*.cpp)

CPPINCS=\
	-isystem $(BOOST_DIR)/include \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers\
	-I/vobs/testscape/Source/Core/StiUtil\
	-I/vobs/testscape/Source/Core/SolarisPort\
	-I/vobs/testscape/Source/Core/StepDll\
	-I/vobs/testscape/Source/IDrivers/Inventory\
	-I/vobs/testscape/Source/Core/MathLib\
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_drivers/msd/Core/Include\
	-I/vobs/src/include\
	-I/vobs/src/include/FX1\
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_libs \
	-I/vobs/diags/include \
	-I/vobs/idrivers \
	-I/vobs/lc-comp/cosmos\
	-I/vobs/idrivers/XDB/Phoenix/derived\
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp \
	-I/vobs/objects/include/dev\

CPPDEFS	:=\
	-DEXCLUDE_DATACORE\
	-DLINUX -DTRIL -DLINUX_TARGET -DENVISION -DENVISION_TC -DPHASE_EXEC_LIB -Di686 -DFORCE -DUNIFIED_BUILD -D_POSIX_C_SOURCE=199506L -D__EXTENSIONS__ -DNARROWPROTO -DXTFUNCPROTO -DC_PLUSPLUS\

CPPFLAGS += \
	-fno-builtin \

LIBS := -loem_g -lInstrGeneric

WOPTIONS := -Wno-switch -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
