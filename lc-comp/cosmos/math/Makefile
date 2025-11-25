include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I$(FFTW_DIR)/include \
	-I/vobs/lc-comp/cosmos \

TARGET := ltxcmath
LIBS := $(FFTW_DIR)/lib/libfftw.a $(FFTW_DIR)/lib/librfftw.a -lCosmLib

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

