#!/usr/bin/python3
try:
    import matplotlib.pyplot as plt
except RuntimeError as e:
    exit("DISPLAY environment variable not set, exiting...")
from matplotlib.widgets import Button
from matplotlib.widgets import RadioButtons
from matplotlib.widgets import CheckButtons
from matplotlib.animation import FuncAnimation
from datetime import datetime
from numpy import ndarray, double, random, array
from time import sleep
import sys
from os import path, getenv, remove, listdir
from collections import deque
from csv import writer, QUOTE_MINIMAL
from threading import Thread, Lock
from socket import socket, gethostname, AF_INET, SOCK_STREAM, SOL_SOCKET, SO_REUSEADDR
from select import select
from functools import partial
import glob # to get arch dir using wildcard

# return True if we successfully added both paths, False otherwise
def appendPaths(latest_build):
    firstPathFails = True
    secondPathFails = True
    if (path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")
        firstPathFails = False
    if (path.exists(latest_build + "/../inhouse/python/PHX")):
        sys.path.append(latest_build + "/../inhouse/python/PHX")
        secondPathFails = False
    
    # success/True means we found both paths
    # fail/False means one or both of the paths wasn't found
    return firstPathFails is False and secondPathFails is False

latest_build = getenv("LATEST_BUILD")

def try_set_os():
    set_os = None
    set_os_symlink = '/ltx/../updates'
    try:
        set_os = path.realpath(set_os_symlink)
        all_subdirs = [ path.join(set_os, d) for d in listdir(set_os) ]
        latest_build = max(all_subdirs, key=path.getmtime)
        archDirectory = glob.iglob(latest_build + '/x86*').next()
        latest_build = path.join(latest_build, archDirectory)
        if appendPaths(latest_build) is False:
            raise Exception("No OS set")
    except Exception as e:
        exit("No OS or target set, exiting...")

if appendPaths(latest_build) is False:
    # no target set, let's see if an os is set and use that instead
    # try_set_os will exit the program if it doesn't succeed
    try_set_os()

del latest_build


# by this point we have the paths set, so use them
import InstrGeneric
from InstrGeneric import TesterBus
from PHX_VI100 import SEG1

try:
    myRange = xrange # python 2
except Exception as e:
    myRange = range # python 3

isSim = TesterBus.isSimMode()

class memoized(object):
       """Decorator that caches a function's return value each time it is called.
       If called later with the same arguments, the cached value is returned, and
       not re-evaluated. 
       """
       def __init__(self, func):
          self.func = func
          self.cache = {}
       def __call__(self, *args):
          try:
             return self.cache[args]
          except KeyError:
             value = self.func(*args)
             self.cache[args] = value
             return value
          except TypeError:
             # uncachable -- for instance, passing a list as an argument.
             # Better to not cache than to blow up entirely.
             return self.func(*args)
       def __repr__(self):
          """Return the function's docstring."""
          return self.func.__doc__
       def __get__(self, obj, objtype):
          """Support instance methods."""
          fn = partial(self.__call__, obj)
          fn.reset = self._reset
          return fn
       def _reset(self):
          self.cache = {}





n_rows = 10
homeDir = getenv('HOME')
port = 6640
portFileIndex = 0
MAX_PORT_FILES = 4
freePortFound = False
while portFileIndex < MAX_PORT_FILES:
    portFileName = homeDir + '/vi100Port.' + gethostname() + '.txt' + str(portFileIndex)
    if path.exists(portFileName):
        portFileIndex += 1
        port += 1
    else:
        with open(portFileName, 'w') as portFile:
            portFile.write(str(port))
            freePortFound = True
            break

if freePortFound == False:
    exit(str(MAX_PORT_FILES) + " sniffers already running, close one of the existing windows to open another one")

def cleanup():
    if path.exists(portFileName):
        remove(portFileName)

@memoized
def getAllVi100Resources():
    rsrcs = []
    try:
        rsrcs.extend(TesterBus.Resource(rsrc) for rsrc in TesterBus.Resource("VI100_16").listResourceItems() if rsrc.startswith('unNamedRsrc') is False )
        rsrcs.extend(TesterBus.Resource(rsrc) for rsrc in TesterBus.Resource("VI100_32").listResourceItems() if rsrc.startswith('unNamedRsrc') is False)
    except Exception as err:
        try:
            rsrcs.extend(TesterBus.Resource(rsrc) for rsrc in TesterBus.Resource("VI100_32").listResourceItems() if rsrc.startswith('unNamedRsrc') is False)
        except Exception as err:
            pass
    return rsrcs

allVi100Resources = getAllVi100Resources()
numVi100Resources = len(allVi100Resources)
if numVi100Resources < 1:
    cleanup()
    exit("No VI100 resources found, exiting...")


def pause():
    plt.pause(0.045)

@memoized
def getMsb(mask):
    return (mask + 1) >> 1

CONTINUOUS = 1
SINGLE = -1
HOLD = 0
class SingleShot:
    mode = CONTINUOUS
    index = 0
    hold = False
    def acquireSingle(self, _ = None):
        self.triggerSingle()

    def triggerSingle(self):
        self.mode = SINGLE
    
    def acquireMultiple(self, _ = None):
        self.triggerMultiple()

    def triggerMultiple(self):
        self.mode = CONTINUOUS

    def doHold(self, _ = None):
        self.mode = HOLD
    
    def isSingle(self):
        return self.mode == SINGLE
    
    def isHold(self):
        return self.mode == HOLD

singleShot = SingleShot()

class OutputSelect:
    def __init__(self):
        self.outputVoltage = True
        self.outputCurrent = True
        self.outputVdiff   = False
        self.iChanged = False
        self.VOLTAGE_ONLY = 0
        self.VOLTAGE_LABEL = 'Volt.'
        self.CURRENT_ONLY = 1
        self.CURRENT_LABEL = 'Curr.'
        self.BOTH = 2
        self.BOTH_LABEL = 'V + I'
        self.VDIFF_ONLY = 3
        self.VDIFF_LABEL = 'Vdiff'
        self.VDIFF_AND_I = 4
        self.VDIFF_AND_I_LABEL = 'Vdiff + I'
        self.oldOutputType = self.BOTH
        self.oldOutputTypeLabel = self.BOTH_LABEL
        self.buttonDict = {  self.VOLTAGE_LABEL : self.VOLTAGE_ONLY, self.CURRENT_LABEL : self.CURRENT_ONLY, self.BOTH_LABEL : self.BOTH, self.VDIFF_LABEL : self.VDIFF_ONLY, self.VDIFF_AND_I_LABEL : self.VDIFF_AND_I }
    def respondToButtonPress(self, label):
        outputType = self.buttonDict[label]
        if outputType == self.oldOutputType:
            return
        self.iChanged = True
        self.oldOutputType = outputType
        self.oldOutputTypeLabel = label
        if outputType == self.BOTH:
            self.outputVoltage = True
            self.outputCurrent = True
            self.outputVdiff   = False
        elif outputType == self.VOLTAGE_ONLY:
            self.outputVoltage = True
            self.outputCurrent = False
            self.outputVdiff   = False
        elif outputType == self.CURRENT_ONLY:
            self.outputVoltage = False
            self.outputCurrent = True
            self.outputVdiff   = False
        elif outputType == self.VDIFF_ONLY:
            self.outputVoltage = False
            self.outputCurrent = False
            self.outputVdiff   = True
        else: # Vdiff and I
            self.outputVoltage = False
            self.outputCurrent = True
            self.outputVdiff   = True
    def changed(self):
        tempChanged = self.iChanged
        self.iChanged = False
        return tempChanged
    
    def setChanged(self):
        self.iChanged = True

outputSelect = OutputSelect()

class CSVData:
    # datetime, voltage, current
    TIME    = 0
    VOLTAGE = 1
    CURRENT = 2
    VDIFF   = 3
    TOTAL_COLUMNS = 4 # Time, V, I, Vdiff, T, V, I, Vdiff
    
    def __init__(self, numRegisters, readingsPerLoop, rangeNumberOfRegisters, rangeNumberOfRegistersAfterFirst, allChannelNames):
        self.numRegisters = numRegisters
        self.maxlength = 8192
        self.data = None
        self.PresentIndex = 0
        self.ReadingsPerLoop = readingsPerLoop
        self.rangeNumberOfRegisters = rangeNumberOfRegisters
        self.rangeNumberOfRegistersAfterFirst = rangeNumberOfRegistersAfterFirst
        self.allChannelNames = allChannelNames
        self.channelNamesForFileOutput = self.createFileChannelName()
        self.mutex = Lock()
        self._initData()
    
    def createFileChannelName(self):
        if len(self.allChannelNames) == 0:
            return ''
        return '_'.join(self.allChannelNames)

    def _initData(self):
        if self.data is not None:
            del self.data
        self.data = deque([], maxlen=self.maxlength)
        for _ in myRange(self.maxlength):
            newRow = ['*'] * self.TOTAL_COLUMNS * self.numRegisters
            self.data.append(newRow)

    def getDateStr(self):
        timeStamp = datetime.now()
        year = str(timeStamp.year)
        month = "{:02d}".format(timeStamp.month)
        day = "{:02d}".format(timeStamp.day)
        hour = "{:02d}".format(timeStamp.hour)
        minute = "{:02d}".format(timeStamp.minute)
        seconds = "{:02d}".format(timeStamp.second)
        dateStr = year + '_' + month + '_' + day + '_' + hour + '_' + minute + '_' + seconds
        return dateStr

    def getFileName(self):
        dateStr = self.getDateStr()
        fileName = homeDir + '/vi100Data_' + dateStr + '_' + self.channelNamesForFileOutput + '.csv'
        return fileName

    def exportCSV(self, event):
        with open(self.getFileName(), 'w') as csvFile:
            endIndex = (self.PresentIndex - 1) % self.maxlength
            if endIndex < self.PresentIndex:
                startIndex = 0
            else:
                startIndex = self.PresentIndex
            csvWriter = writer(csvFile, delimiter=',', quotechar='|', quoting=QUOTE_MINIMAL)
            outputVoltage = outputSelect.outputVoltage
            outputCurrent = outputSelect.outputCurrent
            outputVdiff = outputSelect.outputVdiff
            if (outputVoltage == True) and (outputCurrent == True) and (outputVdiff == False):
                # V + I
                firstRow = ['Time']
                firstRow.append(self.allChannelNames[0] + ' V')
                firstRow.append(self.allChannelNames[0] + ' I')
                for regNum in self.rangeNumberOfRegistersAfterFirst:
                    firstRow.append(self.allChannelNames[regNum] + ' V')
                    firstRow.append(self.allChannelNames[regNum] + ' I')
                csvWriter.writerow(firstRow)
                while startIndex != endIndex:
                    row = [str(self.data[startIndex][self.TIME])]
                    for regNum in self.rangeNumberOfRegisters:
                        volCol = self.VOLTAGE + regNum * self.TOTAL_COLUMNS
                        curCol = self.CURRENT + regNum * self.TOTAL_COLUMNS
                        voltage = self.data[startIndex][volCol]
                        current = self.data[startIndex][curCol]
                        row.append(str(voltage))
                        row.append(str(current))
                    csvWriter.writerow(row)
                    startIndex = (startIndex + 1) % self.maxlength
            elif (outputVoltage == True) and (outputCurrent == False) and (outputVdiff == False):
                # V only
                firstRow = ['Time']
                firstRow.append(self.allChannelNames[0] + ' V')
                for regNum in self.rangeNumberOfRegistersAfterFirst:
                    firstRow.append(self.allChannelNames[regNum] + ' V')
                csvWriter.writerow(firstRow)
                while startIndex != endIndex:
                    line = self.data[startIndex]
                    csvLine = [line[self.TIME], line[self.VOLTAGE]]
                    for regNum in self.rangeNumberOfRegistersAfterFirst:
                        csvLine.append(line[self.VOLTAGE + regNum * self.TOTAL_COLUMNS])
                    csvWriter.writerow(csvLine)
                    startIndex = (startIndex + 1) % self.maxlength
            elif (outputCurrent == True) and (outputVoltage == False) and (outputVdiff == False):
                # I only
                firstRow = ['Time']
                firstRow.append(self.allChannelNames[0] + ' I')
                for regNum in self.rangeNumberOfRegistersAfterFirst:
                    firstRow.append(self.allChannelNames[regNum] + ' I')
                csvWriter.writerow(firstRow)
                while startIndex != endIndex:
                    line = self.data[startIndex]
                    csvLine = [line[self.TIME], line[self.CURRENT]]
                    for regNum in self.rangeNumberOfRegistersAfterFirst:
                        csvLine.append(line[self.CURRENT + regNum * self.TOTAL_COLUMNS])
                    csvWriter.writerow(csvLine)
                    startIndex = (startIndex + 1) % self.maxlength
            elif (outputVdiff == True) and (outputCurrent == False) and (outputVoltage == False):
                # Vdiff only
                firstRow = ['Time']
                firstRow.append(self.allChannelNames[0] + ' Vdiff')
                for regNum in self.rangeNumberOfRegistersAfterFirst:
                    firstRow.append(self.allChannelNames[regNum] + ' Vdiff')
                csvWriter.writerow(firstRow)
                while startIndex != endIndex:
                    line = self.data[startIndex]
                    csvLine = [line[self.TIME], line[self.VDIFF]]
                    for regNum in self.rangeNumberOfRegistersAfterFirst:
                        csvLine.append(line[self.VDIFF + regNum * self.TOTAL_COLUMNS])
                    csvWriter.writerow(csvLine)
                    startIndex = (startIndex + 1) % self.maxlength
            elif (outputVdiff == True) and (outputCurrent == True) and (outputVoltage == False):
                # Vdiff + I
                firstRow = ['Time']
                firstRowRegName = self.allChannelNames[0]
                firstRow.append(firstRowRegName + ' Vdiff')
                firstRow.append(firstRowRegName + ' I')
                for regNum in self.rangeNumberOfRegistersAfterFirst:
                    currentRowRegName = self.allChannelNames[regNum]
                    firstRow.append(currentRowRegName + ' Vdiff')
                    firstRow.append(currentRowRegName + ' I')
                csvWriter.writerow(firstRow)
                while startIndex != endIndex:
                    row = [str(self.data[startIndex][self.TIME])]
                    for regNum in self.rangeNumberOfRegisters:
                        volCol = self.VDIFF + regNum * self.TOTAL_COLUMNS
                        curCol = self.CURRENT + regNum * self.TOTAL_COLUMNS
                        vdiff = self.data[startIndex][volCol]
                        current = self.data[startIndex][curCol]
                        row.append(str(vdiff))
                        row.append(str(current))
                    csvWriter.writerow(row)
                    startIndex = (startIndex + 1) % self.maxlength
            else:
                # everything
                firstRow = ['Time']
                firstRowRegName = self.allChannelNames[0]
                firstRow.append(firstRowRegName + ' Vdiff')
                firstRow.append(firstRowRegName + ' V')
                firstRow.append(firstRowRegName + ' I')
                for regNum in self.rangeNumberOfRegistersAfterFirst:
                    currentRowRegName = self.allChannelNames[regNum]
                    firstRow.append(currentRowRegName + ' Vdiff')
                    firstRow.append(currentRowRegName + ' V')
                    firstRow.append(currentRowRegName + ' I')
                csvWriter.writerow(firstRow)
                while startIndex != endIndex:
                    row = [str(self.data[startIndex][self.TIME])]
                    for regNum in self.rangeNumberOfRegisters:
                        vdiffCol = self.VDIFF + regNum * self.TOTAL_COLUMNS
                        volCol   = self.VOLTAGE + regNum * self.TOTAL_COLUMNS
                        curCol   = self.CURRENT + regNum * self.TOTAL_COLUMNS
                        vdiff = self.data[startIndex][vdiffCol]
                        voltage = self.data[startIndex][volCol]
                        current = self.data[startIndex][curCol]
                        row.append(str(vdiff))
                        row.append(str(voltage))
                        row.append(str(current))
                    csvWriter.writerow(row)
                    startIndex = (startIndex + 1) % self.maxlength
            self.PresentIndex = 0
        pass

    def clear(self):
            self._initData()
            self.PresentIndex = 0

    def _setTimeStamp(self, reg, time):
        col = reg * self.TOTAL_COLUMNS + self.TIME
        self.data[self.PresentIndex][col] = str(time)
    
    def _setVoltage(self, reg, voltage):
        col = reg * self.TOTAL_COLUMNS + self.VOLTAGE
        self.data[self.PresentIndex][col] = str(voltage)
    
    def _setCurrent(self, reg, current):
        col = reg * self.TOTAL_COLUMNS + self.CURRENT
        self.data[self.PresentIndex][col] = str(current)

    def _setVdiff(self, reg, vdiff):
        col = reg * self.TOTAL_COLUMNS + self.VDIFF
        self.data[self.PresentIndex][col] = str(vdiff)

    def _increasePresentIndex(self):
        self.PresentIndex = (self.PresentIndex + 1) % self.maxlength
    
    def getPresentIndex(self):
        return self.PresentIndex
    
    def setPresentIndex(self, newIndex):
        if newIndex < self.maxlength and newIndex >= 0:
            self.PresentIndex = newIndex


    def setTimeVoltageCurrent(self, reg, time, voltage, current, vdiff):
        self._setTimeStamp(reg, time)
        self._setVoltage(reg, voltage)
        self._setCurrent(reg, current)
        self._setVdiff(reg, vdiff)
        self._increasePresentIndex()
    
    def incrementIndexForNextSet(self):
        self.PresentIndex = (self.PresentIndex + self.ReadingsPerLoop) % self.maxlength
    
    def getMutex(self):
        return self.mutex


def rebuildTable(context, outputSelect):
    outputVoltage = outputSelect.outputVoltage
    outputCurrent = outputSelect.outputCurrent
    outputVdiff   = outputSelect.outputVdiff
    if outputVdiff:
        voltageType = 'Vdiff'
    else:
        voltageType = 'V'
    for regIndex in context.rangeNumberOfRegisters:
        regIndexOffset = regIndex * rebuildTable.NUMBER_OF_COLUMNS
        channelName = context.allChannelNames[regIndex]
        for row in context.rangeAllSingleRows:
            if row is rebuildTable.HEADING_ROW:
                context.cells[row, rebuildTable.VOLTAGE_COLUMN + regIndexOffset].set_text_props(text=channelName + ' ' + voltageType)
                context.cells[row, rebuildTable.CURRENT_COLUMN + regIndexOffset].set_text_props(text=channelName + ' I')
            else:
                if outputVoltage == False and outputVdiff == False:
                    context.cells[row, rebuildTable.VOLTAGE_COLUMN + regIndexOffset].set_text_props(text=rebuildTable.N_A)
                if outputCurrent == False:
                    context.cells[row, rebuildTable.CURRENT_COLUMN + regIndexOffset].set_text_props(text=rebuildTable.N_A)
rebuildTable.VOLTAGE_COLUMN = 0 # or differential voltage
rebuildTable.CURRENT_COLUMN = 1
rebuildTable.HEADING_ROW = 0
rebuildTable.NUMBER_OF_COLUMNS = 2 # 2 columns per pin
rebuildTable.N_A = '-'


def rebuildPlot(context):
    createTitle(context.allChannelNames, context.numberOfRegisters, context.rangeNumberOfRegisters, context.axVoltage)

    outputVoltage = outputSelect.outputVoltage
    outputCurrent = outputSelect.outputCurrent
    outputVdiff   = outputSelect.outputVdiff
    outputAnyVoltage = outputVoltage or outputVdiff
    context.axVoltage.tick_params(labelleft=getToggle(outputAnyVoltage))
    context.axVoltage.set_ylabel(getVoltageLabel(outputVoltage, outputVdiff))
    context.axVoltage.tick_params(left=outputAnyVoltage)

    context.axVoltage.tick_params(bottom=True)

    
    context.axCurrent.tick_params(labelright=getToggle(outputCurrent))
    context.axCurrent.set_ylabel(getLabel(outputCurrent, 'Amps'))
    context.axCurrent.tick_params(right=outputCurrent)

MIN_VOLTAGE = 0.0
MAX_VOLTAGE = 1.0
MIN_CURRENT = -1e-6
MAX_CURRENT = 1.0
rand = random.randint
choice = random.choice

rangeValuesMV = [ [ [ -1.25, 1.25 ], SEG1.VIC.DIG_MV_DATA_DATA_LSB_arr[0] ],
                    [ [-2.5,  2.5 ], SEG1.VIC.DIG_MV_DATA_DATA_LSB_arr[1] ],
                    [ [ -5,     5 ], SEG1.VIC.DIG_MV_DATA_DATA_LSB_arr[2] ],
                    [ [-10,     10], SEG1.VIC.DIG_MV_DATA_DATA_LSB_arr[3] ],
                    [ [-25,     25], SEG1.VIC.DIG_MV_DATA_DATA_LSB_arr[4] ],
                    [ [-45,     50], SEG1.VIC.DIG_MV_DATA_DATA_LSB_arr[5] ],
                    [ [-45,    100], SEG1.VIC.DIG_MV_DATA_DATA_LSB_arr[6] ]
                ]
@memoized
def getVoltageRangeByFcmCsr(fcm_csr_mv):
    return rangeValuesMV[fcm_csr_mv]

rangeValuesMI = [ [ 500.0e-9, SEG1.VIC.DIG_MI_DATA_DATA_LSB_arr[0] ],
                  [   5.0e-6, SEG1.VIC.DIG_MI_DATA_DATA_LSB_arr[1] ],
                  [  50.0e-6, SEG1.VIC.DIG_MI_DATA_DATA_LSB_arr[2] ],
                  [ 500.0e-6, SEG1.VIC.DIG_MI_DATA_DATA_LSB_arr[3] ],
                  [   5.0e-3, SEG1.VIC.DIG_MI_DATA_DATA_LSB_arr[4] ],
                  [  50.0e-3, SEG1.VIC.DIG_MI_DATA_DATA_LSB_arr[5] ],
                  [ 500.0e-3, SEG1.VIC.DIG_MI_DATA_DATA_LSB_arr[6] ]
                ]
@memoized
def getCurrentRangeByFcmCsr(fcm_csr_mi):
    return rangeValuesMI[fcm_csr_mi]

rangeValuesVdiff = [ [  0, 3 ],
                     [ -3, 3 ],
                     [ -6, 6 ]
                   ]

@memoized
def getDiffVoltageLsb(difference):
    return difference / (diff_voltage_mask >> diff_voltage_offset)

@memoized
def getDiffVRangeByFcmCsr(fcm_csr_mvd):
    minDiffV, maxDiffV = rangeValuesVdiff[fcm_csr_mvd]
    difference = maxDiffV - minDiffV
    lsb = getDiffVoltageLsb(difference)
    return minDiffV, maxDiffV, lsb



def initialize(min, max):
    return rand(min, max)

class Init:
    RANGE_SIZE = 20
    XRANGE_RANGE_SIZE = myRange(RANGE_SIZE)
    def __init__(self, minVar, maxVar, minRange, maxRange):
        self.min = min(minVar, maxVar)
        self.max = max(minVar, maxVar)
        self.minRange = min(minRange, maxRange)
        self.maxRange = max(minRange, maxRange)
    
    def getRandom(self):
        return rand(self.min, self.max)
    
    def getRandomInRange(self):
        return rand(self.minRange, self.maxRange)

    def getRandomList(self):
        return [ self.getRandomInRange() for _ in Init.XRANGE_RANGE_SIZE ]

    def __call__(self):
        return self.getRandom(), self.getRandomList()

class VoltageInit(Init):
    pass

class VdiffInit(Init):
    pass

class CurrentInit(Init):
    pass

def getMaxForTwosComp(mask, shift):
    max_int = mask >> shift
    max_int &= ~( (mask + 1) >> 1)
    return max_int

class GetSimOrRealValue(object):

    def __init__(s, isSim, mask, shift, initHelperClass):
        if isSim:
            s.MAX_INT = getMaxForTwosComp(mask, shift)
            s.INIT_MIN = s.MAX_INT >> (s.MAX_INT // 10)
            s.INIT_MAX = s.MAX_INT*3//4
            s.initialize = initHelperClass(s.INIT_MIN, s.INIT_MAX, s.MAX_INT//8192, s.MAX_INT//8)
            s.NEXT_SIM, s.RANGE = s.initialize()
            s.get = s.getSim
        else:
            s.MASK = mask
            s.SHIFT = shift
            s.get = s.getReal

    def __call__(s, _):
        return s.get(_)

    def nextSim(s, addend):
        oneSideOfRange = s.NEXT_SIM - addend
        otherSideOfRange = s.NEXT_SIM + addend
        nextRanges = sorted([ oneSideOfRange, otherSideOfRange ])
        newValue = rand(nextRanges[0], nextRanges[1])

        if newValue >= s.INIT_MAX:
            s.NEXT_SIM, s.RANGE = s.initialize()
        elif newValue <= s.INIT_MIN:
            s.NEXT_SIM, s.RANGE = s.initialize()
        else:
            s.NEXT_SIM = newValue
        
        return s.NEXT_SIM


    def getSim(s, _):
        addend = choice(s.RANGE)
        return s.nextSim(addend)

    @memoized
    def getReal(s, adc_data):
        return (int(adc_data) & s.MASK) >> s.SHIFT

voltage_mask = SEG1.VIC.VI_ADC_DATA_VDATA
voltage_offset = SEG1.VIC.VI_ADC_DATA_VDATA_OFFSET
voltage_mask_shifted = voltage_mask >> voltage_offset
voltage_msb = getMsb(voltage_mask_shifted)
diff_voltage_mask = SEG1.VIC.DBG_MVD_DATA_DATA
diff_voltage_msb = getMsb(diff_voltage_mask)
diff_voltage_offset = SEG1.VIC.DBG_MVD_DATA_DATA_OFFSET

current_mask = SEG1.VIC.VI_ADC_DATA_IDATA
current_msb = getMsb(current_mask)
current_offset = SEG1.VIC.VI_ADC_DATA_IDATA_OFFSET

class GetSimOrRealVoltageValue(GetSimOrRealValue):
    def __init__(s, isSim):
        super(GetSimOrRealVoltageValue, s).__init__(isSim, mask=voltage_mask, shift=voltage_offset, initHelperClass=VoltageInit)
    @memoized
    def getReal(s, adc_data):
        return (-1*int(adc_data) & s.MASK) >> s.SHIFT

class GetSimOrRealVdiffValue(GetSimOrRealValue):
    def __init__(s, isSim):
        super(GetSimOrRealVdiffValue, s).__init__(isSim, mask=diff_voltage_mask, shift=diff_voltage_offset, initHelperClass=VdiffInit)

class GetSimOrRealCurrentValue(GetSimOrRealValue):
    def __init__(s, isSim):
        super(GetSimOrRealCurrentValue, s).__init__(isSim, mask=current_mask, shift=current_offset, initHelperClass=CurrentInit)

getVoltageHelper = GetSimOrRealVoltageValue(isSim)
getVdiffHelper   = GetSimOrRealVdiffValue(isSim)


def getVoltage(vi_adc_data, voltageLsb):
    vdata = getVoltageHelper(vi_adc_data)
    if (vdata & voltage_msb):
        vdata = ((~vdata & voltage_mask_shifted)+1) * voltageLsb * (-1)
    else:
        vdata = (vdata & voltage_mask_shifted) * voltageLsb
    return vdata


def getDiffVoltage(vdiffLsb):
    mvd = getVdiffHelper(vdiffLsb)
    if (mvd & diff_voltage_msb):
        mvd = ((~mvd & diff_voltage_mask)+1) * vdiffLsb * (-1)
    else:
        mvd = (mvd & diff_voltage_mask) * vdiffLsb
    return mvd

getCurrentHelper = GetSimOrRealCurrentValue(isSim)
def getCurrent(vi_adc_data, currentLsb):
    idata = getCurrentHelper(vi_adc_data)
    if (idata & current_msb):
        idata = ((~idata & current_mask)+1) * currentLsb * (-1)
    else:
        idata = (idata & current_mask) * currentLsb
    return idata


def convertVoltageMin(unconvertedMinVoltage):
    return unconvertedMinVoltage


class AllRangesDecoded(object):
    @memoized
    def __init__(self, fcm_csr):
        currentRange = (fcm_csr & SEG1.VIC.FCM_CSR_IRNG) >> SEG1.VIC.FCM_CSR_IRNG_OFFSET
        self.currentRange = getCurrentRangeByFcmCsr(currentRange)

        voltageRange = (fcm_csr & SEG1.VIC.FCM_CSR_MV_RNG) >> SEG1.VIC.FCM_CSR_MV_RNG_OFFSET
        self.voltageRange = getVoltageRangeByFcmCsr(voltageRange)

        diffVoltageRange = (fcm_csr & SEG1.VIC.FCM_CSR_MVD_RNG) >> SEG1.VIC.FCM_CSR_MVD_RNG_OFFSET
        self.diffVoltageRange = getDiffVRangeByFcmCsr(diffVoltageRange)

    def getMinVoltage(self):
        return self.voltageRange[0][0]
    
    def getMaxVoltage(self):
        return self.voltageRange[0][1]

    def getVoltageLsb(self):
        return self.voltageRange[1]

    def getMaxCurrent(self):
        return self.currentRange[0]

    def getCurrentLsb(self):
        return self.currentRange[1]

    def getMinDiffVoltage(self):
        return self.diffVoltageRange[0]
    
    def getMaxDiffVoltage(self):
        return self.diffVoltageRange[1]
    
    def getDiffVoltageLsb(self):
        return self.diffVoltageRange[2]


def getMinMaxVoltageCurrent(reg):
    fcm_csr = reg.read(SEG1.VIC.FCM_CSR)
    ranges = AllRangesDecoded(fcm_csr)
    return ranges

# this is to prevent clipping at the top and bottom of the range on the plot
@memoized
def adjustMinMaxVoltage(unadjustedMinVoltage, unadjustedMaxVoltage):
    adjustedMaxVoltage = 1.05*unadjustedMaxVoltage

    if unadjustedMinVoltage < 0:
        adjustedMinVoltage = 1.05*unadjustedMinVoltage
    else:
        adjustedMinVoltage = 0.95*unadjustedMinVoltage

    return adjustedMinVoltage, adjustedMaxVoltage


@memoized
def adjustMaxCurrent(unadjustedMaxCurrent):
    adjustedMaxCurrent = 1.05*unadjustedMaxCurrent

    return adjustedMaxCurrent

@memoized
def adjustMinMaxDiffVoltage(unadjustedMinDiffVolt, unadjustedMaxDiffVolt):
    adjustedMaxDiffVolt = 1.05*unadjustedMaxDiffVolt

    if unadjustedMinDiffVolt < 0:
        adjustedMinDiffVolt = 1.05*unadjustedMinDiffVolt
    else:
        adjustedMinDiffVolt = 0.95*unadjustedMinDiffVolt

    return adjustedMinDiffVolt, adjustedMaxDiffVolt

@memoized
def getToggle(enable):
    if enable:
        return getToggle.ON
    else:
        return getToggle.OFF
getToggle.OFF = 'off'
getToggle.ON = 'on'

@memoized
def getLabel(enable, type):
    if enable:
        return type
    return ''

@memoized
def getVoltageLabel(outputVoltage, outputVdiff):
    if outputVoltage:
        return getLabel(True, 'Voltage')
    elif outputVdiff:
        return getLabel(True, 'Diff. Voltage')
    return ''

PLOT = 0
TABLE = 1
BOTH = 2
NONE = 3

def respondToCheckButtonPressWrapped(label, context):
    respondToCheckButtonPress(respondToCheckButtonPressWrapped.plotTypes.index(label), None, context)
respondToCheckButtonPressWrapped.plotTypes = [ 'Plot', 'Table']


#                                  [ left, bottom, width, height ]
plotCoordinatesWithPlotAndTable  = [  0.1,  0.125,   0.8,  0.475 ]
tableCoordinatesWithPlotAndTable = [  0.1,  0.625,   0.8,    0.4 ]
tableOnlyCoordinates             = [  0.1,   0.01,   0.8,    1.1 ]
plotOnlyCoordinates              = [  0.1,  0.125,   0.8,   0.78 ]
def respondToCheckButtonPress(whatChanged, force, context):
    if force is None:
        context.plotTables[whatChanged].set_visible(not context.plotTables[whatChanged].get_visible())

        showPlot = context.plotTables[PLOT].get_visible()
        context.axCurrent.set_visible(showPlot)

        showTable = context.plotTables[TABLE].get_visible()

        if showPlot and not showTable:
            newWhatToShow = PLOT
        elif not showPlot and showTable:
            newWhatToShow = TABLE
        elif showPlot and showTable:
            newWhatToShow = BOTH
        else:
            newWhatToShow = NONE
    elif force is True:
        if whatChanged is BOTH:
            showPlot = True
            showTable = True
            context.plotTables[PLOT].set_visible(True)
            context.plotTables[TABLE].set_visible(True)
            context.axCurrent.set_visible(True)
            newWhatToShow = BOTH
        elif whatChanged is PLOT:
            showPlot = True
            showTable = False
            context.plotTables[PLOT].set_visible(True)
            context.plotTables[TABLE].set_visible(False)
            context.axCurrent.set_visible(True)
            newWhatToShow = PLOT
        else: # TABLE
            showPlot = False
            showTable = True
            context.plotTables[PLOT].set_visible(False)
            context.plotTables[TABLE].set_visible(True)
            context.axCurrent.set_visible(False)
            newWhatToShow = TABLE
    else: # shouldn't get here, let's hide everything
        showPlot = False
        showTable = False
        context.plotTables[PLOT].set_visible(False)
        context.plotTables[TABLE].set_visible(False)
        context.axCurrent.set_visible(False)
        newWhatToShow = NONE

    context.tableIsVisible = showTable
    context.plotIsVisible = showPlot

    if context.oldWhatToShow != newWhatToShow:
        outputSelect.setChanged() # triggers a redraw in animate()
        context.oldWhatToShow = newWhatToShow
        if showPlot and not showTable:
            context.axVoltage.set_position(plotOnlyCoordinates)
            context.axVoltage.set_visible(True)
            context.axCurrent.set_position(plotOnlyCoordinates)
            context.axCurrent.set_visible(True)
            context.axTable.set_visible(False)
        elif not showPlot and showTable:
            context.axVoltage.set_visible(False)
            context.axCurrent.set_visible(False)
            context.axTable.set_position(tableOnlyCoordinates)
            context.axTable.set_visible(True)
        elif showPlot and showTable:
            context.axVoltage.set_visible(False)
            context.axCurrent.set_visible(False)
            context.axTable.set_visible(False)
            context.axVoltage.set_position(plotCoordinatesWithPlotAndTable)
            context.axCurrent.set_position(plotCoordinatesWithPlotAndTable)
            context.axTable.set_position(tableCoordinatesWithPlotAndTable)
            context.axVoltage.set_visible(True)
            context.axCurrent.set_visible(True)
            context.axTable.set_visible(True)
        else: # hide both but set them back to the dual-view defaults
            context.axVoltage.set_position(plotCoordinatesWithPlotAndTable)
            context.axCurrent.set_position(plotCoordinatesWithPlotAndTable)
            context.axTable.set_position(tableCoordinatesWithPlotAndTable)

TITLE_HEIGHT =1.07
def createTitle(allChannelNames, numberOfRegisters, rangeNumberOfRegisters, axVoltage):
    offset = 1.0/(numberOfRegisters + 1)
    sizePerChannel = offset
    
    for registerIndex in rangeNumberOfRegisters:
        axVoltage.text(offset, TITLE_HEIGHT, allChannelNames[registerIndex], ha="center", va="bottom", size="medium", color=colors[registerIndex], transform=axVoltage.transAxes)
        offset += sizePerChannel



def regLoop(context, csvDataIndex, regIndex, dataVoltagePresentRegister, dataCurrentPresentRegister, timeStampsPresentRegister, showPlot, showTable, isHold):
    regIndexOffset = rebuildTable.NUMBER_OF_COLUMNS * regIndex
    vi_adc_data = 0
    voltage = 0.0
    current = 0.0
    cellRow = 0

    ranges = getMinMaxVoltageCurrent(context.reg)
    minVoltage = ranges.getMinVoltage()
    maxVoltage = ranges.getMaxVoltage()
    voltageLsb = ranges.getVoltageLsb()
    maxCurrent = ranges.getMaxCurrent()
    currentLsb = ranges.getCurrentLsb()
    minDiffVolt = ranges.getMinDiffVoltage()
    maxDiffVolt = ranges.getMaxDiffVoltage()
    diffVoltLsb = ranges.getDiffVoltageLsb()

    outputVoltage = outputSelect.outputVoltage
    outputCurrent = outputSelect.outputCurrent
    outputVdiff = outputSelect.outputVdiff
    outputAnyVoltage = outputVoltage or outputVdiff
    if outputVoltage and ((minVoltage, maxVoltage) != (context.oldMinVoltage, context.oldMaxVoltage)):
        adjustedMinVoltage, adjustedMaxVoltage = adjustMinMaxVoltage(minVoltage, maxVoltage)
        context.axVoltage.set_ylim(adjustedMinVoltage, adjustedMaxVoltage)
        context.oldMinVoltage = minVoltage
        context.oldMaxVoltage = maxVoltage

    if outputCurrent and (maxCurrent != context.oldMaxCurrent):
        adjustedMaxCurrent = adjustMaxCurrent(maxCurrent)
        context.axCurrent.set_ylim(-1.0 * adjustedMaxCurrent, adjustedMaxCurrent)
        context.oldMaxCurrent = maxCurrent

    if outputVdiff and ((minDiffVolt, maxDiffVolt) != (context.oldMinDiffVolt, context.oldMaxDiffVolt)):
        adjustedMinDiffVolt, adjustedMaxDiffVolt = adjustMinMaxDiffVoltage(minDiffVolt, maxDiffVolt)
        context.axVoltage.set_ylim(adjustedMinDiffVolt, adjustedMaxDiffVolt)
        context.oldMinVoltage = minDiffVolt
        context.oldMaxVoltage = maxDiffVolt

    for rowIndex in context.rangeQuadRows:
        timeStampsPresentRegister[rowIndex] = str(datetime.now())
        vi_adc_data = context.reg.read(SEG1.VIC.VI_ADC_DATA)
        voltage = getVoltage(vi_adc_data, voltageLsb)
        vdiff = getDiffVoltage(diffVoltLsb)
        current = getCurrent(vi_adc_data, currentLsb)
        dataVoltagePresentRegister[rowIndex] = voltage if outputVoltage else vdiff
        dataCurrentPresentRegister[rowIndex] = current
        
        context.csvData.setTimeVoltageCurrent(regIndex, timeStampsPresentRegister[rowIndex], voltage, current, vdiff)

        if rowIndex in context.rangeNumberOfRows:
            cellRow = (rowIndex + 1) % context.allSingleRows # + 1 to account for heading row                    
            if showTable:
                if outputSelect.outputVoltage:
                    context.cells[cellRow, rebuildTable.VOLTAGE_COLUMN + regIndexOffset].get_text().set_text('%.4f' % voltage)
                elif outputSelect.outputVdiff:
                    context.cells[cellRow, rebuildTable.VOLTAGE_COLUMN + regIndexOffset].get_text().set_text('%.4f' % vdiff)
                else:
                    context.cells[cellRow, rebuildTable.VOLTAGE_COLUMN + regIndexOffset].get_text().set_text(rebuildTable.N_A)
                if outputSelect.outputCurrent:
                    context.cells[cellRow, rebuildTable.CURRENT_COLUMN + regIndexOffset].get_text().set_text('%.4e' % current)
                else:
                    context.cells[cellRow, rebuildTable.CURRENT_COLUMN + regIndexOffset].get_text().set_text(rebuildTable.N_A)
            elif not isHold:
                context.cells[cellRow, rebuildTable.VOLTAGE_COLUMN + regIndexOffset].get_text().set_text(rebuildTable.N_A)
                context.cells[cellRow, rebuildTable.CURRENT_COLUMN + regIndexOffset].get_text().set_text(rebuildTable.N_A)

    context.csvData.setPresentIndex(csvDataIndex)
    if showPlot:
        context.voltageLines[regIndex].set_ydata(dataVoltagePresentRegister)
        context.voltageLines[regIndex].set_visible(outputAnyVoltage)
        

        context.currentLines[regIndex].set_ydata(dataCurrentPresentRegister)
        context.currentLines[regIndex].set_visible(outputCurrent)




def activeLoop(context):
    with context.csvData.getMutex():
        csvDataIndex = context.csvData.getPresentIndex()
        isHold = singleShot.isHold()
        showPlot = context.plotIsVisible and not isHold
        showTable = context.tableIsVisible and not isHold
        for regIndex in context.rangeNumberOfRegisters:
            dataVoltagePresentRegister = context.dataVoltage[regIndex]
            dataCurrentPresentRegister = context.dataCurrent[regIndex]
            timeStampsPresentRegister = context.timeStamps[regIndex]
            context.reg = context.regs[regIndex]
            regLoop(context, csvDataIndex, regIndex, dataVoltagePresentRegister, dataCurrentPresentRegister, timeStampsPresentRegister, showPlot, showTable, isHold)

        context.csvData.incrementIndexForNextSet()

class ButtonClickProcessor(object):
    clickedColor = 'teal'
    unclickedColor = 'grey'
    def __init__(self, axes, label, callback, arg):
        self.button = Button(axes, label)
        self.button.on_clicked(self.process)
        self.initColors()
        self.callback = callback
        self.arg = arg

    def initColors(self, click = False):
        BCP = ButtonClickProcessor
        newColor = BCP.unclickedColor if click is False else BCP.clickedColor
        self.button.ax.set_axis_bgcolor(newColor)
        self.button.color = newColor
        self.button.hovercolor = newColor

    def process(self, event):
        self.click()
        self.callback(self.arg)
        self.unclick()
    
    def click(self):
        self.initColors(True)
    
    def unclick(self):
        self.button.ax.figure.canvas.draw_idle()
        pause()
        self.initColors()

class RadioButtonClickProcessor(object):
    unclickedColor = 'white'
    clickedColor = 'teal'
    def __init__(self, axes, labels, callback, default):
        self.buttons = RadioButtons(axes, labels, default)
        self.buttons.on_clicked(self.process)
        self.callback = callback

    def initColors(self, click = False):
        RBCP = RadioButtonClickProcessor
        newColor = RBCP.unclickedColor if click is False else RBCP.clickedColor
        self.buttons.ax.set_axis_bgcolor(newColor)
        self.buttons.color = newColor
        self.buttons.hovercolor = newColor


    def process(self, label):
        self.click()
        self.callback(label)
        self.unclick()
    
    def click(self):
        self.initColors(click=True)
    
    def unclick(self):
        self.buttons.ax.figure.canvas.draw_idle()
        pause()
        self.initColors(click=False)

class CheckButtonsClickProcessor(object):
    unclickedColor = 'white'
    clickedColor = 'teal'
    def __init__(self, axes, labels, callback, context, default):
        self.buttons = CheckButtons(axes, labels, default)
        self.buttons.on_clicked(self.process)
        self.callback = callback
        self.context = context

    def initColors(self, click = False):
        CBCP = CheckButtonsClickProcessor
        newColor = CBCP.unclickedColor if click is False else CBCP.clickedColor
        self.buttons.ax.set_axis_bgcolor(newColor)
        self.buttons.color = newColor
        self.buttons.hovercolor = newColor

    def process(self, event):
        self.click()
        self.callback(event, self.context)
        self.unclick()
    
    def click(self):
        self.initColors(click=True)
    
    def unclick(self):
        self.buttons.ax.figure.canvas.draw_idle()
        pause()
        self.initColors(click=False)

def initButtons(axSingleShot, axMultiShot, axCSVExport, axHoldButton, axOutputSelect, axCheckButtons, csvData, plotTables, axVoltage, axCurrent, axTable, tableIsVisible, plotIsVisible, canvas, context):
    bsingle = ButtonClickProcessor(axSingleShot, 'Single', singleShot.acquireSingle, None)

    bmultiShot = ButtonClickProcessor(axMultiShot, 'Multi', singleShot.acquireMultiple, None)

    bexportCsv = ButtonClickProcessor(axCSVExport, 'EXCEL', csvData.exportCSV, None)

    bholdButton = ButtonClickProcessor(axHoldButton, 'Hold', singleShot.doHold, None)

    radioButtonOutputSelect = RadioButtonClickProcessor(axOutputSelect, ['Volt.', 'Curr.', 'V + I', 'Vdiff', 'Vdiff + I'], outputSelect.respondToButtonPress, 2)

    checkButtons = CheckButtonsClickProcessor(axCheckButtons, respondToCheckButtonPressWrapped.plotTypes, respondToCheckButtonPressWrapped, context, [True, True])

    return bsingle, bmultiShot, bexportCsv, bholdButton, radioButtonOutputSelect, checkButtons

def initArrays(numberOfRegisters, quadRows):
    dataVoltage = ndarray(shape=(numberOfRegisters, quadRows), dtype=double)
    dataCurrent = ndarray(shape=(numberOfRegisters, quadRows), dtype=double)

    timeStampLengthStr = 'S' + str(len(str(datetime.now())))
    timeStamps = ndarray(shape=(numberOfRegisters, quadRows), dtype=timeStampLengthStr)

    return dataVoltage, dataCurrent, timeStamps

def initRanges(numberOfRegisters, n_rows, quadRows, allSingleRows):
    rangeNumberOfRegisters = myRange(numberOfRegisters)
    rangeNumberOfRegistersAfterFirst = myRange(1, numberOfRegisters)
    rangeNumberOfRows = myRange(n_rows)
    rangeAllSingleRows = myRange(allSingleRows)
    rangeQuadRows = myRange(quadRows)

    return rangeNumberOfRegisters, rangeNumberOfRegistersAfterFirst, rangeNumberOfRows, rangeAllSingleRows, rangeQuadRows

def configureTable(rangeNumberOfRows, rangeNumberOfRegisters, numberOfRegisters, axTable):
    columns = ('V', 'I') * numberOfRegisters    

    # Plot bars and create text labels for the table
    cell_texts = []
    for _ in rangeNumberOfRows:
        cell_text = []
        for _ in rangeNumberOfRegisters:
            cell_text.append('-') # voltage
            cell_text.append('-') # current
        cell_texts.append(cell_text)
    atable = axTable.table(cellText=cell_texts, colLabels=columns, loc='center')

    return atable

colors = { 0: 'blue', 1: 'red', 2: 'green', 3: 'yellow'}
def configureVoltageCurrentTableAxes(n_rows, x, quadRows, rangeNumberOfRegisters, numberOfRegisters):
    NUM_SUBPLOT_ROWS = 2
    NUM_SUBPLOT_COLUMNS = 1
    
    fig, axs = plt.subplots(NUM_SUBPLOT_ROWS, NUM_SUBPLOT_COLUMNS)
    plt.subplots_adjust(left=0.085, right=0.94, top=1.105, bottom=0.02, hspace=-0.095)

    plt.ylim(MIN_VOLTAGE, MAX_VOLTAGE)
    plt.xlim(-1, n_rows)

    plt.tick_params(axis='x', which='both', bottom=True, top=False, labelbottom=False)

    axTable = axs[0]
    axTable.axis('tight')
    axTable.axis('off')
    axTable.set_position(tableCoordinatesWithPlotAndTable)

    axVoltage = axs[1]
    axVoltage.set_position(plotCoordinatesWithPlotAndTable)
    color = 'red'
    axVoltage.grid(True, color=color)
    axVoltage.set_ylabel('Voltage', color=color)
    axVoltage.tick_params(axis='y', labelcolor=color)
    axVoltage.set_xlim(0, quadRows - 1)
    voltageLines = {}
    
    for index in rangeNumberOfRegisters:
        if numberOfRegisters == 1:
            voltageLine, = axVoltage.plot(x, x, color='red')
        else:
            voltageLine, = axVoltage.plot(x, x, color=colors[index]) # Returns a tuple of line objects, thus the comma
        voltageLines[index] = voltageLine

    color = 'blue'
    axCurrent = axVoltage.twinx()
    axCurrent.set_position(plotCoordinatesWithPlotAndTable)
    axCurrent.set_ylabel('Amps', color=color)
    axCurrent.set_ylim(bottom=MIN_CURRENT, top=MAX_CURRENT)
    axCurrent.set_xlim(0, quadRows - 1)
    currentLines = {}
    for index in rangeNumberOfRegisters:
        if numberOfRegisters == 1:
            currentLine, = axCurrent.plot(x, x, color='blue')
        else:
            currentLine, = axCurrent.plot(x, x, color=colors[index]) # Returns a tuple of line objects, thus the comma
        currentLines[index] = currentLine
    axCurrent.tick_params(axis='y', labelcolor=color)
    axCurrent.grid(True, color=color)

    axCurrent.ticklabel_format(axis='y', style='sci', scilimits=(0,0))

    return fig, axVoltage, axCurrent, axTable, voltageLines, currentLines

@memoized
def findAllRsrcsForPin(pinName):
    rsrcs = []
    for rsrc in allVi100Resources:
        rsrcName = rsrc.getName()
        if pinName in rsrcName:
            rsrcs.append(rsrc)
    rsrcs.sort(key = lambda rsrc: rsrc.getName())
    return rsrcs

def initRegs(channelNames):
    # try:
    #     rsrcs = [TesterBus.Resource(channelName + ".site1") for channelName in channelNames]
    # except:
    #     rsrcs = [TesterBus.Resource(channelName) for channelName in channelNames]
    rsrcs = []
    for channelName in channelNames:
        try:
            rsrcs.append(TesterBus.Resource(channelName))
        except Exception as e:
            try:
                rsrcsForThisPin = findAllRsrcsForPin(channelName)
                rsrcs.extend(rsrcsForThisPin)
            except Exception as e:
                try:
                    rsrcs.append(TesterBus.Resource(channelName + ".site1"))
                except Exception as e:
                    pass
    ritems = [rsrc.getFirstRsrcItem() for rsrc in rsrcs]
    instrs = {}
    index = 0
    for ritem in ritems:
        instrs[index] = ritem.getInstrument()
        index += 1
    regs = []
    regNames = []
    regRange = myRange(index)
    for index in regRange:
        reg = TesterBus.Register()
        reg.setRegisterBus(instrs[index].getRegisterBus("Seg1"))
        regs.append(reg)
        regNames.append(ritems[index].getName())
    return regs, regRange, regNames

bottomOfUsableArea = -0.001041666666
heightOfLegend = 0.113
buttonWidth = 0.075
legendBoxWidth = 0.125
def createAxesForButtons():
    #                         [ left,             bottom,          width,         height ]
    axSingleShot =   plt.axes([ 0.75, bottomOfUsableArea,    buttonWidth, heightOfLegend ])
    axMultiShot =    plt.axes([0.85,  bottomOfUsableArea,    buttonWidth, heightOfLegend ])
    axCSVExport =    plt.axes([0.65,  bottomOfUsableArea,    buttonWidth, heightOfLegend ])
    axHoldButton =   plt.axes([0.55,  bottomOfUsableArea,    buttonWidth, heightOfLegend ])
    axOutputSelect = plt.axes([0.35,  bottomOfUsableArea, legendBoxWidth, heightOfLegend ])
    axCheckButtons = plt.axes([0.15,  bottomOfUsableArea, legendBoxWidth, heightOfLegend ])

    return axSingleShot, axMultiShot, axCSVExport, axHoldButton, axOutputSelect, axCheckButtons

class Context:
    def __init__(self, csvData, cells, rangeQuadRows, rangeNumberOfRows, rangeNumberOfRegisters, regs, allSingleRows, oldMinVoltage, oldMaxVoltage, oldMaxCurrent,  oldMinDiffVolt, oldMaxDiffVolt, minVoltage, maxVoltage, maxCurrent, axVoltage, axCurrent, voltageLines, currentLines, dataVoltage, dataCurrent, timeStamps, tableIsVisible, plotIsVisible, allChannelNames, rangeAllSingleRows, numberOfRegisters, fig, plotTables, axTable, canvas, oldWhatToShow, plotElements, plotElementsAndTable, table):
        self.csvData = csvData
        self.cells = cells
        self.rangeQuadRows = rangeQuadRows
        self.rangeNumberOfRows = rangeNumberOfRows
        self.rangeNumberOfRegisters = rangeNumberOfRegisters
        self.regs = regs
        self.allSingleRows = allSingleRows
        self.oldMinVoltage = oldMinVoltage
        self.oldMaxVoltage = oldMaxVoltage
        self.oldMaxCurrent = oldMaxCurrent
        self.oldMinDiffVolt = oldMinDiffVolt
        self.oldMaxDiffVolt = oldMaxDiffVolt
        self.minVoltage = minVoltage
        self.maxVoltage = maxVoltage
        self.maxCurrent = maxCurrent
        self.axVoltage = axVoltage
        self.axCurrent = axCurrent
        self.voltageLines = voltageLines
        self.currentLines = currentLines
        self.dataVoltage = dataVoltage
        self.dataCurrent = dataCurrent
        self.timeStamps = timeStamps
        self.tableIsVisible = tableIsVisible
        self.plotIsVisible = plotIsVisible
        self.allChannelNames = allChannelNames
        self.rangeAllSingleRows = rangeAllSingleRows
        self.numberOfRegisters = numberOfRegisters
        self.fig = fig
        self.reg = None
        self.plotTables = plotTables
        self.axTable = axTable
        self.canvas = canvas
        self.oldWhatToShow  = oldWhatToShow
        self.plotElements = plotElements
        self.plotElementsAndTable = plotElementsAndTable
        self.table = table
        self.checkButtons = None
        self.radioButtonOutputSelect = None
        self.bsingle = None
        self.bmultiShot = None
        self.bexportCsv = None
        self.bholdButton = None
    
    def setCheckButtons(self, checkButtons):
        self.checkButtons = checkButtons
    
    def setRadioButtons(self, radioButtonOutputSelect):
        self.radioButtonOutputSelect = radioButtonOutputSelect

    def setButtons(self, bsingle, bmultiShot, bexportCsv, bholdButton):
        self.bsingle = bsingle
        self.bmultiShot = bmultiShot
        self.bexportCsv = bexportCsv
        self.bholdButton = bholdButton

emptyList = []

def whatToRebuild(context, whatToShow):
    if whatToShow == BOTH:
        return context.plotElementsAndTable
    elif whatToShow == PLOT:
        return context.plotElements
    elif whatToShow == TABLE:
        return context.table
    return emptyList

def rebuildAndRedrawPlotAndTable(context, outputSelect):
    if outputSelect.changed():
        rebuildPlot(context)
        rebuildTable(context, outputSelect)

    context.canvas.draw_idle()

    whatToShow = context.oldWhatToShow
    return whatToRebuild(context, whatToShow)
    

def animate(_, context):
    activeLoop(context)
    if singleShot.isHold() == True:
        return emptyList
    if singleShot.isSingle():
        singleShot.doHold()
    return rebuildAndRedrawPlotAndTable(context, outputSelect)

def processCommand(context, command):
    if command == 'a': # output All (Table and Plot)
        context.checkButtons.click()
        selectPlotAndTable(context)
        respondToCheckButtonPress(BOTH, True, context)
        context.checkButtons.unclick()
    elif command == 't': # output Table only (not the Plot)
        context.checkButtons.click()
        selectTable(context)
        respondToCheckButtonPress(TABLE, True, context)
        context.checkButtons.unclick()
    elif command == 'p': # output Plot only (not the Table)
        context.checkButtons.click()
        selectPlot(context)
        respondToCheckButtonPress(PLOT, True, context)
        context.checkButtons.unclick()
    elif command == 'v': # output Voltage only (not current(I))
        context.radioButtonOutputSelect.click()
        selectVoltage(context.radioButtonOutputSelect)
        outputSelect.respondToButtonPress(outputSelect.VOLTAGE_LABEL)
        context.radioButtonOutputSelect.unclick()
    elif command == 'i': # output current(I) only (not Voltage)
        context.radioButtonOutputSelect.click()
        selectCurrent(context.radioButtonOutputSelect)
        outputSelect.respondToButtonPress(outputSelect.CURRENT_LABEL)
        context.radioButtonOutputSelect.unclick()
    elif command == 'b': # output current(I) and Voltage
        context.radioButtonOutputSelect.click()
        selectVoltageAndCurrent(context.radioButtonOutputSelect)
        outputSelect.respondToButtonPress(outputSelect.BOTH_LABEL)
        context.radioButtonOutputSelect.unclick()
    elif command == 's': # Single shot
        context.bsingle.click()
        with context.csvData.getMutex():
            singleShot.triggerSingle()
        context.bsingle.unclick()
    elif command == 'h': # Hold
        context.bholdButton.click()
        with context.csvData.getMutex():
            singleShot.doHold()
        context.bholdButton.unclick()
    elif command == 'm': # Multiple
        context.bmultiShot.click()
        with context.csvData.getMutex():
            singleShot.triggerMultiple()
        context.bmultiShot.unclick()
    elif command == 'x': # eXport CSV data
        context.bexportCsv.click()
        with context.csvData.getMutex():
            context.csvData.exportCSV(None)
        context.bexportCsv.unclick()
    elif command == 'c': # Clear CSV data
        with context.csvData.getMutex():
            context.csvData.clear()
    elif command == 'd': # output diffVoltage only
        context.radioButtonOutputSelect.click()
        selectVdiff(context.radioButtonOutputSelect)
        outputSelect.respondToButtonPress(outputSelect.VDIFF_LABEL)
        context.radioButtonOutputSelect.unclick()
    elif command == 'j': # output diffVoltage and current
        context.radioButtonOutputSelect.click()
        selectVdiffAndI(context.radioButtonOutputSelect)
        outputSelect.respondToButtonPress(outputSelect.VDIFF_AND_I_LABEL)
        context.radioButtonOutputSelect.unclick()

def mainServer(context):
    while True:
        readable, _, _ = select(mainServer.sockList, emptyList, emptyList)
        if len(readable) == 1:
            conn, _ = mainServer.sock.accept()

            data = conn.recv(1)
            if len(data) == 0:
                continue

            # allowedCommands = ('a', 't', 'p', 'v', 'i', 'b', 's', 'h', 'm', 'x', 'c', 'd', 'j')
            command = data[0].lower()[0]
            processCommand(context, command)

        else:
            continue
        sleep(0)
mainServer.sock = socket(AF_INET, SOCK_STREAM)
mainServer.sock.setsockopt(SOL_SOCKET, SO_REUSEADDR, 1)
mainServer.sock.bind(('localhost', port))
mainServer.sock.listen(1)
mainServer.sockList = [mainServer.sock]


SELECTED_COLOR = 'black'
UNSELECTED_COLOR = 'white'
def selectPlot(context):
    voltageLines = context.voltageLines.values()
    currentLines = context.currentLines.values()
    for line in voltageLines:
        line.set_visible(True)
    for line in currentLines:
        line.set_visible(True)

def selectTable(context):
    voltageLines = context.voltageLines.values()
    currentLines = context.currentLines.values()
    for line in voltageLines:
        line.set_visible(False)
    for line in currentLines:
        line.set_visible(False)

def selectPlotAndTable(context):
    voltageLines = context.voltageLines.values()
    currentLines = context.currentLines.values()
    for line in voltageLines:
        line.set_visible(True)
    for line in currentLines:
        line.set_visible(True)

def selectVoltage(radioButtonOutputSelect):
    radioButtonOutputSelect.buttons.circles[outputSelect.VOLTAGE_ONLY].set_facecolor(SELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.CURRENT_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.BOTH].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_AND_I].set_facecolor(UNSELECTED_COLOR)
    pass

def selectCurrent(radioButtonOutputSelect):
    radioButtonOutputSelect.buttons.circles[outputSelect.VOLTAGE_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.CURRENT_ONLY].set_facecolor(SELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.BOTH].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_AND_I].set_facecolor(UNSELECTED_COLOR)
    pass

def selectVoltageAndCurrent(radioButtonOutputSelect):
    radioButtonOutputSelect.buttons.circles[outputSelect.VOLTAGE_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.CURRENT_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.BOTH].set_facecolor(SELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_AND_I].set_facecolor(UNSELECTED_COLOR)
    pass

def selectVdiff(radioButtonOutputSelect):
    radioButtonOutputSelect.buttons.circles[outputSelect.VOLTAGE_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.CURRENT_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.BOTH].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_ONLY].set_facecolor(SELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_AND_I].set_facecolor(UNSELECTED_COLOR)
    pass

def selectVdiffAndI(radioButtonOutputSelect):
    radioButtonOutputSelect.buttons.circles[outputSelect.VOLTAGE_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.CURRENT_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.BOTH].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_ONLY].set_facecolor(UNSELECTED_COLOR)
    radioButtonOutputSelect.buttons.circles[outputSelect.VDIFF_AND_I].set_facecolor(SELECTED_COLOR)
    pass

class InitializeAnimation:
    def __init__(self, allElements, voltageLines, currentLines, quadRows):
        self.allElements = allElements
        self.voltageLines = voltageLines
        self.currentLines = currentLines
        self.quadRows = quadRows
    
    def __call__(self):
        for line in self.voltageLines.values():
            line.set_ydata([0.0] * self.quadRows)
        for line in self.currentLines.values():
            line.set_ydata([0.0] * self.quadRows)

        return self.allElements

def main(channelNames):
    allChannelNames = channelNames
    tableIsVisible = True
    plotIsVisible = True
    quadRows = n_rows * 4
    
    allSingleRows = n_rows + 1
    regs, rangeNumberOfRegisters, allChannelNames = initRegs(channelNames)
    numberOfRegisters = len(rangeNumberOfRegisters)
    
    rangeNumberOfRegisters, rangeNumberOfRegistersAfterFirst, rangeNumberOfRows, rangeAllSingleRows, rangeQuadRows = initRanges(numberOfRegisters, n_rows, quadRows, allSingleRows)
    dataVoltage, dataCurrent, timeStamps = initArrays(numberOfRegisters, quadRows)


    csvData = CSVData(numberOfRegisters, quadRows, rangeNumberOfRegisters, rangeNumberOfRegistersAfterFirst, allChannelNames)
    
    fig, axVoltage, axCurrent, axTable, voltageLines, currentLines = configureVoltageCurrentTableAxes(n_rows, rangeQuadRows, quadRows, rangeNumberOfRegisters, numberOfRegisters)
    atable = configureTable(rangeNumberOfRows, rangeNumberOfRegisters, numberOfRegisters, axTable)
    cells = atable.get_celld()
    plotElementsAndTable = []
    plotElements = []
    table = []
    
    plotElements.append(axVoltage)
    plotElements.append(axCurrent)
    plotElementsAndTable.append(axVoltage)
    plotElementsAndTable.append(axCurrent)
    plotElementsAndTable.append(axTable)

    table = [axTable]
    allElements = plotElementsAndTable


    canvas = fig.canvas
    axSingleShot, axMultiShot, axCSVExport, axHoldButton, axOutputSelect, axCheckButtons = createAxesForButtons()
    plotTables = { PLOT: axVoltage, TABLE: axTable}
    oldMinVoltage = MIN_VOLTAGE
    oldMaxVoltage = MAX_VOLTAGE
    oldMaxCurrent = MAX_CURRENT
    oldMinDiffVolt = MIN_VOLTAGE
    oldMaxDiffVolt = MAX_VOLTAGE
    minVoltage = oldMinVoltage
    maxVoltage = oldMaxVoltage
    maxCurrent = oldMaxCurrent
    oldWhatToShow = BOTH
    context = Context(csvData, cells, rangeQuadRows, rangeNumberOfRows, rangeNumberOfRegisters, regs, allSingleRows, oldMinVoltage, oldMaxVoltage, oldMaxCurrent,  oldMinDiffVolt, oldMaxDiffVolt, minVoltage, maxVoltage, maxCurrent, axVoltage, axCurrent, voltageLines, currentLines, dataVoltage, dataCurrent, timeStamps, tableIsVisible, plotIsVisible, allChannelNames, rangeAllSingleRows, numberOfRegisters, fig, plotTables, axTable, canvas, oldWhatToShow, plotElements, plotElementsAndTable, table)
    bsingle, bmultiShot, bexportCsv, bholdButton, radioButtonOutputSelect, checkButtons = initButtons(axSingleShot, axMultiShot, axCSVExport, axHoldButton, axOutputSelect, axCheckButtons, csvData, plotTables, axVoltage, axCurrent, axTable, tableIsVisible, plotIsVisible, canvas, context)
    context.setCheckButtons(checkButtons)
    context.setRadioButtons(radioButtonOutputSelect)
    context.setButtons(bsingle, bmultiShot, bexportCsv, bholdButton)
    
    

    createTitle(allChannelNames, numberOfRegisters, rangeNumberOfRegisters, axVoltage)
    rebuildTable(context, outputSelect)

    initializeAnimation = InitializeAnimation(allElements, voltageLines, currentLines, quadRows)

    anim = FuncAnimation(fig, animate, init_func=initializeAnimation, frames=1000, fargs=(context, ), interval=2000, repeat_delay=None, blit=True, repeat=True)
    thread = Thread(target=mainServer, args=(context, ))
    thread.daemon = True
    thread.start()
    plt.show()

if __name__ == "__main__":
    if len(sys.argv) < 2 or len(sys.argv) > 5:
        exit("Error!")
    try:
        main(sys.argv[1:])
    except Exception as e:
        cleanup()
    cleanup()
