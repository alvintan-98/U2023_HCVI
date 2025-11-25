include /vobs/lc-comp/cosmos/environment/make/base.mk

# This test case permanently fails in gprof, 
# temporarily disabled this in gprof
NO_GPROF := yes

CPPINCS := \
	-I/vobs/ui/include \
	-I/vobs/ui/include/dev \
	-I/vobs/sys/include/unit_test \

#Temporary solution for 64 bit support.Discussed with Ruben Ghafadaryan.
ifeq "$(MBITS)" "-m64"
LIBPATHS += -L/vobs/release/$(ARCH_NAME)/lib64
endif

LIBS := -lui -lboost_filesystem-unison

include /vobs/lc-comp/cosmos/environment/make/sut.mk
