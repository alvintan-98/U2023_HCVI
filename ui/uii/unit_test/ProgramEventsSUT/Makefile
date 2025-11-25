include /vobs/lc-comp/cosmos/environment/make/base.mk

UT_NAME := EmulateUtlrt.ut

CPPDEFS := -DENVISION_TC -DFORCE -DPHASE_EXEC_LIB
CPPINCS := \
	-I/vobs/src/include/FX1 \
	-I/vobs/bifs \
	-I/vobs/idrivers \
	-I/vobs/idrivers/include \
	-I/vobs/methods/include \
	-I/vobs/objects/include \
	-I/vobs/sys/include \
	-I/vobs/vars/include \
	-I/vobs/diags/include \
	-I/vobs/source/include \
	-I/vobs/idrivers/include/dev \
	-I/vobs/objects/include/dev \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include/user \
	-I/vobs/bifs/include/user \
	-I/vobs/idrivers/include/user \
	-I/vobs/objects/include/user \
	-I/vobs/sys/include/user \
	-I/vobs/vars/include/user \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos/cosmlib \
	-I/vobs/lc-comp/cosmos/cap \
	-I/vobs/lc-comp/cosmos/stdf/lib/include \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \
	-I/vobs/lc-comp/core/corelib \
	-I/vobs/source/third_party/SQLiteCpp/include \
	-I/vobs/src/include \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ui \
	-I/vobs/lc-comp/csg_platform/unison/faproc \
	-I/vobs/objects \
	-I/vobs/src \
	-I/vobs/vars \
	-isystem $(BOOST_DIR)/include \
		-I/vobs/release/include \


LIBS := $(LIBS) \
	-lMP1DiagPatternParser \
	-lXpm \
	-lenv_debug \
	-lexec \
	-lexec_hw \
	-lDCVDatalog \
	-lDCVLoadboard \
	-ltpa \
	-ltpa_hw \
	-lxs_diags \
	-lxs_exec \
	-ldebug_vars -lvars \
	-lbifs \
	-lltxcmath \
	-lobjects \
	-lCosmLib \
	-lltxcstdf \
	-lidrivers \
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
	-lz \
	-loem_g \
	-lrt \
	-lltxfftw \
	-lltxrfftw \
	-lltxgpib \
	-lCoreLib \
	-lCosmLib \
	-lTesterBus \
	-lbifs \
	-lUnitTest++ \
	-lboost_unison_filesystem \
	-lObjProc \
	-lLTXsoftwareUT \
	-lstgcore_uxi \
	-lstgcore_uipc \
	-luiiRt \
	-lstgcore_comm_utils \

UNISON_CONFIG := $(wildcard *unison_config*)

DIFFARGS := -r "$(ARCH_NAME)_64" 'ARCH_NAME'

COPY_SOURCES := \

COPY_DEST := $(ARCH_NAME)_$(BUILD_BITS)

include /vobs/lc-comp/cosmos/environment/make/copy.mk

include /vobs/lc-comp/cosmos/environment/make/unittest.mk

buildtest:: $(LOCAL_DEST)/$(UNISON_CONFIG)


$(LOCAL_DEST)/$(UNISON_CONFIG): $(UNISON_CONFIG)
	$(copy-file)


