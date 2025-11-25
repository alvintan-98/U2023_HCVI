# This defines the ProductVersion number used inside the installer
# naming the .msi file (See also PETool.wxi and PETool.wxs).

# The buildid.pl script is used to generate the build number in the format
# C.y.doy where:
#
# C is the century portion of the date (such as the "20" in 2019) minus 19
# Example: 2019 = 20 - 19 = "1"
# Example: 2100 = 21 - 19 = "2"
#
# y is the last two digits of the year (without leading zeros) and doy is the Day Of Year
# Example: 2019 = 19
# Example: 2100 = 0
#
# doy: day of year (without leading zeros).
# Example: Jan 1 = 1
# Example: Dec 31 = 365 (or 366 in leap years)
#
# This scheme was selected because the number must be in the range of 0-65565
# So this will continue to work until Jan 1, 25600.  After that, MAJORVER will
# go beyond it's max of 255 -- but probably by then no one will be releasing this

# substitute the periods (.) with a space, then parse off each word of the version
# into MAJORVER, MINORVER and BUILDID make variables and export them

FULLBUILDID := $(subst ., ,$(shell $(VOBS)\build\Windows\Packages\buildid.pl))

MAJORVER := $(word 1, $(FULLBUILDID))
MINORVER := $(word 2, $(FULLBUILDID))
BUILDID  := $(word 3, $(FULLBUILDID))

export MAJORVER
export MINORVER
export BUILDID

