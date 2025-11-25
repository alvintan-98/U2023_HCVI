include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES += tmu_fxtmp_MeasureFrequencyByCountEUT.cpp
UTSO_SOURCES += tmu_fxtmp_MeasureFrequencyByCountLIB.cpp

UNA_FILES += tmu_fxtmp_MeasureFrequencyByCountHUT.una
ERR_FILES += tmu_fxtmp_MeasureFrequencyByCountEUT.err
PATTERN_FILES +=  $(wildcard ./Patterns/*.uno)
README_FILES += README.txt
QFC_FILES += $(wildcard *.qfc)

COPY_FILES := $(UNA_FILES) $(ERR_FILES) $(PATTERN_FILES) $(README_FILES) $(QFC_FILES) $(CONFIG_FILES)


CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB -DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/source/include \
	-I/vobs/bifs \
	-I/vobs/idrivers/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/src/include/FX1 \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/idrivers \
	-I/vobs/methods/include \
	-I/vobs/diags/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
    -isystem $(BOOST_DIR)/include \

UTSO_LIBS:=	-lecbit_support 

include /vobs/lc-comp/cosmos/environment/make/eut.mk
