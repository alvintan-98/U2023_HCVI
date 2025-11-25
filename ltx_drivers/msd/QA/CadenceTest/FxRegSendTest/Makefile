PATTERN_SRC := Patterns/Serial16BitNext.ds \
	Patterns/Serial16BitStart.ds \
	Patterns/Serial16BitCapture_P1.ds

PATTERNS := $(PATTERN_SRC:%.ds=%.do)
MODULES := CPM_Serial.mod

all: FxRegSendTest.eva $(PATTERNS) $(MODULES)

CPM_Serial.mod: Scripts/CPM_Serial.pl
	perl $<
	clearmake -C gnu -f CPM_Serial.mak all

%.do: %.ds
	DDas -fx1 -o $@ $<
