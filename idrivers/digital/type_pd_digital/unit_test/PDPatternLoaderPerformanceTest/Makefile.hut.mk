include /vobs/lc-comp/cosmos/environment/make/base.mk

CPPSOURCES   := $(wildcard *HUT.cpp)
UTSO_SOURCES := $(wildcard *HUTLIB.cpp)
UNSO_SOURCES := $(wildcard *AppsLIB.cpp)
COPY_FILES := $(wildcard *.un.so *.err *.uno *.uno.gz *.una *.upf *.make *.gold *.qfc *_config)	\
				README.txt 			          	\

CPPDEFS :=

CPPINCS := \
	-I/vobs/idrivers/XDB/Phoenix/derived \
	-I/vobs/objects/include \
	-I/vobs/objects/include/user \
	-I/vobs/objects/include/dev \
	-I/vobs/ltx_mtp \
	-I/vobs/ltx_ui \
	-I/vobs/ltx_libs \
	-I/vobs/ltx_libs/include \
	-I/vobs/sys/include \
	-I/vobs/sys/include/dev \
	-I/vobs/vars/include \
	-I/vobs/vars/include/user \
	-I/vobs/vars/include/dev \
	-I/vobs/source/include \
	-I/vobs/source/include/user \
	-I/vobs/source/include/dev \
    -I/vobs/src/include \
	-I/vobs/bifs/include \
	-I/vobs/bifs/include/user \
	-I/vobs/bifs/include/dev \
	-I/vobs/diags/include/dev \
	-I/vobs/idrivers/include \
	-I/vobs/idrivers/include/user \
	-I/vobs/idrivers/include/dev \
	-I/vobs/idrivers/support_lib/include \
	-I/vobs/idrivers/support_lib/port_support \
	-I/vobs/idrivers/support_lib/gx_digital \
	-I/vobs/idrivers/support_lib/gx_digital/burst_support \
	-I/vobs/idrivers/support_lib/gx_digital/pattern \
	-I/vobs/idrivers/support_lib/gx_digital/waveform_compile \
    -I/vobs/idrivers/support_lib/pd_digital \
    -I/vobs/idrivers/support_lib/pd_digital/burst \
    -I/vobs/idrivers/support_lib/pd_digital/pattern \
    -I/vobs/idrivers/support_lib/pd_digital/waveform_compile \
    -I/vobs/idrivers/config/phx_gx1 \

LIBPATHS := \
    -Wl,-rpath='$$ORIGIN'/../../../$(LIB) \

UTSO_LIBS := -lUTLSupport -lport_support -lTesterBus -lutl_digital -lpd_digital_support

include /vobs/lc-comp/cosmos/environment/make/hut.mk

 
