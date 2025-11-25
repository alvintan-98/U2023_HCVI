include /vobs/lc-comp/cosmos/environment/make/base.mk

# If the release number file is missing then create a temporary one so the
# build can continue, but print an error anyway so the build meister can
# notice that the file needs to be put under source control.

ifeq ($(MAKE), clearmake)

.NO_CONFIG_REC: ../release_numbers/$(PROJECT)-number
../release_numbers/$(PROJECT)-number:
	echo "U0.0.0" > $@
	echo "Error: /vobs/source/include/release_numbers/$(PROJECT)-number is missing"

endif

UnisonRelease.h:	../release_numbers/UnisonRelease.h.template ../release_numbers/$(PROJECT)-number
	sed -e "s/X.X.X/$(RELEASE)/" -e "s/YY/$(MAJOR_REVISION)/g" -e "s/ZZ/$(CORE_REVISION)/g" $< > $@

UnisonRelease.xml:	
	./make_unison_revision_xml $@ $(RELEASE) $(MAJOR_REVISION) $(CORE_REVISION)

# The .PHONY is used to ensure that the BaselineVersion: rule below is always run.
# However, this does not mean that BaselineVersion is always regenerated on every
# build, it will only be updated if the version number is changed.  That means that
# developer builds will not be recreating this file every time as it was originally
# in UNISON_TOOLS.  -brinaldo 2019-07-03

.PHONY: BaselineVersion

# When run from DoPrivateBuild, CYDOY_VERSION should already be set, but if running
# cgmake, then we need to get the c.Y.doy version from the slow view2bldate script...

BaselineVersion:
	@ echo "Checking version from view2bldate...";        \
	  if $(TEST) "$(CYDOY_VERSION)" != "";then            \
	    cydoy=$(CYDOY_VERSION);                           \
	  else                                                \
	    cydoy=`/user/tools/bld_utils/bin/view2bldate -p -n`; \
	  fi;                                                 \
	  if $(TEST) -f $@ ;then                              \
	    last=`cat $@`;                                    \
	    if $(TEST) "$$last" != "$$cydoy";then             \
	      echo "Updating $@ from $$last to $$cydoy";      \
	      echo $$cydoy > $@;                              \
	    else                                              \
	      echo "File $@ is already at $$cydoy";           \
	    fi                                                \
	  else                                                \
	    echo "Creating $@ with $$cydoy";                  \
	    echo $$cydoy > $@;                                \
	  fi;

BaselineVersion.h:	BaselineVersionHeader.pl BaselineVersion
	BaselineVersionHeader.pl "$(shell cat BaselineVersion)" > BaselineVersion.h

clean::
	$(RM) -rf BaselineVersion BaselineVersion.h

prebuild:: BaselineVersion.h UnisonRelease.h UnisonRelease.xml

COPY_SOURCES := $(wildcard *.h) UnisonRelease.h BaselineVersion.h UnisonRelease.xml
COPY_DEST    := $(ARCH_DEST)/unison/ltx/include

include /vobs/lc-comp/cosmos/environment/make/copy-header.mk

runtest:: ../release_numbers/$(PROJECT)-number
	@if $(TEST) -f $< ;then\
	  if $(TEST) "`$(CT) des -fmt '%m\n' $<`" = "view private object";then\
	    echo "Error: $< is a private file";\
	    echo "       Fix this by removing /vobs/source/include/release_numbers/$(PROJECT)-number from this view and creating a new element";\
	    exit 1;\
	  else \
	    echo "Passed: $< is not a view private file";\
	  fi \
	else\
	  echo "Error: /vobs/source/include/release_numbers/$(PROJECT)-number does not exist";\
	  exit 1;\
	fi
