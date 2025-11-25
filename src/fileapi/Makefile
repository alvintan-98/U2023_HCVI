OPTIMIZATION_LEVEL := -O3

include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := stgcore_fileapi

CPPINCS := \
	-I/vobs/src \
	-I/vobs/src/encryption \
	-isystem $(BOOST_DIR)/include \
	-isystem $(LIBARCHIVE_DIR)/include \

CXXFLAGS += -fvisibility=hidden -fvisibility-inlines-hidden

CPPSOURCES := CopyFile.cpp FileStream.cpp ExportFiles.cpp TarFiles.cpp

LIBPATHS := \
	-L$(LIBARCHIVE_DIR)/lib \

LIBS := \
	-Wl,--version-script=symbols.list \
	-Bsymbolic \
	-Wl,--no-undefined \
	$(ENCRYPTION_LIBRARY_ARGS) \
	-lboost_unison_filesystem \
	-larchive \
	$(LICENSING_LIBRARY_ARGS) \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
