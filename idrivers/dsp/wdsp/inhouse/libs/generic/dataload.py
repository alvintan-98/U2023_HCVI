#!/usr/bin/python3
import csv
#from ..cp.constants import *
import subprocess
import io, os

def importAwav(awavFile):
    valuesBegun = False
    data = []
    for line in awavFile:
        if line.find("!Value") != -1:
            valuesBegun = True
            continue
        elif valuesBegun is True:
            if line.find("pattern_end") == -1:
                #strip up to ; and add to data
                semiColonIndex = line.find(";")
                if semiColonIndex != -1:
                    data.append(float(line.split(";")[0]))
                else:
                    break
            else:
                continue
    return data


def readAwavData(filename):
    with open(filename, 'rb') as awavFile:
        return importAwav(awavFile)

def importData(filename):
    if filename[-4:] == ".csv":
        with open(filename, 'rb') as csvfile:
            csvreader = csv.reader(csvfile)
            data = []
            for row in csvreader:
                for element in row:
                    if len(element) > 0:
                        data.append(element)
            if len(data) == 0:
                return data
            if 'x' in data[0]:
                data = [int(x, 16) for x in data]
            elif 'V' in data[0]:
                data = [x.strip('V') for x in data]

            return list(map(float, data))
        print ("Failed to open file: %s" % (filename))
    elif filename[-5:] == ".awav":
        return readAwavData(filename)
    else:
        print ("Unrecognized filetype for file: %s \nsupported types are .csv and .awav" % (filename))
        return []

def run_commands(filename):
    try:
        if os.access(filename, os.F_OK | os.R_OK) is False:
            print ("error: file %s doesn't exist" % (filename))
            return False
    except Exception as e:
        print ("%s:%s\n%s" % ("error opening file", filename, e))
    with io.open(filename, 'r') as commandfile:
        lineNo = 1
        for line in commandfile:
            args = line.split()
            try:
                subprocess.call(args)
            except:
                print ("error encountered running command on line %s of file %s" % (lineNo, filename))
                return False
            lineNo = lineNo + 1
    return True
