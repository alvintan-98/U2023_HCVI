#!/usr/bin/python3
#**************************************************************************    
# (c) Copyright 2010-2013 LTX-Credence Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of LTX-Credence.  All Rights Reserved.                                *
#**************************************************************************    
# This Python module can query the Stinger Diag Pattern Loader parser running in server mode
usage = """GX1Dpl.py:
Query pattern information for Stinger Diag Pattern Loader

"""
import time
import sys
import os
import string

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

def processMyArgs():    
    err = 0
    argc = 0
    numargs = len(sys.argv)
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1): continue
    return err != 0

def printLabels():
	labels=dpl.getSarray("Pattern.Labels",0,0)
	addresses=dpl.getIarray("Pattern.Addresses",0,0)
	for i in range(0,len(labels)):
		print(labels[i], " = ", addresses[i])

if (processMyArgs()): # help information
	print(usage)
	sys.exit()

import CAP
dpl=CAP.CapArea("hw.GX1DiagPattern.Parser")
print(dpl.help(""))
dpl.setS("File.Name","gx1testslot3.xml")
print("Parsing " + dpl.getS("File.Name"))
dpl.invoke("File.Parse")
print(dpl.getSarray("Pattern.Name",0,0))
print(dpl.getS("Pattern.Name"))
print(dpl.getI("Pattern.Vectors"))
print(CAP.phex(dpl.getIarray("Pattern.Vectors",0,0), 8, 16, "         "))
printLabels()
dpl.setS("Pattern.Name", "sample_pat2")
print(dpl.getS("Pattern.Name"))
print(dpl.getI("Pattern.Vectors"))
print(CAP.phex(dpl.getIarray("Pattern.Vectors",0,0), 8, 16, "         "))
printLabels()
print("Parsing gx1testslot3pat2.xml")
dpl.setS("File.Name","gx1testslot3pat2.xml")
dpl.invoke("File.Parse")
print(dpl.getSarray("Pattern.Name",0,0))
dpl.setS("Pattern.Name", "sample_pat3")
print(dpl.getS("Pattern.Name"))
print(dpl.getI("Pattern.Vectors"))
print(CAP.phex(dpl.getIarray("Pattern.Vectors",0,0), 8, 16, "         "))
printLabels()
dpl.invoke("File.Abort")
