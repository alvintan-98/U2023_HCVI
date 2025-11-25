include /vobs/build/make/base.mk
include /vobs/build/make/paths.mk
TARGET := stgcore_uii

CPPINCS := \
	-I/vobs/ui \
	-I/vobs/release/include \


WOPTIONS += -Wall -Wextra -Wconversion

LIBS := -Wl,--no-undefined \
	-lstgcore_uipc \

include /vobs/build/make/idl.mk
include /vobs/build/make/compile.mk
include /vobs/build/make/library.mk

