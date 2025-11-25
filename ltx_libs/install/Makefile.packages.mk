include /vobs/lc-comp/cosmos/environment/make/base.mk

COPY_DEST := $(ARCH_DEST)/service
COPY_SOURCES := \
	build_version \


include /vobs/lc-comp/cosmos/environment/make/copy.mk

#postbuild:: $(ARCH_DEST)/vendor/jre1.6.0_18

# libJdbcOdbc.so depends on a library which is no longer present in CentOS7.
# It will never work so no need to copy it over.

$(ARCH_DEST)/vendor/jre1.6.0_18:
	./jre_install $(ARCH_DEST)
	$(RM) -f $(ARCH_DEST)/vendor/jre1.6.0_18/lib/i386/libJdbcOdbc.so
