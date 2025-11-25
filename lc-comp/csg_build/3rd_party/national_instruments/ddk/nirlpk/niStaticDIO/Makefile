#
# niStaticDIO/Makefile
#
# $DateTime: 2006/07/18 11:10:59 $
#

#
# Root source directory
#
EXAMPLE_SOURCE_DIR := .

#
# Directory where the examples and objects are built
# 
BUILD_DIR := .

#
#  DMA Library location
#
DMA_LIBRARY_DIR :=

#
#  OS Interface location
#
OSINTERFACE_DIR := ../nimhddk_visa
OSINTERFACE_MAKEFILE := win-visa.mak

#
#  Define include directories, objects and targets
#

VPATH += \
    $(EXAMPLE_SOURCE_DIR)/ChipObjects \
    $(EXAMPLE_SOURCE_DIR)/Examples
 
CXX_INCLUDES += \
    $(INCLUDE_FLAG)$(EXAMPLE_SOURCE_DIR)/ChipObjects \
    $(INCLUDE_FLAG)$(EXAMPLE_SOURCE_DIR)/Examples

OBJECTS += \
    $(BUILD_DIR)/tstaticDIO$(OBJ_SUFFIX)

TARGETS += \
    $(BUILD_DIR)/digex1$(PRG_SUFFIX) \
    $(BUILD_DIR)/digex2$(PRG_SUFFIX) \
    $(BUILD_DIR)/digex3$(PRG_SUFFIX) \
    $(BUILD_DIR)/digex4$(PRG_SUFFIX) \
    $(BUILD_DIR)/digex5$(PRG_SUFFIX)

#
# DMA Support
#
#    include only if the dma library path is defined
#
ifneq (,$(strip $(DMA_LIBRARY_DIR)))

    #
    # add DMA library objects
    #
    include $(DMA_LIBRARY_DIR)/dma.mak

    #
    # examples that use DMA
    #
    TARGETS += 

endif

#
#  OS specific rules and variables
#
include $(OSINTERFACE_DIR)/$(OSINTERFACE_MAKEFILE)