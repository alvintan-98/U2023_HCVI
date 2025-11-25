include /vobs/lc-comp/cosmos/environment/make/base.mk

GEN := gen

CPPSOURCES := $(wildcard *.cpp)

CPPOBJECTS := $(CPPSOURCES:%.cpp=%.o)

CPPDEFS := \
	-DBSD_COMP \
	-DC_PLUSPLUS \
	-DENABLE_DEBUG \
	-DENVISION \
	-DFORCE \
	-DLINUX \
	-DLINUX_TARGET \
	-DNARROWPROTO \
	-DPHASE_LTX_COM \
	-DSTAND_ALONE \
	-DTRIL \
	-DUNIFIED_BUILD \
	-DXTFUNCPROTO \
	-Di686 \

CPPINCS := \
	-I. \
	-isystem $(BOOST_DIR)/include \
	-I/usr/X11R6/include \
	-I/vobs \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/ltx_libs/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_drivers \
	-I/vobs/ltx_sys \
	-I/vobs/ltx_ui \
	-I/vobs/source/include/user \
	-I/vobs/bifs \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include \
	-I/vobs/sys/include/user \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \
	-I/vobs/src/include \
	-I/vobs/src/include/DNT \
	-I/vobs/src/phase_exec_lib/4gl/object_load \
	-I/vobs/vendor/XmHTML/include \
	-I/vobs/vendor/Yacc++/Version2.4/linux/ltx/inc.lnx \
	-I/vobs/vendor/expat/include \
	-I/vobs/src/phase_ltx_com/4gl/object_load \


#------------------------------------------------------------------------------
# Local targets.
#------------------------------------------------------------------------------

prebuild:: $(GEN)

$(GEN):	$(CPPOBJECTS)
	$(PRELD) $(LD) $(LDFLAGS) $? -o $@

%.o: %.cpp
	$(PRECXX) $(CXX) $(CPPFLAGS) $(OPTIMIZATION_OPTIONS) $(CPPDEFS) $(CPPINCS) $(PCHINC) -fPIC -c -o $@ $<

clean::
	$(RM) -rf $(GEN) $(CPPOBJECTS)
