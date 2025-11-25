#
HOSTTYPE=unix
OSTYPE=$(shell uname)

LIB_DDP_CORE_DIR=/ltx/lib

LIBDIR:=/ltx/extm/ovi/lib
DDAS:=/ltx/com/DDas -target fx1
DDLD:=/ltx/com/DDld -target fx1

DDAS_CMD:=LD_LIBRARY_PATH=.:$(LIBDIR):$(LIB_DDP_CORE_DIR) $(DDAS)
DDLD_CMD:=LD_LIBRARY_PATH=.:$(LIBDIR):$(LIB_DDP_CORE_DIR) $(DDLD)

%.do: %.ds FcPatternDig.eva
	$(DDAS_CMD) -o $@ $<

CSRC:= 	

NORMAL_PSRC:=  CPM_BurstTest.ds \
	CPM_FailTest.ds \
	CPM_TestJmp.ds \
	CPM_TestLoops.ds \
	CPM_TestLCR.ds \
	CPMRepeat.ds \
	DPMO_BurstTest.ds \
	CPM_DVMBurstTest.ds \
	CPM_3k_nop.ds \
	CPM_3k_rep2.ds \
	CPM_FlagTest.ds \
	WaitTest.ds \
	CPM_MatchTest.ds \
	CPM_MatchTestApp.ds \
	CPM_SwitchTest.ds \
	CPM_SwitchTest1.ds \
	CPM_Switch2.ds \
	CPM_SwitchStop.ds \
	CPM_LastJmp.ds \
	CPM_LastRet.ds \
	CPM_LastEndl1.ds \
	CPM_LastEndl2.ds \
	CPM_LastEndl3.ds \
	CPM_LastEndl4.ds \
	CPM_LastCJmp.ds \
	CPM_LastCJmp2.ds \
	CPM_LastCRet.ds \
	CPM_LastCRet2.ds \
	CPM_LastJsr.ds \
	CPM_LastCJsr.ds \
	CPM_LastCJsr2.ds \
	CPM_KATest.ds \
	CPM_KATest2.ds \
	DPM_Split1.ds \
	DPM_Split2.ds \
	DPM_Split3.ds \
	DPM_Split4.ds \
	DPM_Split5.ds \
	DPM_Split6.ds \
	DPM_Split7.ds \
	DPM_Split8.ds \
	DPM_SplitDSP_1.ds \
	DPM_SplitDSP_2.ds \
	DPM_SplitDSP_3.ds \
	DPM_SplitDSP_4.ds \
	DPM_SplitDSP_5.ds \
	DPM_SplitDSP_6.ds \
	DPM_SplitDSP_7.ds \
	DPM_Split1DVM.ds \
	DPM_Split2DVM.ds \
	DPM_Split3DVM.ds \
	DPM_Split4DVM.ds \
	DPM_Split5DVM.ds \
	CPM_CaptureSerial1M.ds \
	CPM_CaptureParallel1M.ds \
	CPM_CaptureParallel1MS.ds \
	CPM_CaptureParallel1MSOddEven.ds \
	CPM_DSPParallelRamp.ds \
	CPM_DSPSendRamp.ds \
	CPM_DSPSerial8BitAllPinsAsc.ds \
	CPM_DSPSerial8BitAllPinsDesc.ds \
	DSPSendDPMSplit.ds \
	CPM_TestJsri.ds \
	DPM_SplitSubrCapt.ds \
	CPM_PrevTSet.ds \
	CPM_DSPSendRampComp.ds \
	TestJsri2_Sub.ds \
	TestJsri2_Flag.ds \
	TestJsri2_Main.ds \
	CPM_AscRamp8BitLsb16Words.ds \
	CPM_PrevTSet.ds \
	CPM_AscRamp8BitLsb16Words.ds \
	CPM_PatternLoop.ds

LONG_PSRC := DPMO_nop_1M_fail1of8.ds \
	DPMO_nop_2M_fail1of4.ds \
	DPMO_nop_4M_fail1of4.ds \
	DPMO_rep_1M_fail3of8.ds 


GENERATED_PSRC := CPM_nop_1k_fail1of4.ds \
	CPM_nop_1k_fail1of8.ds \
	CPM_nop_1k_pass10.ds \
	CPM_nop_2k_fail1of4.ds \
	CPM_nop_2k_fail1of8.ds \
	CPM_nop_2k_pass10.ds \
	CPM_nop_3k_pass10.ds \
	CPM_nop_4k_pass10.ds \
	CPM_nop_1603_F1.ds \
	CPM_nop_2803_F1.ds \
	CPM_nop_763_F1.ds \
	CPM_DSPSendRamp.ds \
	CPM_DSPSendRampComp.ds \
	CPM_DSPSendRampCompNoInc.ds \
	CPM_DSPSendRampCompNoInc2.ds \
	CPM_DSPSendParComp.ds \
	CPM_DSPSendParCompNoInc.ds


SHORT_LINKED := DPM_SplitDSP_56ld.do \
	DPM_SplitDSP_65ld.do \
	DPM_SplitDSP_67ld.do \
	DPM_SplitDSP_76ld.do \
	TestJsri2Ld.do

SHORT_PSRC:= $(NORMAL_PSRC) $(GENERATED_PSRC)
PSRC:=$(SHORT_PSRC) $(LONG_PSRC)

SHORT_POBJ:=$(SHORT_PSRC:%.ds=%.do) $(SHORT_LINKED)

POBJ:=$(PSRC:%.ds=%.do) $(SHORT_LINKED)

ERROR_POBJ:=CPM_LCR_Error.do \
	CPM_LCR_Error_ld.do  \
	CPM_LCR_Error_ld_2.do

all:    $(POBJ)

short: $(SHORT_POBJ)

errors: $(ERROR_POBJ)

DPM_SplitDSP_56ld.do: DPM_SplitDSP_5.do DPM_SplitDSP_6.do
	$(DDLD_CMD) -o $@ DPM_SplitDSP_5.do DPM_SplitDSP_6.do

DPM_SplitDSP_65ld.do: DPM_SplitDSP_5.do DPM_SplitDSP_6.do
	$(DDLD_CMD) -o $@ DPM_SplitDSP_6.do DPM_SplitDSP_5.do

DPM_SplitDSP_67ld.do: DPM_SplitDSP_6.do DPM_SplitDSP_7.do
	$(DDLD_CMD) -o $@ DPM_SplitDSP_6.do DPM_SplitDSP_7.do

DPM_SplitDSP_76ld.do: DPM_SplitDSP_6.do DPM_SplitDSP_7.do
	$(DDLD_CMD) -o $@ DPM_SplitDSP_7.do DPM_SplitDSP_6.do

CPM_LCR_Error_ld.do : CPM_TestLoops.do CPM_TestLCR.do
	$(DDLD_CMD) -o $@ CPM_TestLoops.do CPM_TestLCR.do

CPM_LCR_Error_ld_2.do : CPM_TestLCR.do CPM_TestLoops.do
	$(DDLD_CMD) -o $@ CPM_TestLCR.do CPM_TestLoops.do

TestJsri2Ld.do: TestJsri2_Sub.do TestJsri2_Flag.do TestJsri2_Main.do
	$(DDLD_CMD) -o $@  TestJsri2_Sub.do TestJsri2_Flag.do TestJsri2_Main.do

clean:	
	rm -f $(POBJ) $(GENERATED_PSRC) $(LONG_PSRC)

DSGEN_DIR:=dsgen
DSGEN:=$(DSGEN_DIR)/dsgen.pl
DSGEN_CMD:=perl $(DSGEN_DIR)/dsgen.pl

CPM_nop_1k_fail1of4.ds: $(DSGEN_DIR)/Fail1of4.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 1024 > $@

CPM_nop_1k_fail1of8.ds: $(DSGEN_DIR)/Fail1of8.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 1024 > $@

CPM_nop_1k_pass10.ds: $(DSGEN_DIR)/Pass10.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 1024 > $@

CPM_nop_2k_fail1of4.ds: $(DSGEN_DIR)/Fail1of4.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 2048 > $@

CPM_nop_2k_fail1of8.ds: $(DSGEN_DIR)/Fail1of4.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 2048 > $@

CPM_nop_2k_pass10.ds: $(DSGEN_DIR)/Pass10.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 2048 > $@

CPM_nop_3k_pass10.ds: $(DSGEN_DIR)/Pass10.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 3072 > $@

CPM_nop_4k_pass10.ds: $(DSGEN_DIR)/Pass10.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 4088 > $@

CPM_nop_1603_F1.ds: $(DSGEN_DIR)/Pass10F1.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 1600 > $@

CPM_nop_2803_F1.ds: $(DSGEN_DIR)/Pass10F1.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 2800 > $@

CPM_nop_763_F1.ds: $(DSGEN_DIR)/Pass10F1.txt $(DSGEN)
	$(DSGEN_CMD) cpm $< 760 > $@

DPM_nop_4M_fail1of8.ds : $(DSGEN_DIR)/Fail1of8DPM.txt $(DSGEN)
	$(DSGEN_CMD) auto $< 4194432 > $@

DPM_nop_1M_fail1of8.ds : $(DSGEN_DIR)/Fail1of8DPM.txt $(DSGEN)
	$(DSGEN_CMD) auto $< 1048704 > $@

DPMO_nop_1M_fail1of8.ds: $(DSGEN_DIR)/Fail1of8DPMO.txt $(DSGEN)
	$(DSGEN_CMD) dpmo $< 1048704 > $@

DPMO_nop_2M_fail1of4.ds: $(DSGEN_DIR)/Fail1of4DPMO.txt $(DSGEN)
	$(DSGEN_CMD) dpmo $< 2097408 > $@

DPMO_nop_4M_fail1of4.ds: $(DSGEN_DIR)/Fail1of4DPMO.txt $(DSGEN)
	$(DSGEN_CMD) dpmo $< 4194432 > $@

DPMO_rep_1M_fail3of8.ds: $(DSGEN_DIR)/RepFail3of8DPMO.txt $(DSGEN)
	$(DSGEN_CMD) dpmo $< 1048704 > $@

CPM_DSPSendRamp.ds: $(DSGEN_DIR)/DSPSendRampGen
	perl $< > $@

CPM_DSPSendRampComp.ds: $(DSGEN_DIR)/DSPSendRampCompGen
	perl $< > $@

CPM_DSPSendRampCompNoInc.ds: $(DSGEN_DIR)/DSPSendRampCompNoIncGen
	perl $< > $@

CPM_DSPSendRampCompNoInc2.ds: $(DSGEN_DIR)/DSPSendRampCompNoInc2Gen
	perl $< > $@

CPM_DSPSendParComp.ds: $(DSGEN_DIR)/DSPParCompGen
	perl $< > $@

CPM_DSPSendParCompNoInc.ds: $(DSGEN_DIR)/DSPParCompNoIncGen
	perl $< > $@

# DO NOT DELETE

