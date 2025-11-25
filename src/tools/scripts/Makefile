include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	ev_lpstat \
	evrm \
	lhostid \
	MP \
	nmf \
	querm \
	search \
	semrm \
	set_os_lock \
	smrm \

COPY_DEST := $(ARCH_DEST)/bin

include /vobs/lc-comp/cosmos/environment/make/copy.mk
include /vobs/lc-comp/cosmos/environment/make/subdirs.mk

prebuild:: $(COPY_DEST)/hwid $(INHOUSE)/bin/trbd $(INHOUSE)/bin/showUnisonProcesses $(INHOUSE)/bin/set_ut

$(COPY_DEST)/hwid: linux_hwid
	$(copy-file)

$(INHOUSE)/bin/trbd: trbd
	$(copy-file)

$(INHOUSE)/bin/showUnisonProcesses: showUnisonProcesses
	$(copy-file)

$(INHOUSE)/bin/set_ut: set_ut
	$(copy-file)
