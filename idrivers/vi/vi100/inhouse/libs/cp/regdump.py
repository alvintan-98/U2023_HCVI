#!/usr/bin/python3

import os, sys, re
import itertools

#-------------------------------------------------------------------------------
from .tbus import *
from ..generic.utils import ltoa
from ..generic.registry import registry
from .params import Params
from .regfile import *


################################################################################
def isHydrant(regSection, regName):
    #hydrants = ['COEFF_CAL', 'COEFF_CAL_P', 'DBG_CHAN_SE_PREV', 'DBG_CHAN_SE_PREV_P', 'DDRDAT', 'DDRDAT_P', 'ILA_DAT', 'ILA_DAT_P', 'IO_PREV', 'IO_PREV_P', 'ITRG_CSR', 'ITRG_CSR_P', 'RSRC_MSK', 'RSRC_MSK_P', 'XADC_READ', 'XADC_READ_P' ]
    if regName.endswith('_P'):
        return True
    pointerName = regName + '_P'
    return pointerName in regSection.__dict__


################################################################################
def getResources(regSection, regName):
    resourceName = regName + '_RESOURCES'
    if resourceName in regSection.__dict__:
        return regSection.__dict__[resourceName]
    return None


################################################################################
def getLsb(regSection, regName, vRangeEndsWith='V'):
    rangeName = regName + '_VAL_RANGE'
    lsbName = regName + '_VAL_LSB'
    setRangeName = regName + '_SET_VAL_RANGE'
    setLsbName = regName + '_SET_VAL_LSB'
    lsb = None
    if lsbName in regSection.__dict__ and rangeName in regSection.__dict__:
        ranges = regSection.__dict__[rangeName]
        if type(ranges) is tuple:
            for range in ranges:
                if range.endswith(vRangeEndsWith):
                    lsb = regSection.__dict__[lsbName]
                    break
        elif regSection.__dict__[rangeName].endswith(vRangeEndsWith):
            lsb = regSection.__dict__[lsbName]

    elif setLsbName in regSection.__dict__ and setRangeName in regSection.__dict__:
        if regSection.__dict__[setRangeName].endswith(vRangeEndsWith):
            lsb = regSection.__dict__[setLsbName]

    return lsb


################################################################################
REG_ITEM_ADDR_INDEX         = 0
REG_ITEM_REG_NAME_INDEX     = 1
REG_ITEM_LSB_INDEX          = 2
REG_ITEM_SECTION_NAME_INDEX = 3

def registerList(regNames, includingHydrants=True, includingLsb=False):
    vRangeEndsWith = 'V'
    sections = registry['sections']
    regs = []
    resourceLessRegs = []
    for regName in regNames:
        for section in sections:
            if regName in section.__dict__:
                address = section.__dict__[regName]

                if not includingHydrants and isHydrant(section, regName):
                    break

                lsb = None
                if includingLsb:
                    lsb = getLsb(section, regName, vRangeEndsWith)

                resources = getResources(section, regName)
                if resources == None:
                    if not includingLsb or lsb != None:
                        resourceLessRegs.append((address, regName, lsb, section.__name__))
                    break

                if not includingLsb or lsb != None:
                    regs.append((address, regName, lsb, section.__name__))
                break

    regs.sort(key=lambda x: x[0])
    resourceLessRegs.sort(key=lambda x: x[0])
    return regs, resourceLessRegs


################################################################################
def checkPins(userPins, physicalPins, pins):
    userPinNameMap = {}
    physicalPinNameMap = {}
    checkedPins = Pins()
    for pin in pins:
        resourceName = pin.resourceName
        physicalPinNameMap[resourceName] = pin.pinName # by default
        for physicalPin in physicalPins:
            if physicalPin.resourceName == resourceName:
                physicalPinNameMap[resourceName] = physicalPin.pinName
                break
        for userPin in userPins:
            if userPin.resourceName == resourceName:
                if resourceName not in userPinNameMap:
                    userPinNameMap[resourceName] = userPin.pinName
                    try:
                        checkedPins.append(Pin((physicalPinNameMap[resourceName], resourceName), userPin.site, userPin.slot, userPin.seg, userPin.channel))
                    except:
                        pass
                break

        if not(resourceName in userPinNameMap) or userPinNameMap[resourceName] == physicalPinNameMap[resourceName]:
            userPinNameMap[resourceName] = '' # leave it blank if no ApapterBoard pin is defined

    return userPinNameMap, physicalPinNameMap, checkedPins


################################################################################
def regdump(params):
    '''regdump [-filename=file.csv]\n\nDump the content of all registers to the optionally specified file or the console if no filename is specified.\n'''
    FORMAT_VOLT = 'volt'
    filename = params['filename']
    defaults = Params()
    defaults.update(params)
    slots = defaults.slots
    sites = defaults.sites
    segs = defaults.segs
    pins = defaults.pins # default group of pins is 'alla' that is the group of all v#a pins.

    # only hex for now.
    format = 'hex'
    radix = 16

    # output to user's home directory if only filename specified (not specifying relative nor absolute path).
    exportFlag = False
    if filename is not None and len(filename) > 0:
        exportFlag = True
        if not os.path.dirname(filename):
            filename = os.path.join(os.path.expanduser('~'), filename)

    # retrieve user-defined pins (AdapterBoard defined pins) and physical pins (original pins defined in tbus.py).
    userPins = None
    physicalPins = None
    try:
        userPins = registry['groups']['.']
        physicalPins = registry['groups']['p']
    except:
        print ("Error in retrieving pins. Program exits."),
        return

    # create the map from resource name to pin name for user-defined pins and physical pins respectively.
    userPinNameMap, physicalPinNameMap, pins = checkPins(userPins, physicalPins, pins)

    lines = []
    regs, resourceLessRegs = registerList(registry['help']['reg'].keys(), includingHydrants=True, includingLsb=(format == 'volt'))

    # default is hex
    appendValueCell = lambda cells, value, lsb: cells.append('0x%8s' % ltoa(value, radix = radix)[-8:])
    if format == FORMAT_VOLT:
        if radix == 10:
            appendValueCell = lambda cells, value, lsb: cells.append('%.3fV' % (value * lsb)) if lsb != None else cells.append('%10s' % ltoa(value, radix = radix)[-10:])
        else:
            appendValueCell = lambda cells, value, lsb: cells.append('%.3fV' % (value * lsb)) if lsb != None else cells.append('0x%8s' % ltoa(value, radix = radix)[-8:])
    else:
        if radix == 10:
            appendValueCell = lambda cells, value, lsb: cells.append('%10s' % ltoa(value, radix = radix)[-10:])
        else:
            appendValueCell = lambda cells, value, lsb: cells.append('0x%8s' % ltoa(value, radix = radix)[-8:])

    # resourceless registers
    if len(resourceLessRegs) > 0:
        for slotSegTuple in list(itertools.product(slots, segs)):
            slot = slotSegTuple[0]
            seg = slotSegTuple[1]

            resourceLessPins = physicalPins.filter(slots=[slot], segs=[seg])
            if len(resourceLessPins) < 1:
                continue

            # the first pin in each segment. That is v1a for segment 1 and v17a for segment 2.
            firstPin = resourceLessPins[0]
            category = 'Registers without resources, slot, {slot}, seg, {seg}'.format(slot=slot, seg=seg)
            header = 'addr, register, value'
            if exportFlag:
                lines.append(category)
                lines.append(header)
            else:
                print(category)
                print(header)

            for regItem in resourceLessRegs:
                addr = regItem[REG_ITEM_ADDR_INDEX]
                regName = regItem[REG_ITEM_REG_NAME_INDEX]
                lsb = regItem[REG_ITEM_LSB_INDEX]

                regFile = regfile(firstPin)
                try:
                    value = regFile.peek(regName)
                    cells = []
                    cells.append('0x%s' % ltoa(addr, radix = 16)[-4:])
                    cells.append(regName)
                    appendValueCell(cells, value, lsb)
                    if exportFlag: lines.append(', '.join(cells))
                    else: print(', '.join(cells))
                except:
                    pass # do nothing

            if exportFlag: lines.append('')
            else: print('')

    # registers with resources
    for slotSegSiteTuple in list(itertools.product(slots, segs, sites)):
        slot = slotSegSiteTuple[0]
        seg = slotSegSiteTuple[1]
        site = slotSegSiteTuple[2]
        filteredPins = pins.filter(slots=[slot], segs=[seg], sites=[site])

        if len(filteredPins.pins) < 1:
            continue

        category = 'Registers with resources, site, {site}, slot, {slot}, seg, {seg}'.format(site=site, slot=slot, seg=seg)
        adapterboardDefinedPins = 'AdapterBoard Definitions,, ' + ', '.join(map(lambda x : '{0}.site{1}'.format(userPinNameMap[x.resourceName], x.site) if userPinNameMap[x.resourceName] else '', filteredPins))
        header = 'addr, register, ' + ', '.join(map(lambda x : physicalPinNameMap[x.resourceName], filteredPins))
        if exportFlag:
            lines.append(category)
            lines.append(adapterboardDefinedPins)
            lines.append(header)
        else:
            print(category)
            print(adapterboardDefinedPins)
            print(header)
    
        for regItem in regs:
            addr = regItem[REG_ITEM_ADDR_INDEX]
            regName = regItem[REG_ITEM_REG_NAME_INDEX]
            lsb = regItem[REG_ITEM_LSB_INDEX]
            cells = []
            cells.append('0x%s' % ltoa(addr, radix = 16)[-4:])
            cells.append(regName)
            for pin in filteredPins.pins:
                regFile = regfile(pin)
                value = regFile.peek(regName)
                appendValueCell(cells, value, lsb)
            if exportFlag: lines.append(', '.join(cells))
            else: print(', '.join(cells))

        if exportFlag: lines.append('')
        else: print('')            

    if exportFlag:
        with open(filename, 'w') as textFile:
            textFile.write('\n'.join(lines))


################################################################################
def __init__():
    registry['help']['commands']['regdump'] = """
    regdump [options]
        Dump the content of all registers to the optionally specified file or the console if no filename is specified.

        Options
            --filename   = The file path that the content is dumped to.
                           If a file name without path is specified, the data will be output to the filename in user's home directory.
                           If a relative file path is specified, the data will be output to the file path relative to current directory.
                           If an absolute file path is specified, the data will be output to exactly the file that user specified.

    """
    registry['commands']['regdump'] = regdump, 'Dump the content of all registers'
__init__()
################################################################################
#
