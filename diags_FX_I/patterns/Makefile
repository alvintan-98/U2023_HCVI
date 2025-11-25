include /vobs/lc-comp/cosmos/environment/make/base.mk


prebuild:: $(ARCH_DEST)/test_programs

$(ARCH_DEST)/test_programs:
	$(MKDIR) -p $(ARCH_DEST)
	$(MKDIR) -p $(TARGET_DEST)/common/test_programs
	$(LN) -s -f ../common/test_programs $(ARCH_DEST)/.

COPY_SOURCES := \
	$(wildcard *.exp)\
	$(wildcard *.pat)\
	$(wildcard *.tmg)\
	$(wildcard *.adr)\
	$(wildcard *.stk)\
	$(wildcard *.dpm)\

COPY_DEST := \
	$(TARGET_DEST)/common/test_programs/diags/Patterns/FX1

include /vobs/lc-comp/cosmos/environment/make/copy.mk
