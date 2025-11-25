include /vobs/lc-comp/cosmos/environment/make/base.mk

BOOST_LIB_NAMES := \
	serialization \
	program_options \
	iostreams \
	date_time \
	system \
	chrono \
	timer \
	filesystem \
	thread \
	regex \
	unit_test_framework \
	atomic \


BOOST_SYMLINKS := $(patsubst %,libboost_unison_%.so,$(BOOST_LIB_NAMES))
BOOST_LIBS := $(patsubst %,libboost_unison_%.so.$(BOOST_VERSION),$(BOOST_LIB_NAMES))

COPY_SOURCES := $(BOOST_LIBS)

COPY_SRC := /vobs/release/$(ARCH_NAME)/lib64/vendor
COPY_DEST := $(ARCH_DEST)/lib64/vendor

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/lib64/vendor/%: $(BOOST_DIR)/lib64/%
	$(copy-file-or-directory-or-link)

# Always copy symlinks to avoid them linking to old versions
SRC_SYMLINKS := $(patsubst %,$(BOOST_DIR)/lib64/%,$(BOOST_SYMLINKS))

copy_symlinks:
	$(RSYNC) -ldpgo $(SRC_SYMLINKS) /vobs/release/$(ARCH_NAME)/lib64/vendor/

prebuild:: copy_symlinks
