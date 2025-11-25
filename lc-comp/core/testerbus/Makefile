include /vobs/lc-comp/cosmos/environment/make/base.mk

TARGET := TesterBus

CPPINCS := \
	-isystem $(BOOST_DIR)/include \
	-I/vobs/lc-comp \
	-I/vobs/lc-comp/cosmos \
	-I/vobs/lc-comp/core \

# Skip any directories named na_xxxx by renaming to SKIPITxxxx for the wildcard search.
CPPSOURCES:= $(foreach dir,$(subst na_,SKIPIT,$(sort $(dir $(wildcard */*.cpp)))),$(wildcard $(dir)*.cpp))
CSOURCES  := $(wildcard */*.c)

LIBS := -lCoreLib -lCapWorker -lCap -lCosmLib

WOPTIONS := -Wno-parentheses -Wno-sign-compare -Wno-unused-variable

include /vobs/lc-comp/cosmos/environment/make/compile.mk
include /vobs/lc-comp/cosmos/environment/make/library.mk

prebuild::	$(ARCH_DEST)/python/TesterBus.py

$(ARCH_DEST)/python/TesterBus.py:	capconnect/TesterBus.py
	$(copy-file)

COPY_SOURCES := \
	capconnect/EventCap.h \
	capconnect/InstrumentCap.h \
	capconnect/RegisterCap.h \
	capconnect/ResourceCap.h \
	capconnect/TesterBusCap.h \
	eventbus/EventDebugClient.h \
	eventbus/EventFolder.h \
	eventbus/EventLink.h \
	eventbus/EventHandler.h \
	eventbus/EventMessage.h \
	eventbus/EventTimeMark.h \
	hwaccess/DmaDataLayout.h \
	hwaccess/HWContext.h \
	hwaccess/HwStatus.h \
	hwaccess/RegisterBus.h \
	hwaccess/Register.h \
	hwaccess/SimRegMirror.h \
	hwstate/HwDesiredState.h \
	hwstate/HwStateItem.h \
	hwstate/HwStateIter.h \
	hwstate/HwStateTable.h \
	hwstate/InstrumentStorage.h \
	instrument/InstrumentConfig.h \
	instrument/InstrumentBase.h \
	instrument/InstrumentId.h \
	instrument/InstrumentInfo.h \
	itacap/ItaContext.h \
	itacap/ItaDriver.h \
	itacap/ItaFactory.h \
	itacap/ItaCallBack.h \
	itacap/ItaBaseCapability.h \
	itacap/ItaDriverCapability.h \
	itacap/ItaFactoryCapability.h \
	manager/InstrumentTable.h \
	manager/TesterBusIf.h \
	manager/TesterItf.h \
	manager/ThreadInfo.h \
	resource/ResourceManager.h \
	resource/ResourceId.h \
	resource/ResourceItem.h \
	resource/ResourceGroup.h \
	resource/Resource.h \
	resource/ResourceIter.h \
	resource/InstrTypeRsrcIter.h \
	resource/NestedRsrcIter.h \
	resource/SlotRsrcIter.h \
	resource/SegmentRsrcIter.h \
	resource/RsrcItemIter.h \
	resource/GroupMapRsrcIter.h \
	resource/InstrItemRsrcIter.h \
	resource/SiteRsrcIter.h \
	resource/SitelessHwResource.h \
	resource/ResourceCache.h \
	resource/ResourceMemory.h \
	resource/SharedResourceItem.h \
	xdb/RegTypes.h \

COPY_DEST    := $(TARGET_DEST)/3pdi/include/testerbus

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk
