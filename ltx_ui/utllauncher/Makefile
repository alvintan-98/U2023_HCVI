include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := utllauncher

CPPINCS := \
	-I/vobs/ui \
	-I/vobs/src \
	-I/vobs/sys \
	-I/vobs/sys/include \
	-I/vobs/lc-comp \
	-I/vobs/sys/tpra \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/release/include \
	-isystem $(BOOST_DIR)/include \
	-Wall \

LIBS += -lCosmLib -luxi -luipc -ldl -lsys -lstgcore_tpra -lboost_unison_filesystem $(LICENSING_LIBRARY_ARGS)

ifeq "$(PRODUCT)" "unison-tools"
COPY_DEST_FILES :=\
	$(UNISON_TOOLS)/common/defaults/pe_server_config_svn.ini \
	$(UNISON_TOOLS)/common/pe_server/pe_server_config.ini \

$(UNISON_TOOLS)/common/defaults/pe_server_config_svn.ini: pe_server_config_svn.ini 
	$(copy-file-or-directory-or-link)

$(UNISON_TOOLS)/common/pe_server/pe_server_config.ini: pe_server_config_svn.ini
	$(copy-file)

prebuild:: $(COPY_DEST_FILES)

clean::
	$(RM) -rf $(COPY_DEST_FILES)

LAUNCHER_LINK_DEST := $(UNISON_TOOLS)/bin/
LAUNCHER_LINK := $(LAUNCHER_LINK_DEST)/utllauncher

postbuild:: $(LAUNCHER_LINK)

$(LAUNCHER_LINK):
	$(MKDIR) -p $(LAUNCHER_LINK_DEST)
	cd $(LAUNCHER_LINK_DEST); $(LN) -s ../$(ARCH_NAME)/bin/utllauncher .

include /vobs/lc-comp/cosmos/environment/make/copy.mk
endif
include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

ifeq "$(PRODUCT)" "unison-tools"
# Copy utllauncher into the unison_tools directory
executable:: $(TARGET_DEST)/unison_tools/$(ARCH_NAME)/bin/$(TARGET)

$(TARGET_DEST)/unison_tools/$(ARCH_NAME)/bin/$(TARGET): $(BIN_DEST)/$(TARGET)
	$(copy-file)
	$(CHMOD) g-w $@
endif
