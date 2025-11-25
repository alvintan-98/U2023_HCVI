include /vobs/lc-comp/cosmos/environment/make/base.mk

#CPPSOURCES   := vis72_viHUT.cpp vis72_viFiHUT.cpp vis72_viSysTrigSSiteHUT.cpp
#UTSO_SOURCES := vis72_viHUTLIB.cpp vis72_viFiHUTLIB.cpp vis72_viSysTrigSSiteHUTLIB.cpp
#COPY_FILES   := vis72_viSysTrigSSiteHUT.qfc vis72_viHUT.qfc vis72_viFiHUT.qfc vis72_viHUT.una vis72_viFiHUT.una vis72_viSysTrigSSiteHUT.una Pat1.uno Pat2.uno Pat3.uno Pat4.uno README.txt vis72_viHUTLIB.err

CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS -DDEBUG_BUILD -DPHASE_EXEC_TOOLS -DDIAMOND_LINUX

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/release/3pdi/include \
	-I/vobs/release/3pdi/include/dev \
	-I/vobs/release/$(ARCH_NAME)/include \
	-I/vobs/release/$(ARCH_NAME)/unison/ltx/include \
	-I../../../support/ \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
