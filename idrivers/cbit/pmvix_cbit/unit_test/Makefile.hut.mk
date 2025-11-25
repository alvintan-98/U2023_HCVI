include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := vis72_cbitHUT.cpp
UTSO_SOURCES := vis72_cbitHUTLIB.cpp
COPY_FILES   := vis72_cbitHUT.qfc vis72_cbitHUT.una README.txt

CPPDEFS := -DGCC -DV3 -DC_PLUSPLUS -DDEBUG_BUILD -DPHASE_EXEC_TOOLS -DDIAMOND_LINUX

CPPINCS := \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/lc-comp/cosmos,cap,stdf/lib/include} \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/{corelib,testerbus} \
	-I/vobs/ltx_libs \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I$(ARCH_DEST)/working/i686_linux_2.6.9/Stage1/customer/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers/support_lib/include/vis72 \
	-I/vobs/idrivers/XDB/Phoenix/derived/registers \
	-I/vobs/idrivers/cbit/vis72_cbit \
	-I$(XERCES_DIR)/include \

include /vobs/lc-comp/cosmos/environment/make/hut.mk
