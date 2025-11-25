include /vobs/lc-comp/cosmos/environment/make/base.mk

REVISION := 1.0

CPPSOURCES := \
    ModDemodTest.cpp

UTSO_SOURCES := \
    ModDemodTestLib.cpp

COPY_FILES := $(wildcard *.una \
                *.uno unison_config \
                *.csv \
                *.err \
                waveforms/*.urf \
                waveforms/*.bin \
                waveforms/*.vsacap \
                waveforms/rawData/*.bin \
                waveforms/rawData/*.txt)

CPPDEFS := \
    -DEXCLUDE_DATACORE

CPPINCS := \
	-I/vobs/source/plugins/include \
	-I/vobs/source \
        -I./source_files \
        -I/vobs/source/plugins/unison_mod_demod/adriver/include \
	-I/vobs/idrivers \

LIBS := -lplugins 


.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/eut.mk
