#!/usr/bin/python3
#**************************************************************************    
# (c) Copyright 2010-2023 Cohu, Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of Cohu, Inc..  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of Cohu, Inc.  All Rights Reserved.                                *
#**************************************************************************    
# This Python module can query the Stinger Diag Pattern Loader parser running in server mode
# This is used to generate the
usage = """GenSpearTrainPattern.py:
Generate the pattern used for the SPEAR clk200 training.
This generates the data stream compatible with direct cache load via STG::PVPC_MEM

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
		outF.write("\tconst int "+labels[i]+"("+CAP.phex(addresses[i])+");\n")

if (processMyArgs()): # help information
	print(usage)
	sys.exit()

import CAP
dpl=CAP.CapArea("hw.GX1DiagPattern.Parser")
dpl.setS("File.Name",os.getcwd()+"/SpearTrainPattern.xml")
dpl.invoke("File.Parse")
print(dpl.getS("Pattern.Name"))
numVec=dpl.getI("Pattern.Vectors")
outF = open("SpearTrainPattern.h","w")

outF.write("/*************************************************************************\\\n")
outF.write("* (c) Copyright 2014-2023, Cohu, Inc.                                     *\n")
outF.write("*   This computer program includes Confidential, Proprietary Information  *\n")
outF.write("*   and is a trade secret of Cohu, Inc..  Unless otherwise agreed to in   *\n")
outF.write("*   writing by Cohu, Inc., you have no license to use or exploit this     *\n")
outF.write("*   program, and all use, disclosure, and/or reproduction is prohibited   *\n")
outF.write("*   unless authorized in writing by an officer of Cohu, Inc.              *\n")
outF.write("*   All Rights Reserved.                                                  *\n")
outF.write("\\*************************************************************************/\n")

outF.write("namespace {\n")
outF.write("\tconst int _vecData["+repr((numVec//8)*64)+"]={\n\t\t")
vecs=dpl.getIarray("Pattern.Vectors",0,0)
cacheVecs = [0 for ii in vecs]
currMask = 1
cacheIdx = 0
vecBlk = 0
for dwordVecs in vecs:
	if cacheIdx >= 48:
		cacheVecs[(vecBlk*64)+((cacheIdx//2-24)*8)+6+(cacheIdx%2)] = dwordVecs
	else:
		for chans in range(4):
			for vectors in range(8):
				if dwordVecs & 1:
					cacheVecs[(vecBlk*64)+(vectors*8)+(cacheIdx//8)] |= currMask
				dwordVecs >>= 1
			currMask <<= 1
	cacheIdx+=1
	if cacheIdx % 8 == 0:
		currMask = 1
	if cacheIdx == 64:
		cacheIdx = 0
		vecBlk+=1

vecNum=0
for oneVec in cacheVecs[0:-1]:
	outF.write("static_cast<int>("+CAP.phex(oneVec)+"), ")
	vecNum+=1
	if (vecNum%8) == 0:
		outF.write("\n\t\t")

outF.write("static_cast<int>("+CAP.phex(vecs[-1])+")\n\t};\n")
outF.write("\tCosmos::ConstArrayOfInt vecData(_vecData,"+repr((numVec//8)*64)+",false);\n")
printLabels()
outF.write("}\n")
seqs=dpl.getSarray("Pattern.SeqName",0,0)
print(seqs)
dpl.setS("Pattern.SeqName",seqs[0])
print("Sequence start=",dpl.getS("Pattern.SeqStart"))
print("Sequence end=",dpl.getS("Pattern.SeqEnd"))

