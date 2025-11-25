include /vobs/lc-comp/cosmos/environment/make/base.mk

ifndef REVISION
    REVISION := 1.0
endif

COPY_SOURCES := config.xml
COPY_DEST    := $(TARGET_DEST)/3pdi/$(ARCH_NAME)/plugins/tools/EditorExample

include /vobs/lc-comp/cosmos/environment/make/copy.mk

SRC_COPY :=  $(TARGET_DEST)/3pdi/EditorExample/tool/$(COPY_SOURCES)

prebuild:: $(SRC_COPY)

$(SRC_COPY): $(COPY_SOURCES)
	$(copy-file)
