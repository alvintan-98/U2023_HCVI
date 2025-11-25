# This file contains features (e.g. installing some tools) which are not included in the build, 
# Note that the functionality is not tested and there may occur some problems.
# Include this file in the Makefile if there is a need of installing the tools.

.PHONY: stidrv stb

.PHONY: qttools gtktools clean_tools
.PHONY: SMIQ DutEEProm PatternMgr DdpView FxPP

# common tools
qttools: SMIQ DutEEProm PatternMgr DdpView FxPP

SMIQ:
	cd Source/CommonTools/SMIQ && qmake -o Makefile SMIQ.pro && $(MAKE)

DutEEProm:
	cd Source/CommonTools/DutEEProm && qmake -o Makefile DutEEProm.pro && $(MAKE)

PatternMgr:
	cd $(DTSRC)/PatternMgr && qmake -o Makefile PatternMgr.pro && $(MAKE) all

DdpView:
	cd $(DTSRC)/DdpView && qmake -o Makefile DdpView.pro && $(MAKE) all

FxPP:
	cd Source/FxPP && qmake -o Makefile FxPP.pro && $(MAKE) all

gtktools:
	-cd $(DTSRC)/WaveViewer/gtkwave; co_build
	cd $(DTSRC)/WaveViewer/gtkwave && $(MAKE)

clean_tools:
	cd Source/CommonTools/SMIQ && $(MAKE) clean
	cd Source/CommonTools/DutEEProm && $(MAKE) clean
	cd $(DTSRC)/PatternMgr && $(MAKE) clean
	cd $(DTSRC)/DdpView && $(MAKE) clean
	cd Source/FxPP && $(MAKE) clean	
	cd Source/DdpTools/WaveViewer/gtkwave && $(MAKE) clean
