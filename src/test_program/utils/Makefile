include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET  := TestProgramUtils

CPPINCS := \
	-I/vobs/src \
	-I/vobs/sys/include \
	-isystem $(BOOST_DIR)/include \

LIBS += \
	-Bsymbolic \
	-Wl,--no-undefined \
	-lstgcore_program_data \
	-lstgcore_ascii_io \
	-lsys \
	-lboost_unison_filesystem \
	-lboost_unison_regex \
	-lstgcore_fileapi \

OPTIMIZATION_LEVEL := -O3

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden

CPPSOURCES := ProgramFileList.cpp ReadExportConfig.cpp ExportManifest.cpp ExportProgram.cpp WatermarkFile.cpp EncryptContext.cpp

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
