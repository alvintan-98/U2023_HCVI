include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := 3pdi_installer_util
CPPINCS := \
	-I/vobs/lc-comp/cosmos \
	-isystem $(BOOST_DIR)/include \
	-I$(LIBTIDY_DIR)/include/tidy

CPPSOURCES := main.cpp

LIBS := -Wl,--no-undefined \
		-lboost_unison_program_options -lboost_unison_filesystem \
		-L$(LIBTIDY_DIR)/lib64 -ltidy

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

doc::
	$(MKDIR) -p $(TARGET_DEST)/common/unison_doc/plugins
	$(ARCH_DEST)/bin/3pdi_installer_util --verbose
