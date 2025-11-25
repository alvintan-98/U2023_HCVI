CC62 = /vobs/compilers/6.2/SUNWspro/bin/CC
GCC = /usr/bin/g++

CC62_FLAGS = -features=no%conststrings
GCC_FLAGS  = -Wall

SRC_PRE1709 = pre1709.cpp common.cpp
SRC_FNE     = fne.cpp common.cpp
HDR         = common.h

sol_licgen: sol_licgen_pre1709 sol_licgen_fne
linux_licgen: linux_licgen_pre1709 linux_licgen_fne

sol_licgen_pre1709: $(SRC_PRE1709) $(HDR)
	$(CC62) $(CC62_FLAGS) -o $@ $(SRC_PRE1709)
sol_licgen_fne: $(SRC_FNE) $(HDR)
	$(CC62) $(CC62_FLAGS) -o $@ $(SRC_FNE)

linux_licgen_pre1709: $(SRC_PRE1709) $(HDR)
	$(GCC) $(GCC_FLAGS) -o $@ $(SRC_PRE1709)
linux_licgen_fne: $(SRC_FNE) $(HDR)
	$(GCC) $(GCC_FLAGS) -o $@ $(SRC_FNE)

clean:
	rm -rf linux_licgen_pre1709 linux_licgen_fne sol_licgen_pre1709 sol_licgen_fne SunWS_cache
