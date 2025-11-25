#!/usr/bin/python3
import time
import locale
import numpy as np
import csv
from .constants import *
import os
import struct

allowedFiletypes = { CSV : [COLUMNS, HEX, DEC, VOLT, GENERAL, DEFAULT],
                   }

_FMT_GENERAL_ = 'general'
_FMT_DEC_ = 'dec'
_FMT_HEX_ = 'hex'

def getFmtStr(format):
    if format is None:
        return '{}'
    elif format == _FMT_GENERAL_:
        return '{:8,.3f}'
    elif format == _FMT_HEX_:
        return '  {:#010x}'
    elif format == _FMT_DEC_:
        return '{:>#8}'
    return '{}'

UNKNOWN_FORMAT = 'unknown format'
def exportData(data, filename, units, columns = 0, format=None, lsb=1):
    filenameErrorStr0 = "Unrecognized filetype for filename:"
    filenameErrorStr1 = "filename must end with '.csv' or '.txt'"
    if len(filename) < 4:
        print ("%s, %s, %s" %(filenameErrorStr0, filename, filenameErrorStr1))
        return False, None
    if filename[-4:] == ".csv" or filename[-4:] == ".txt":
        with open(filename, 'w') as csvFile:
            csv_writer = csv.writer(csvFile, quoting=csv.QUOTE_NONE)
            fmtStr = getFmtStr(format)
            if lsb is not None and format == _FMT_GENERAL_:
                data = [float(lsb * float(x)) for x in data]
            if format == _FMT_HEX_:
                data = [fmtStr.format(int(x)) for x in data]
            elif format == _FMT_DEC_:
                data = [fmtStr.format(int(x)) for x in data]
            if columns == 0:
                csv_writer.writerow(data)
            else:
                dataSet = []
                dataSet = [data[i * columns:(i + 1) * columns] for i in range((len(data) + columns - 1) // columns)]
                csv_writer.writerows(dataSet)
    else:
        return False, UNKNOWN_FORMAT
    return True, None

_TAB_ = ' '* 2
def dumpData(data, format, columns, start, samples, lsb=1, filename=None, samplesPerAddr=1, slot=13, seg=1, mode='w', chan=1, site=1):
    rows = samples // columns
    if samples % columns != 0:
        rows = rows + 1

    channel = (chan.pin / 2 + 1) * chan.site
    outStr = '  Pin:' + str(chan.name) + _TAB_ + '  Site:' + str(site) + _TAB_ + '  Slot:' + str(slot) + _TAB_ + '  Seg:' + str(seg) + _TAB_ + '  Chan:' + str(channel) + _TAB_ + '  BaseAddr:' + str(hex(start))
    outStr += '\n'
    if filename is None:
        outStr += '        ' + '\n'
        outStr += '  Addr  ' + '\n'

    adrFormatStr = getFmtStr(_FMT_HEX_) + _TAB_
    newData = []
    isGen = format == _FMT_GENERAL_
    isHex = format == _FMT_HEX_
    isDec = format == _FMT_DEC_
    if isGen:
        data = [float(float(v) * lsb) for v in data]

    dataOut = []
    adr = start
    length = min(len(data), columns)
    cnt = 0
    columnLen = length/samplesPerAddr

    if (columnLen < 1):
        columnLen = 1
    for row in range(rows):
        tempDataOut = []
        if length > 0:
            tempDataOut.append(adr)
            for elem in data[cnt:cnt+length]:
                tempDataOut.append(elem)
            cnt = cnt + length
            dataOut.append(tempDataOut)
        if (columns == 1 and row%2 == 1) or (columns > 1):
            adr += columnLen
    singleFmtStr = getFmtStr(format)
    for rowData in dataOut:
        outStr += adrFormatStr.format(int(rowData[0]))
        fmtStr = singleFmtStr * len(rowData[1:])
        outStr += '| '
        outStr += fmtStr.format(*rowData[1:])
        outStr += '\n'
    if filename is not None:
       if dumpStr(outStr, filename, mode) is False:
           print ("error: %s could not be opened for writing" %filename)
           return False
       else:
           return True
    print ("%s" %outStr)
    return True

def dumpStr(outStr, filename, mode='w'):
    retval = False
    with open(filename, mode) as txtFile:
        txtFile.write(outStr)
        retval = True
    return retval
