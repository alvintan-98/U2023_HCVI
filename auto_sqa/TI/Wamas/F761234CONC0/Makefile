ifeq ($(testertype),VX4)
    TESTERTYPE = VX4
else
	ifeq ($(testertype),VX500)
 		TESTERTYPE = VX500
	else
		ifeq ($(testertype),FX1)
 			TESTERTYPE = FX1
		else
  			TESTERTYPE = DNT
		endif	
    endif
endif	

all: TDLStdPatGrp TDLMarikaPatGrp TDLWandaPatGrp TDLAnalogue TDLWandaAnalogPatGrp


TDLStdPatGrp:
	$(MAKE) -f TDLStdPatGrp_CompilePats testertype=$(TESTERTYPE)

TDLMarikaPatGrp:
	$(MAKE) -f TDLMarikaPatGrp_CompilePats testertype=$(TESTERTYPE)

TDLWandaPatGrp:
	$(MAKE) -f TDLWandaPatGrp_CompilePats testertype=$(TESTERTYPE)

TDLAnalogue:
	$(MAKE) -f TDLAnalogue_CompilePats testertype=$(TESTERTYPE)

TDLWandaAnalogPatGrp:
	$(MAKE) -f TDLWandaAnalogPatGrp_CompilePats testertype=$(TESTERTYPE)

tar: all
	@tar cvfh archive.tar *.evo *.eva *.mod *.wmod Evos .testprogrc

