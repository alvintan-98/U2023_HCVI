include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES := $(wildcard *EUT.cpp)

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/idrivers \
	-I/vobs/idrivers/config/phx_vi100 \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/lc-comp/{cosmos,core,cap,stdf/lib/include} \
	-I/vobs/ltx_libs \

LIBS := -lPhxInfrastruc

include /vobs/lc-comp/cosmos/environment/make/eut.mk