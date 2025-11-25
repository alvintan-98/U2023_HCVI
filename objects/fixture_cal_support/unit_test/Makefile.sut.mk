include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := \
    FixtureCalSupportSUT.cpp

CPPINCS := \
	-I/vobs/objects/include \
	-I/vobs/objects/include/dev \
	-I/vobs/objects/include/user \
	-isystem $(BOOST_DIR)/include \



LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath=/vobs/release/$(ARCH_NAME)/$(LIB) \

LIBS := \
	-lutl_digital

COPY_FILES := $(wildcard *.gold* *SUT.err *.uno *.una *unison_config)

.NOTPARALLEL: %.ut-out.txt

include /vobs/lc-comp/cosmos/environment/make/sut.mk






