include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
    smcplus.conf \
    smcplus_dual.config \
    smcplus_BoardUser_setuplist_automation.xml \
    Dcv_Auto_Run.py

COPY_DEST := $(TARGET_DEST)/inhouse/python/idrivers/rf/reddragon/automation

include /vobs/lc-comp/cosmos/environment/make/copy.mk

$(COPY_DEST)/Dcv_Auto_Run.py: /vobs/diags/instruments/dcv_common/Dcv_Auto_Run.py
	$(copy-file-or-directory-or-link)
