include /vobs/lc-comp/cosmos/environment/make/base.mk
include /vobs/build/make/revisions.mk

COPY_SOURCES := $(wildcard *.*)

COPY_DEST := $(ARCH_DEST)/plugins/config/optional/PHX/fpvi/$(IDRIVERS_REVISION)/fpga

# copy files and links as files as links paths are different in vobs vs target until /revision/ is depricated
include /vobs/lc-comp/cosmos/environment/make/copy_no_links.mk
