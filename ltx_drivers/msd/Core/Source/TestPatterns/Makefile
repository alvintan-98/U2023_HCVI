
DIR=TestPatterns
include ../common.mak
LIBDIR:=../../../lib
BINDIR:=../../../bin

DC=LD_LIBRARY_PATH=/usr/lib:/usr/local/lib:$(LIBDIR):/vobs/compilers/sparc-sun-solaris2.7/gcc-3.3.2/lib $(BINDIR)/DDas
RC=LD_LIBRARY_PATH=/usr/lib:/usr/local/lib:$(LIBDIR):/vobs/compilers/sparc-sun-solaris2.7/gcc-3.3.2/lib $(BINDIR)/DDdas

DCFLAGS=-target fx1
RCFLAGS=-x

DSRC=\
	cpmo.txt\
	cpmo_dpmo.txt\
	cpmo_auto.txt\
	cpmo_dpmo_auto.txt\
	dpmo.txt\
	dpmo_cpmo.txt\
	dpmo_auto.txt\
	cpm.txt\
	cpm_dpm.txt\
	cpm_bdpm.txt\
	cpm_auto.txt\
	dpm.txt\
	dpm_cpm.txt\
	dpm_dpmo.txt\
	dpm_auto.txt\
	dpm_auto_dpmo.txt\
	dpm_auto_cpmo.txt\
	auto.txt\
	auto_cpm.txt\
	auto_dpm.txt\
	auto_dpmo.txt\
	auto_cpmo.txt\
	auto_ka.txt\
	auto_auto_dpmo.txt\
	ka.txt\

TARGETS=\
	Test\

all:	$(TARGETDIRS) $(TARGETS)

clean:	
	rm -f $(DSRC)
	rm -f *.do

veryclean:	clean

%.txt:	%.ds
	$(DC) $(DCFLAGS) $*.ds
	$(RC) $(RCFLAGS) $*.do

Test:	$(DSRC)
	@echo ""
	@echo "Starting Simple Pattern Tests"
	@./CountVectorBlocks cpmo.txt 1
	@./CountSections     cpmo.txt 1 "cpm only"
	@./CountSections     cpmo.txt 0 "dpm"
	@./CountSections     cpmo.txt 0 "auto"
	@./CountSections     cpmo.txt 0 "keep alive"
	@./CountVectorBlocks cpmo_dpmo.txt 2
	@./CountSections     cpmo_dpmo.txt 1 "cpm only"
	@./CountSections     cpmo_dpmo.txt 1 "dpm only"
	@./CountSections     cpmo_dpmo.txt 0 "auto"
	@./CountSections     cpmo_dpmo.txt 0 "keep alive"
	@./CountVectorBlocks cpmo_auto.txt 2
	@./CountSections     cpmo_auto.txt 1 "cpm only"
	@./CountSections     cpmo_auto.txt 1 "dpm only"
	@./CountSections     cpmo_auto.txt 0 "auto"
	@./CountSections     cpmo_auto.txt 0 "keep alive"
	@./CountVectorBlocks cpmo_dpmo_auto.txt 3
	@./CountSections     cpmo_dpmo_auto.txt 1 "cpm only"
	@./CountSections     cpmo_dpmo_auto.txt 2 "dpm only"
	@./CountSections     cpmo_dpmo_auto.txt 0 "auto"
	@./CountSections     cpmo_dpmo_auto.txt 0 "keep alive"
	@./CountVectorBlocks dpmo.txt 1
	@./CountSections     dpmo.txt 0 "cpm only"
	@./CountSections     dpmo.txt 1 "dpm only"
	@./CountSections     dpmo.txt 0 "auto"
	@./CountSections     dpmo.txt 0 "keep alive"
	@./CountVectorBlocks dpmo_cpmo.txt 2
	@./CountSections     dpmo_cpmo.txt 1 "cpm only"
	@./CountSections     dpmo_cpmo.txt 1 "dpm only"
	@./CountSections     dpmo_cpmo.txt 0 "auto"
	@./CountSections     dpmo_cpmo.txt 0 "keep alive"
	@./CountVectorBlocks dpmo_auto.txt 2
	@./CountSections     dpmo_auto.txt 0 "cpm only"
	@./CountSections     dpmo_auto.txt 2 "dpm only"
	@./CountSections     dpmo_auto.txt 0 "auto"
	@./CountSections     dpmo_auto.txt 0 "keep alive"
	@./CountVectorBlocks cpm.txt 1
	@./CountSections     cpm.txt 1 "cpm"
	@./CountSections     cpm.txt 0 "cpm only"
	@./CountSections     cpm.txt 0 "dpm"
	@./CountSections     cpm.txt 0 "dpm only"
	@./CountSections     cpm.txt 0 "auto"
	@./CountSections     cpm.txt 0 "keep alive"
	@./CountVectorBlocks cpm_dpm.txt 2
	@./CountSections     cpm_dpm.txt 1 "cpm"
	@./CountSections     cpm_dpm.txt 0 "cpm only"
	@./CountSections     cpm_dpm.txt 1 "dpm"
	@./CountSections     cpm_dpm.txt 0 "dpm only"
	@./CountSections     cpm_dpm.txt 0 "auto"
	@./CountSections     cpm_dpm.txt 0 "keep alive"
	@./CountVectorBlocks cpm_bdpm.txt 2
	@./CountSections     cpm_bdpm.txt 2 "cpm"
	@./CountSections     cpm_bdpm.txt 0 "cpm only"
	@./CountSections     cpm_bdpm.txt 0 "dpm"
	@./CountSections     cpm_bdpm.txt 0 "dpm only"
	@./CountSections     cpm_bdpm.txt 0 "auto"
	@./CountSections     cpm_bdpm.txt 0 "keep alive"
	@./CountVectorBlocks cpm_auto.txt 2
	@./CountSections     cpm_auto.txt 1 "cpm"
	@./CountSections     cpm_auto.txt 0 "cpm only"
	@./CountSections     cpm_auto.txt 1 "dpm"
	@./CountSections     cpm_auto.txt 0 "dpm only"
	@./CountSections     cpm_auto.txt 0 "auto"
	@./CountSections     cpm_auto.txt 0 "keep alive"
	@./CountVectorBlocks dpm.txt 1
	@./CountSections     dpm.txt 0 "cpm"
	@./CountSections     dpm.txt 0 "cpm only"
	@./CountSections     dpm.txt 1 "dpm"
	@./CountSections     dpm.txt 0 "dpm only"
	@./CountSections     dpm.txt 0 "auto"
	@./CountSections     dpm.txt 0 "keep alive"
	@./CountVectorBlocks dpm_cpm.txt 2
	@./CountSections     dpm_cpm.txt 1 "cpm"
	@./CountSections     dpm_cpm.txt 0 "cpm only"
	@./CountSections     dpm_cpm.txt 1 "dpm"
	@./CountSections     dpm_cpm.txt 0 "dpm only"
	@./CountSections     dpm_cpm.txt 0 "auto"
	@./CountSections     dpm_cpm.txt 0 "keep alive"
	@./CountVectorBlocks dpm_auto.txt 2
	@./CountSections     dpm_auto.txt 1 "cpm"
	@./CountSections     dpm_auto.txt 0 "cpm only"
	@./CountSections     dpm_auto.txt 1 "dpm"
	@./CountSections     dpm_auto.txt 0 "dpm only"
	@./CountSections     dpm_auto.txt 0 "auto"
	@./CountSections     dpm_auto.txt 0 "keep alive"
	@./CountVectorBlocks dpm_dpmo.txt 2
	@./CountSections     dpm_dpmo.txt 0 "cpm"
	@./CountSections     dpm_dpmo.txt 0 "cpm only"
	@./CountSections     dpm_dpmo.txt 2 "dpm"
	@./CountSections     dpm_dpmo.txt 0 "dpm only"
	@./CountSections     dpm_dpmo.txt 0 "auto"
	@./CountSections     dpm_dpmo.txt 0 "keep alive"
	@./CountVectorBlocks dpm_auto_dpmo.txt 3
	@./CountSections     dpm_auto_dpmo.txt 0 "cpm"
	@./CountSections     dpm_auto_dpmo.txt 0 "cpm only"
	@./CountSections     dpm_auto_dpmo.txt 3 "dpm"
	@./CountSections     dpm_auto_dpmo.txt 0 "dpm only"
	@./CountSections     dpm_auto_dpmo.txt 0 "auto"
	@./CountSections     dpm_auto_dpmo.txt 0 "keep alive"
	@./CountVectorBlocks dpm_auto_cpmo.txt 3
	@./CountSections     dpm_auto_cpmo.txt 1 "cpm"
	@./CountSections     dpm_auto_cpmo.txt 0 "cpm only"
	@./CountSections     dpm_auto_cpmo.txt 2 "dpm"
	@./CountSections     dpm_auto_cpmo.txt 0 "dpm only"
	@./CountSections     dpm_auto_cpmo.txt 0 "auto"
	@./CountSections     dpm_auto_cpmo.txt 0 "keep alive"
	@./CountVectorBlocks auto.txt 1
	@./CountSections     auto.txt 0 "cpm only"
	@./CountSections     auto.txt 1 "dpm only"
	@./CountSections     auto.txt 0 "auto"
	@./CountSections     auto.txt 0 "keep alive"
	@./CountVectorBlocks auto_cpm.txt 2
	@./CountSections     auto_cpm.txt 1 "cpm"
	@./CountSections     auto_cpm.txt 0 "cpm only"
	@./CountSections     auto_cpm.txt 1 "dpm"
	@./CountSections     auto_cpm.txt 0 "dpm only"
	@./CountSections     auto_cpm.txt 0 "auto"
	@./CountSections     auto_cpm.txt 0 "keep alive"
	@./CountVectorBlocks auto_dpm.txt 2
	@./CountSections     auto_dpm.txt 0 "cpm"
	@./CountSections     auto_dpm.txt 0 "cpm only"
	@./CountSections     auto_dpm.txt 2 "dpm"
	@./CountSections     auto_dpm.txt 0 "dpm only"
	@./CountSections     auto_dpm.txt 0 "auto"
	@./CountSections     auto_dpm.txt 0 "keep alive"
	@./CountVectorBlocks auto_cpmo.txt 2
	@./CountSections     auto_cpmo.txt 1 "cpm only"
	@./CountSections     auto_cpmo.txt 1 "dpm only"
	@./CountSections     auto_cpmo.txt 0 "auto"
	@./CountSections     auto_cpmo.txt 0 "keep alive"
	@./CountVectorBlocks auto_dpmo.txt 2
	@./CountSections     auto_dpmo.txt 0 "cpm"
	@./CountSections     auto_dpmo.txt 0 "cpm only"
	@./CountSections     auto_dpmo.txt 2 "dpm only"
	@./CountSections     auto_dpmo.txt 0 "auto"
	@./CountSections     auto_dpmo.txt 0 "keep alive"
	@./CountVectorBlocks auto_ka.txt 2
	@./CountSections     auto_ka.txt 0 "cpm only"
	@./CountSections     auto_ka.txt 1 "dpm only"
	@./CountSections     auto_ka.txt 0 "auto"
	@./CountSections     auto_ka.txt 1 "keep alive"
	@./CountVectorBlocks auto_auto_dpmo.txt 3
	@./CountSections     auto_auto_dpmo.txt 0 "cpm only"
	@./CountSections     auto_auto_dpmo.txt 3 "dpm only"
	@./CountSections     auto_auto_dpmo.txt 0 "auto"
	@./CountSections     auto_auto_dpmo.txt 0 "keep alive"
	@./CountVectorBlocks ka.txt 1
	@./CountSections     ka.txt 0 "cpm"
	@./CountSections     ka.txt 0 "cpm only"
	@./CountSections     ka.txt 0 "dpm"
	@./CountSections     ka.txt 0 "dpm only"
	@./CountSections     ka.txt 0 "auto"
	@./CountSections     ka.txt 1 "keep alive"
	@echo "Completed Simple Pattern Tests"


