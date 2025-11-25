include /vobs/lc-comp/cosmos/environment/make/a_or_vut.mk


#------------------------------------------------------------------------------
# Extra.
#------------------------------------------------------------------------------

MAKESIBLINGS_SKIP := $(wildcard *.contrib* *.merge* *.keep* *.distrib* *~)
MAKESIBLINGS := $(filter-out $(MAKESIBLINGS_SKIP),$(wildcard Makefile*))

AUT_ACCEPT_FILES := $(COPY_FILES) $(CPPSOURCES) $(UTSO_SOURCES) $(EXTRA_FILES) $(MAKESIBLINGS)
AUT_SUBMIT_FILES := $(AUT_ACCEPT_FILES:%=SUBMITTED/%)


unAccept:
	/vobs/sys/unit_test/scripts/MakeUnAccept.csh

submitAUT:
	/vobs/sys/unit_test/scripts/MakeSubmit.csh $(AUT_SUBMIT_FILES)

SQAsubmitAUT:
	/vobs/sys/unit_test/scripts/MakeSubmit.csh -SQAmode $(AUT_SUBMIT_FILES)

acceptAUT:
	/vobs/sys/unit_test/scripts/MakeAccept.csh $(AUT_ACCEPT_FILES)

