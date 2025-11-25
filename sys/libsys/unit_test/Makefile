include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPINCS := -I/usr/include/libxml2
LIBS := -lxml2 -lboost_unison_filesystem -lstgcore_comm_utils

EXTRA_FILES := PugiXmlTest.xml


UNSO_SOURCES := ErrorTestLib.cpp PreprocessorTestLib.cpp
UNSO_CFLAGS := -I/vobs/src/include/ -I/vobs/ltx_mtp -I/vobs/sys/include/ -I/vobs/sys/include/dev -I/vobs/ltx_ui

.NOTPARALLEL: %.ut-out.txt %.un.so

include /vobs/lc-comp/cosmos/environment/make/sut.mk

# $(LOCAL_DEST)/derived/$(ARCH_NAME)/lib%.un.so: BUILD_TYPE=dbg
