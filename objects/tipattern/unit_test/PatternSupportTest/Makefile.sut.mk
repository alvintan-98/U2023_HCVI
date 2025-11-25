include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
	PatternSupportTestSUT.cpp \
	PatternDataRatioTestSUT.cpp \
	PatternAPITestSUT.cpp \
	PatCompileNegSUT.cpp \

CPPDEFS := -DENVISION_TC -DDNT -DVX6 -DFORCE -DTESTER_VALUE=FX1 -DPHASE_EXEC_LIB -DSTAGE=3

COPY_FILES := \
	unison_config \
	PatternDataRatioTestSUT.una \
	Pat_DR1111_1.uno \
	Pat_DR1111_2.uno \
	Pat_DR1122_1.uno \
	Pat_DR1122_2.uno \
	Pat_DR1122_3.uno \
	Pat_DR1122_4.uno \
	Pat_DR1122_5.uno \
	Pat_DR2211_1.uno \
	Pat_DR2288_1.uno \
	Pat_DR2288_2.uno \
	PatternAPITestSUT.una \
	Pat_SRU_01.uno \
	Pat_SRU_02.uno \
	Pat_SRU_03.uno \
	PatternAPITestSUT.err \
	CompileOutput.txt.gold \
	PatCompileNegSUT.err \
	tcPatternListErr.una

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk
