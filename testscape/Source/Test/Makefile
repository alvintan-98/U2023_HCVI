include /vobs/lc-comp/cosmos/environment/make/testscape_base.mk

CPPSOURCES := \
	caldump.cpp \
	set_gpib_addr.cpp \

CPPINCS := \
	-I/vobs/testscape \
	-I/vobs/testscape/Source/IDrivers \
	-I/vobs/testscape/Source/IDrivers/Inventory \
	-I/vobs/testscape/Source/Core/StepDll \
	-I/vobs/testscape/Source/Core/SolarisPort \
	-I/vobs/testscape/Source/Core/StiUtil \
	-I/vobs/testscape/Source/Core/MathLib \
	-I/vobs/testscape/Source/IDrivers/Sba \
	-I/vobs/testscape/Source/IDrivers/Rf \
	-I/vobs/testscape/Source/IDrivers/Ovi \
	-I/vobs/testscape/Source/IDrivers/Ddp \
	-I/vobs/testscape/Source/IDrivers/DynamicDigital/Include \
	-I/vobs/src \
	-I/vobs/src/include \
	-I/vobs/ltx_drivers/msd/Core/Include \
	-I/vobs/lc-comp/core/testerbus \
	-I/vobs/diags/include \
	-I/vobs/sys/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/release/include \
	-I$(GPIB_DIR) \

GENUTILDIR = /vobs/ltx_libs/genutil/linux

LIB_DDP_CORE = \
	-L/vobs/ltx_drivers/msd/lib \
	-lMsdPattern \
	-lMsdClassUtils \
	-lMsdMemUtils

LIBS := \
	$(LM_O_LIBS) \
	-lLTXapplicationUT \
	-lXpm \
	-lenv_debug \
	-lexec \
	-lexec_hw \
	-lxs_diags \
	-lxs_exec \
	-lDCVDatalog \
	-lDCVLoadboard \
	-ltpa \
	-ltpa_hw \
	-ldebug_vars -lvars \
	-lbifs \
	-lltxcmath \
	-lobjects \
	-lboost_unison_serialization \
	-lCosmLib \
	-lltxcstdf \
	-lboost_unison_iostreams \
	-lidrivers \
	-lutlResource \
	-lsys \
	-lev_com \
	-lltx_com \
	-levxa \
	-lltx_mtp \
	-lclasslib \
	-lltx_util \
	-lltx_eal_client_rpc \
	-lltx_eim_proc_client_rpc \
	-lltx_faproc_client_rpc \
	-lltx_evxio_client_rpc \
	-lltx_nicif_client_rpc \
	-lltx_notify_client_rpc \
	-lltx_led_client_rpc \
	-ltc \
	-ltc_drivers \
	-lhss \
	-ledt \
	-lbussem \
	-lltx_mtp_exec \
	-lpwrup \
	-linventory \
	-lmsdETIC_hw \
	-lMsdClassUtils \
	-lMsdMemUtils \
	-lnsl \
	-ldl \
	-lcrypt \
	-lrt \
	-lexpat \
	-lm \
	-lyxx \
	-lz \
	-lrt \
	-lltxfftw \
	-lltxrfftw \
	-lltxgpib \
	-lCoreLib \
	-lCosmLib \
	-lbifs \
	-loem$(DBG_SUFFIX) \
	-lovi$(DBG_SUFFIX) \
	-lhvvi$(DBG_SUFFIX) \
	-lhcovi$(DBG_SUFFIX) \
	-ldighsb$(DBG_SUFFIX) \
	-lltxrfftw \
	-lltxfftw \
	-lawghsb$(DBG_SUFFIX) \
	-ldsp$(DBG_SUFFIX) \
	-ldsphr$(DBG_SUFFIX) \
	-lqtmu$(DBG_SUFFIX) \
	-lqfvi$(DBG_SUFFIX) \
	-ldctm$(DBG_SUFFIX) \
	-lddp$(DBG_SUFFIX) \
	$(LIB_DDP_CORE) \
	-luiiRt \
	-lstgcore_uxi \
	-lTesterBus \
	-lInstrGeneric \
	-lCosmLib \
	-lCap \
	-lCapWorker \
	-L/vobs/ltx_drivers/hss_driver \
	-lhss \
	-ledt \
	-lltxgpib \
	-L$(GENUTILDIR) \
	-lgenutil \
	-lm \
	-lpthread \
	-lnsl \
	-ldl \
	$(LICENSING_LIBRARY_ARGS) \
	-lGpibWrapper \

LIBPATHS := \
	-L/vobs/release/$(ARCH_NAME)/$(LIB) \
	-L/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \
	-L/usr/X11R6/lib \
	-Wl,-rpath='$$ORIGIN'/../../../$(LIB) \
	-Wl,-rpath='$$ORIGIN'/../../../$(LIB)/vendor \
	-Wl,-rpath-link=$(GENUTILDIR) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB) \
	-Wl,-rpath-link=/vobs/release/$(ARCH_NAME)/$(LIB)/vendor \

HOSTTYPE=unix
OSTYPE=$(shell uname)

CPPDEFS := \
	-DSOLARIS \
	-DIDRIVERS_EXPORTS \
	-DEXCLUDE_DATACORE \
	-D${HOSTTYPE} \
	-D${OSTYPE} \

BINDIR = /vobs/testscape/Extm/extm/cx/bin

.SUFFIXES: .o .cpp
.cpp.o:
	$(PRECXX) $(CXX) $(CPPFLAGS) $(MBITS) $(CPPDEFS) $(CPPINCS) -c -o $@ $<

executable:: $(CPPSOURCES:%.cpp=$(BINDIR)/%)

$(BINDIR)/%: %.o StandAlone.o
	$(MKDIR) -p $(dir $@)
	$(LD) -o $@ $< StandAlone.o $(WOPTIONS) $(CPPINCS) $(LIBPATHS) $(LIBS) $(LDFLAGS) 

clean::	
	$(RM) -f $(CPPSOURCES:%.cpp=%.o)
	$(RM) -f $(addprefix $(BINDIR)/, $(CPPSOURCES:%.cpp=%))

