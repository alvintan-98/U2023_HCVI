ifeq "$(OSTYPE)" "linux"
	include /vobs/lc-comp/cosmos/environment/make/compile.mk
else

ifeq ($(origin CPPSOURCES), undefined)
    CPPSOURCES := $(wildcard *.cpp)
endif

CPPOBJECTS := $(CPPSOURCES:%.cpp=$(ARCH_NAME)/%.obj)

IGNORED_WARNINGS := /wd4250 /wd4503 /wd4589 /wd4714

$(ARCH_NAME)/%.obj: %.cpp $(EXTRADEPS)
	if not exist $(call slash,$(dir $@)) md $(call slash,$(dir $@))
	cl.exe /c /EHsc /nologo /W4 /WX $(IGNORED_WARNINGS) /Od /Z7 /MDd $(call switch_include_opt,$(CPPINCS)) $(WIN_CPPDEFS) /Fo$@ $<

clean::
	-rmdir /q /s $(ARCH_NAME)

endif
