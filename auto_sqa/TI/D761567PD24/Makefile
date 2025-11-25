VOB = Frapidoyawe11gs50
DESIGN_REV=C
FILES=$(shell /usr/atria/bin/cleartool ls -vob_only -short -nxname *eva)
PWD=$(shell pwd)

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


all: std analog special

std:
	$(MAKE) -f TDLStdPatGrp_CompilePats testertype=$(TESTERTYPE)

analog:
	$(MAKE) -f Analog_PatGrp_CompilePats testertype=$(TESTERTYPE)

special:
	$(MAKE) -f TDLSpecialcellsPatGrp_CompilePats testertype=$(TESTERTYPE)

tar: all
	@tar cvfh archive.tar *.evo *.eva *.mod *.wmod Evos tm .testprogrc

test:


prod:
ifeq ($(LABEL),)
	@echo "Need to specify a LABEL (ex: clearmake prod LABEL=C2)"
else
	@echo "------------------------------------------------------"
	@echo "Create LABEL $(LABEL)"
	@echo "------------------------------------------------------"
	/usr/atria/bin/cleartool mklbtype -nc $(LABEL)
	@echo
	@echo "------------------------------------------------------"
	@echo "Put LABEL $(LABEL) on all clear case component"
	@echo "------------------------------------------------------"
	/usr/atria/bin/cleartool mklabel -repl -rec $(LABEL) .
	@echo
	@echo "------------------------------------------------------"
	@echo "Production view production_$(LABEL)_$(VOB) creation"
	@echo "------------------------------------------------------"
	/db/engsw/UTIL/mkview -shared -p $(VOB) production_$(LABEL)
	@echo
	@echo "------------------------------------------------------"
	@echo "Config spec set to: element * $(LABEL) -nocheckout"
	@echo "------------------------------------------------------"
	@echo "element * tm_V8 -nocheckout" > ./cfg_spc.tmp
	@echo "element * $(LABEL) -nocheckout" >> ./cfg_spc.tmp
	/usr/atria/bin/cleartool setcs -tag production_$(LABEL)_$(VOB) ./cfg_spc.tmp
	@rm ./cfg_spc.tmp
	@echo
	@echo "------------------------------------------------------"
	@echo "Pattern compilation with clearmake"
	@echo "------------------------------------------------------"
	/usr/atria/bin/cleartool setview -exec "bsub -Ip -R 'sol8&&ltx' clearmake testertype=$(TESTERTYPE)" production_$(LABEL)_$(VOB)
	@echo
	@echo "------------------------------------------------------"
	@echo "Alias creation"
	@echo "------------------------------------------------------"
	@$(foreach FILE,$(FILES),/db/engsw/UTIL/newpgmfusion $(FILE) /cdb/$(VOB) production_$(LABEL)_$(VOB);)
	@echo
	@echo "------------------------------------------------------"
	@echo "Alias check"
	@echo "------------------------------------------------------"
	@$(foreach FILE,$(FILES),/db/engsw/UTIL/verifpgmfusion $(FILE);)
	@echo $(FILES)
endif


