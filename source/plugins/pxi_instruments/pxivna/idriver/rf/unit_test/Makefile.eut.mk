include /vobs/lc-comp/cosmos/environment/make/base.mk

#CPPSOURCES   := vis72_viEUT.cpp vis72_viFiEUT.cpp
#UTSO_SOURCES := vis72_viEUTLIB.cpp vis72_viFiEUTLIB.cpp
#COPY_FILES   := vis72_viEUT.err vis72_viEUT.uno vis72_viFiEUT.uno

CPPDEFS := -DC_PLUSPLUS=1

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/release/3pdi/include \
	-I/vobs/release/3pdi/include/dev \
	-I/vobs/release/$(ARCH_NAME)/include \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include \
	-I../../../support/ \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
