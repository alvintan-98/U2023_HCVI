include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := unison_hostid

LIBPATHS := \
	-L$(FLEXNET_CXT_DIR)/xt-c/lib \

LIBS :=  \
	-Bdynamic -ldl \
	-Wl,-Bstatic -lFlxClientXT_pic -lFlxCommonXT_pic -Wl,-Bdynamic \
	$(FLEXNET_CXT_DIR)/xt-c/lib/libFlxComm64.so.$(FLEXNET_MAJOR_VERSION) \
	$(FLEXNET_CXT_DIR)/xt-c/lib/libFlxCore64.so.$(FLEXNET_MAJOR_VERSION) \

CPPINCS := \
	-I/vobs/src \
	-I/vobs/release/include \
	-isystem $(FLEXNET_CXT_DIR)

CPPFLAGS += -fmessage-length=0 -Werror -Wall -Wextra

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk
