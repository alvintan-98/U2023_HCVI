include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := cgemCtrl

CPPDEFS := \

CPPINCS := \
	-I/vobs/lc-comp/csg_core/cgem/cgemNoGuiLib \
	-I/vobs/lc-comp/csg_core/cgem/equipLib/common \
	-I/vobs/lc-comp/csg_core/cgem/common \
	-I/vobs/lc-comp/csg_core/cgem/amcl_threads \
	-I/vobs/lc-comp/csg_core/cgem/secsapi \
	-I/vobs/lc-comp/csg_core/cgem/cgemapi2 \
	-I/usr/include/libxml2 \

CPPFLAGS += -Wall -pthread

LIBS := -Wl,--no-undefined -pthread -lxml2 -lhsms -lsecsapi -lamcl_threads -lcgem2 -ldl -lrt

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
