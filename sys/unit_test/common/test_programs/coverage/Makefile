include /vobs/lc-comp/cosmos/environment/make/base.mk

APPLIBS := \
	Libraries/AppsLib/$(ARCH_NAME)/libApplib1.un.so \
	Libraries/AppsLib2/$(ARCH_NAME)/libApplib2.un.so

$(APPLIBS):
	/vobs/release/$(ARCH_NAME)/bin/MethodCompiler -f Program/TestProg_compile.una

PATTERNS := \
	Patterns/PatternBinary/Pat_10.upf \
	Patterns/PatternBinary/Pat_01.upf \
	Patterns/PatternBinary/Pat_04.upf \
	Patterns/PatternBinary/Pat_03.upf \
	Patterns/PatternBinary/VPatA_UD.upf \
	Patterns/PatternBinary/MPatA_UD.upf

$(PATTERNS):
	CUSTOMER_DIR=$(ARCH_DEST) \
	LTXHOME=$(ARCH_DEST) \
	PATH=$(ARCH_DEST)/bin:$(ARCH_DEST)/bin/$(TESTER):$(PATH) \
	/vobs/release/$(ARCH_NAME)/bin/upc -c Program/TestProg.una

buildtest:: $(APPLIBS) $(PATTERNS)
