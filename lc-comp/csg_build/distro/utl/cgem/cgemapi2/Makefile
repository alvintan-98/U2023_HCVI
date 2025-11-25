include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := cgem2

CPPDEFS :=

CPPINCS := \
	-I/vobs/lc-comp/csg_core/cgem/cgemapi2 \
	-I/vobs/lc-comp/csg_core/cgem/common \
	-I/vobs/lc-comp/csg_core/cgem/secsapi \
	-I/vobs/lc-comp/csg_core/cgem/hsmslib \
	-I/vobs/lc-comp/csg_core/cgem/amcl_threads \
	-I/usr/include/libxml2 \

CPPFLAGS += -Wall -pthread

LIBS := -Wl,--no-undefined -lxml2 -lhsms -lsecsapi -lamcl_threads -pthread -ldl -lrt 

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk
