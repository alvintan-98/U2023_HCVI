include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	$(wildcard *.exp)\
	$(wildcard *.pat)\
	$(wildcard *.tmg)\
	$(wildcard *.adr)\
	$(wildcard *.stk)\
	$(wildcard *.dpm)\

EXCLUDE_SOURCES := \
	Pat_PatSeq_SVM_DPMO_DPMO_CPMK_KAL_HD.exp\

COPY_SOURCES := \
	$(filter-out $(EXCLUDE_SOURCES), $(COPY_SOURCES))

COPY_DEST := \
	$(TARGET_DEST)/common/test_programs/diags/Patterns/FX1

include /vobs/lc-comp/cosmos/environment/make/copy.mk
