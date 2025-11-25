include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/apps_support/com
COPY_SOURCES := \
    account_config \
    docTar \
    plot_monitor.ksh \
    program_db_eeprom \
    program_eeprom \
    program_pb_eeprom \

NEDIT := $(COPY_DEST)/nedit
NEDIT_LOCAL := nedit.linux

prebuild:: $(NEDIT)

$(NEDIT): $(NEDIT_LOCAL)
	$(copy-file)

include /vobs/lc-comp/cosmos/environment/make/copy.mk
