#!/usr/bin/python3
import time
import locale
import numpy as np
import csv
#from .constants import *
from . import constants
import os
import struct

awavHeaderPreDate = "/* AWAV File created with WriteWave Unison procedure */\n\nversion awav 0 2 0;\ndate "
awavHeaderPostDatePreTime = ";\ntime "
awavHeaderPostTime = ';\nname = "AWAV Data";\n'
awavHeaderPostName = 'type = rrect;\nsize = '
awavHeaderPostSize = ';\nsample_interval = 1.0;\n'
awavHeaderOffset = 'offset = 0.0;\n'
awavUnitsPartOne = 'x_units = "sample ";\ny_units = "'
awavUnitsPartTwo = ' ";\n'
awavPatternValue = "pattern;\n!Value"
awavFooter = "\npattern_end;"

allowedFiletypes = { constants.CSV : [constants.COLUMNS, constants.HEX, constants.DEC, constants.VOLT, constants.GENERAL, constants.DEFAULT],
                     'AWAV': [constants.DEC, constants.DEFAULT]
                   }

def getAwavDate():
        return time.strftime("%m %d %Y")

def getAwavTime():
        return time.strftime("%H %M %S")

def writeAwavHeader(awavFile, numSamples = 0, units = constants.V):
    awavFile.write(awavHeaderPreDate)
    awavFile.write(getAwavDate())
    awavFile.write(awavHeaderPostDatePreTime)
    awavFile.write(getAwavTime())
    awavFile.write(awavHeaderPostTime)
    awavFile.write(awavHeaderPostName)
    awavFile.write(str(numSamples))
    awavFile.write(awavHeaderPostSize)
    awavFile.write(awavHeaderOffset)
    awavFile.write(awavUnitsPartOne)
    awavFile.write(units)
    awavFile.write(awavUnitsPartTwo)
    awavFile.write(awavPatternValue)

def writeAwavFooter(awavFile):
    awavFile.write(awavFooter)

def writeAwavData(awavFile, data):
    index = 0
    for item in data:
        awavFile.write('\n')
        awavFile.write(locale.format("%+.17e", float(item)))
        awavFile.write(';\t!')
        awavFile.write(str(index))
        index += 1

def writeAwav(data, filename, units):
    with open(filename, 'wb') as awavFile:
        writeAwavHeader(awavFile, len(data), units)
        writeAwavData(awavFile, data)
        writeAwavFooter(awavFile)
_FMT_GENERAL_ = 'general'
_FMT_DEC_ = 'dec'
_FMT_HEX_ = 'hex'
_FMT_SCI_ = 'sci'
_FMT_HEX_UTP_ADR_ = 'hexutp'
_FMT_HEX_DATA_ = 'hexdata'
def getFmtStrUtp(format):
    if format is None:
        return '{}'
    elif format == _FMT_GENERAL_:
        #return ('%-2s%-15f' % ('',struct.unpack("d", struct.pack("Q",'{:15,.3f}'))[0]))
        return ('  {:13,.9f}')
    elif format == _FMT_HEX_:
        return '  {:#018x}'
    elif format == _FMT_SCI_:
        return ('  %-8s' % ('{:.2E}'))
    elif format == _FMT_HEX_UTP_ADR_:
        return '  {:#010x}'
    elif format == _FMT_HEX_DATA_:
        return '  {:#018x}'
    elif format == _FMT_DEC_:
        return '{:>#8}'
    return '{}'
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

def dp_to_dec (reorder_utp_data):
    """
       This function takes in the double precision utp_data (64 bits) and reformats it into floats that are comparable with the expected data
    """
    convert_list = []
    for ii in range(0,len(reorder_utp_data)) :
        sign = int(reorder_utp_data[ii]) >> 63  # assigns sign bit (should always be positive)
        exp  = (int(reorder_utp_data[ii]) >> 52) & 0x7ff  # assign exponent bits
        bias = 1023
        mantissa = int(reorder_utp_data[ii]) & 0x000fffffffffffff # assign mantisa
        pwr = float(exp - bias)
        
        
        exp_val = float(2 ** pwr)
        mant = bin(mantissa) # mantissa into binary
        sum = 0
        # convert the hex to decimal, accounting for the translations into binary
        for jj in range(1,len(mant)-1) :
            int_val = int(mant[2+jj-1])
            if int_val == 1:
                mul = float(2**-((52- (len(mant)-2))+jj))
                sum = float(sum) + float(mul)
        value = float(sum+1)*float(exp_val)
        if value < 1.11253692926e-308: # 1.11253692925e-308 is 0 value
            value = 0
        if sign:
            value = value*(-1)
        convert_list.append(float(value))

    return convert_list

UNKNOWN_FORMAT = 'unknown format'
def exportData(data, filename, units, columns = 0, format=None, lsb=1):
    filenameErrorStr0 = "Unrecognized filetype for filename:"
    filenameErrorStr1 = "filename must end with either '.awav' or '.csv' or '.txt'"
    if len(filename) < 4:
        print ("%s, %s, %s" %(filenameErrorStr0, filename, filenameErrorStr1))
        return False, None
    if len(filename) > 5 and filename[-5:] == ".awav":
        writeAwav(data, filename, units)
    elif filename[-4:] == ".csv" or filename[-4:] == ".txt":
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
def dumpDataUtp(data, capture, format, columns, start, samples, lsb=1, filename=None, samplesPerAddr=1, slot=13, seg=1, mode='w', chan=1):
    if (capture == 'ci' or capture == 'cq'):
        samples = samples/2;
    rows = samples // columns
    if samples % columns != 0:
        rows = rows + 1
    captureStr = ''
    if (capture == 'real'):
        captureStr = 'Real'
    else:
        captureStr = 'Complex'
        if (capture == 'ci'):
            captureStr += ' I'
        elif (capture == 'cq'):
            captureStr += ' Q'

    outStr = ';Dumping ' + captureStr + ' Data for Slot' + str(slot) + '_Seg' + str(seg) + '_Chan' + str(chan) + ':'
    outStr += '\n'
    if filename is None:
        if (capture != 'complex'):
            outStr += ("%s%-10s%s %s%s\n" % ('  ', 'Addr' , _TAB_ , '   ' , captureStr))
            outStr += ("%s%-10s%s %s%s\n" % ('  ', '-'*10, _TAB_ , '   ' , '----------'))
        else:
            if (format == _FMT_HEX_):
                outStr += ("%-2s%-10s    %s%-18s  %-18s\n" % ('  ','Addr' , _TAB_ ,'I' , 'Q'))
                outStr += ("%-2s%-10s    %s%-18s  %-18s\n" % ('  ','-'*10 , _TAB_ , '-'*18, '-'*18))
            elif (format == _FMT_GENERAL_):
                outStr += ("%-2s%-10s    %s%-14s    %-14s\n" % ('  ','Addr' , _TAB_ ,'I' , 'Q'))
                outStr += ("%-2s%-10s    %s%-14s    %-14s\n" % ('  ','-'*10 , _TAB_ , '-'*14, '-'*14))
            elif (format == _FMT_SCI_):
                outStr += ("%-2s%-10s    %s%-8s    %-8s\n" % ('  ','Addr' , _TAB_ ,'I' , 'Q'))
                outStr += ("%-2s%-10s    %s%-8s    %-8s\n" % ('  ','-'*10 , _TAB_ , '-'*8, '-'*8))

    adrFormatStr = getFmtStrUtp(_FMT_HEX_UTP_ADR_) + _TAB_
    newData = []
    isGen = format == _FMT_GENERAL_
    isHex = format == _FMT_HEX_DATA_
    isDec = format == _FMT_DEC_
    #if isGen:
    #    data = [float(float(v) * lsb) for v in data]

    dataOut = []
    adr = start
    length = min(len(data), columns)
    cnt = 0
    columnLen = length/samplesPerAddr
    if (columnLen < 1):
        columnLen = 1
    if format == _FMT_GENERAL_ or format == _FMT_SCI_:
        data = dp_to_dec(data)
    for row in range(rows):
        tempDataOut = []
        if length > 0:
            tempDataOut.append(adr)
            for elem in data[cnt:cnt+length]:
                tempDataOut.append(elem)
            cnt = cnt + length
            dataOut.append(tempDataOut)
        if (capture != 'real') or (columns == 1 and row%2 == 1) or (columns > 1):
            adr += columnLen
    singleFmtStr = getFmtStrUtp(format)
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
    print ("%s" %(outStr))
    return True

def dumpData(data, capture, format, columns, start, samples, lsb=1, filename=None, samplesPerAddr=1, slot=13, seg=1, mode='w', chan=1):
    if (capture == 'ci' or capture == 'cq'):
        samples = samples/2;
    rows = samples // columns
    if samples % columns != 0:
        rows = rows + 1
    captureStr = ''
    if (capture == 'real'):
        captureStr = 'Real'
    else:
        captureStr = 'Complex'
        if (capture == 'ci'):
            captureStr += ' I'
        elif (capture == 'cq'):
            captureStr += ' Q'

    outStr = ';Dumping ' + captureStr + ' Data for Slot' + str(slot) + '_Seg' + str(seg) + '_Chan' + str(chan) + ':'
    outStr += '\n'
    if filename is None:
        if (capture != 'complex'):
            outStr += '  Addr  ' + _TAB_ + '   ' + captureStr + '\n'
            outStr += '  ------' + _TAB_ + '   ----------\n'
        else:
            outStr += '  Addr  ' + _TAB_ + '    I  ' + _TAB_ + '   Q  ' + '\n'
            outStr += '  ------' + _TAB_ + '    ------  ' + '------' + '\n'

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
#            for elem in data[:length]:
#                tempDataOut.append(elem)
#            del data[:length]
            for elem in data[cnt:cnt+length]:
                tempDataOut.append(elem)
            cnt = cnt + length
            dataOut.append(tempDataOut)
        if (capture != 'real') or (columns == 1 and row%2 == 1) or (columns > 1):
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

def dumpKeyVal(keyValData, filename=None, slot=13, seg=1):
    exportFlag = False
    strToReturn = ''
    if filename is not None:
        exportFlag = True
        strToReturn += ';'
    strToReturn += 'Dumping Data for Slot' + str(slot) + '_Seg' + str(seg) + ':\n'
    for keyVal in keyValData:
        strToReturn += hex(keyVal[0]) + '\t' + hex(keyVal[1])
        strToReturn += '\n'
    if exportFlag is False:
        print ("%s" %strToReturn)
    else:
        dumpStr(strToReturn, filename)
    return True

def dumpStr(outStr, filename, mode='w'):
    retval = False
    with open(filename, mode) as txtFile:
        txtFile.write(outStr)
        retval = True
    return retval
