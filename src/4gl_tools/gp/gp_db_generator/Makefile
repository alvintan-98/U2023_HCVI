include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := gp_db_generator

CPPDEFS := -D_LARGEFILE_SOURCE

CPPINCS := \
	-I./doxygen-1.7.5/qtools \
	-I./doxygen-1.7.5/addon/doxmlparser/include \
	-I/vobs/sys/include \

ifeq "$(MBITS)" "-m64"
LIBDIR_SUFFIX := 64
else
LIBDIR_SUFFIX :=
endif

LIBPATHS := \
	-L./doxygen-1.7.5/lib$(LIBDIR_SUFFIX) \
	-L./doxygen-1.7.5/addon/doxmlparser/lib$(LIBDIR_SUFFIX) \

LIBS := \
	-ldoxmlparser \
	-lqtools \
	-lpthread \

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/executable.mk

