include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := imaCuriServer

CPPINCS := \
	-I/vobs/ima/system/include/imaCuri \
	-I/vobs/lc-comp/csg_core/curi/controller/common/native \

CPPFLAGS += -pthread

LIBS := \
	-lcuri \
	-limaFileRW \
	-lpthread \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
