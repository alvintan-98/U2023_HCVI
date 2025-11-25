include /vobs/lc-comp/cosmos/environment/make/base.mk

$(LOCAL_DEST)/ShmooDataExampleSUT.ut $(LOCAL_DEST)/ShmooDataTestSUT.ut: LIBS += -lboost_unison_chrono -lboost_unison_timer

COPY_FILES := $(wildcard *.err *.uno *.una *.gold)

include /vobs/lc-comp/cosmos/environment/make/sut.mk
