include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

CPPSOURCES   := $(wildcard *EUT.cpp)
UTSO_SOURCES := $(wildcard *LIB.cpp)
COPY_FILES   := $(wildcard adapter.uno unison_config.*)
#UTSO_LIBS    := -lmp1_digital \
#                -ltype_mp_digital \

UTSO_LIBS    := -lmp_digital_support \


LIBPATHS     := -L/vobs/release/$(ARCH_NAME)/plugins/idrivers/required/digital/mp1/$(IDRIVERS_REVISION) \
                -L/vobs/release/$(ARCH_NAME)/plugins/idrivers/required/digital/type_mp/$(IDRIVERS_REVISION) \
                -L/vobs/release/$(ARCH_NAME)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \
                -Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/mp1/$(IDRIVERS_REVISION) \
                -Wl,-rpath=$(ARCH_DEST)/plugins/idrivers/required/digital/type_mp/$(IDRIVERS_REVISION) \
                -Wl,-rpath=$(ARCH_DEST)/plugins/support/mp_digital/$(IDRIVERS_REVISION) \

CPPDEFS := -DC_PLUSPLUS -DDEBUG_BUILD -DFORCE

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include \
	-I/vobs/source/{idrivers,objects,sys,vars}/include/dev \
	-I/vobs/source/{,{bifs,idrivers,objects,sys,vars}/}include/user \
	-I/vobs/lc-comp/{cosmos,core} \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/idrivers \

include /vobs/lc-comp/cosmos/environment/make/eut.mk
