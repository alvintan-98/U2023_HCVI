GCC = /usr/bin/g++
GCC_FLAGS = -Wall

all: licconv licconv_hw

licconv: licconv.cpp
	$(GCC) $(GCC_FLAGS) -o $@ $<

licconv_hw: licconv_hw.cpp
	$(GCC) $(GCC_FLAGS) -o $@ $<

clean:
	rm -rf licconv licconv_hw
