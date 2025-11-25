include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	$(wildcard *.exp)\
	$(wildcard *.pat)\
	$(wildcard *.tmg)\
	$(wildcard *.adr)\
	$(wildcard *.stk)\
	$(wildcard *.dpm)\

EXCLUDE_SOURCES := \
	HD_DigitalSendSlam_Div128.exp\
	HD_DigitalSendSlam_Div2048.exp\
	HD_DigitalSendSlam_Div2.exp\
	HD_DigitalSendSlam_Div32.exp\
	HD_DigitalSendSlam_Div512.exp\
	HD_DigitalSendSlam_Div8192.exp\
	HD_DigitalSendSlam_Div8.exp\
	HD_DpmDigitalSend_Di128.exp\

COPY_SOURCES := \
	$(filter-out $(EXCLUDE_SOURCES), $(COPY_SOURCES))

COPY_DEST := \
	$(TARGET_DEST)/common/test_programs/diags/Patterns/FX1

include /vobs/lc-comp/cosmos/environment/make/copy.mk
