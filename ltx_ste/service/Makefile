include /vobs/lc-comp/cosmos/environment/make/base.mk

CADENCE_FILES = \
    inventory.cst \
#    ebus_ck.tp \
#

CADENCE_BTH = $(CADENCE_FILES:.tp=.bth)
CADENCE_VTI = $(CADENCE_FILES:.tp=.vti)
CADENCE_NO_EXT = $(CADENCE_FILES:.tp=)

DIAG_DIR := $(ARCH_DEST)/diagnostics

CADENCE_DIAG_FILES := \
	inventory.cst \
	$(CADENCE_VTI) \

CADENCE_DIAG := $(CADENCE_DIAG_FILES:%=$(DIAG_DIR)/%)

COPY_DEST := $(ARCH_DEST)/service
COPY_SOURCES := \
    $(CADENCE_NO_EXT) \
    eeprom_list \
    crate_power_on \
    load_tm_driver \
    ph_port_check.ksh \

$(DIAG_DIR)/%: %
	$(copy-file)

DEST_VTI := $(CADENCE_VTI:%=$(COPY_DEST)/%)

prebuild:: 
postbuild:: $(CADENCE_DIAG) 

include /vobs/lc-comp/cosmos/environment/make/copy.mk

clean::
	$(RM) -f *.vti *.bth
	$(RM) -f $(CADENCE_DIAG)









