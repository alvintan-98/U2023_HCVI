include /vobs/lc-comp/cosmos/environment/make/base.mk

MKL = /user/tools/LINUX/Development/intel-2019.5.281/mkl
CPPINCS := \
    -isystem $(BOOST_DIR)/include \
    -I$(MKL)/include \
    -I$(MKL)/include/fftw \
    -I/vobs/lc-comp/cosmos/math \
    -I/vobs/lc-comp/cosmos \

TARGET := ltxcmklmath
#LIBS := -Wl,--start-group $(MKL)/lib/intel64/libmkl_gf_ilp64.a $(MKL)/lib/intel64/libmkl_sequential.a $(MKL)/lib/intel64/libmkl_core.a -Wl,--end-group  -lm -lpthread -ldl -lgomp
LIBS := -Wl,--start-group  $(MKL)/lib/intel64/libmkl_gf_ilp64.a $(MKL)/lib/intel64/libmkl_gnu_thread.a  $(MKL)/lib/intel64/libmkl_core.a -Wl,--end-group -lm -lpthread -ldl -lgomp -lCosmLib  -lltxcmath 

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
