include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_SOURCES := \
	libboost_serialization-unison.so \
	libboost_serialization-unison.so.$(BOOST_VERSION) \
	libboost_program_options-unison.so \
	libboost_program_options-unison.so.$(BOOST_VERSION) \
	libboost_iostreams-unison.so \
	libboost_iostreams-unison.so.$(BOOST_VERSION) \
	libboost_system-unison.so \
	libboost_system-unison.so.$(BOOST_VERSION) \
	libboost_chrono-unison.so \
	libboost_chrono-unison.so.$(BOOST_VERSION) \
	libboost_timer-unison.so \
	libboost_timer-unison.so.$(BOOST_VERSION) \
	libboost_filesystem-unison.so \
	libboost_filesystem-unison.so.$(BOOST_VERSION) \
	libboost_thread-unison.so \
	libboost_thread-unison.so.$(BOOST_VERSION) \
	libboost_regex-unison.so \
	libboost_regex-unison.so.$(BOOST_VERSION) \
    libboost_unit_test_framework-unison.so \
    libboost_unit_test_framework-unison.so.$(BOOST_VERSION)

COPY_SRC := /vobs/release/$(ARCH_NAME)/lib
COPY_DEST := $(ARCH_DEST)/lib

include /vobs/lc-comp/cosmos/environment/make/copy.mk

/vobs/release/$(ARCH_NAME)/lib/%: $(BOOST_DIR)/lib/%
	$(copy-file-or-directory-or-link)

# The following files are actually symbolic links, so tell clearcase to not
# use configuration records for them or else it will copy them every time
# the prebuild target is run.

.NO_CONFIG_REC: \
	libboost_chrono-unison.so \
	libboost_filesystem-unison.so \
	libboost_iostreams-unison.so \
	libboost_program_options-unison.so \
	libboost_regex-unison.so \
	libboost_serialization-unison.so \
	libboost_system-unison.so \
	libboost_thread-unison.so \
	libboost_timer-unison.so \
    libboost_unit_test_framework-unison.so \

