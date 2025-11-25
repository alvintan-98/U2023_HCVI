#
# Makefile for monitor

DIR=monitor

JSRC=\
	ChannelMap.java\
	DDVectorCache.java\
	DDConnection.java\
	DDVector.java\
	VectorLabel.java\
	PatternInfo.java\
	Monitor.java\

TARGETS=\
	$(JSRC:%.java=%.class)\

all:	swt $(TARGETS)
	jar cf monitor.jar *.class
#	rm -f *.class

swt:
	cp SwtSolaris/swt.jar .
clean:
	rm -f $(TARGETS)

%.class: %.java
	javac -classpath ".:swt.jar" $<

