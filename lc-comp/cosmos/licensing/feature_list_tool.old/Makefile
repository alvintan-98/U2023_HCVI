include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := licenseFeatureList

LIBPATHS := -L$(ARCH_DEST)/$(LIB)
LIBPATHS += \
	-L$(FLEXNET_CXT_DIR)/xt-c/lib \
	-L$(FMT_DIR)/$(LIB)

LIBS := \
	-ldl \
	-lstgcore_licensing_server_impl \
	-lstgcore_licensing_idl \
	-lstgcore_licensing_fxe \
	-lstgcore_uipc \
	-lcurl \
	-lboost_unison_filesystem \
	-lboost_unison_program_options \
	-lboost_unison_date_time \
	-Wl,-Bstatic -lfmt -Wl,-Bdynamic \
	-Wl,-Bstatic -lFlxClientXT_pic -lFlxCommonXT_pic -Wl,-Bdynamic \
	$(FLEXNET_CXT_DIR)/xt-c/lib/libFlxComm64.so.$(FLEXNET_MAJOR_VERSION) \
	$(FLEXNET_CXT_DIR)/xt-c/lib/libFlxCore64.so.$(FLEXNET_MAJOR_VERSION) \

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-isystem $(FMT_DIR)/include \
	-isystem $(EXPECTED_DIR)/include \
	-I/vobs/src \
	-I/vobs/release/include \

CPPFLAGS += -fmessage-length=0 -Werror -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
