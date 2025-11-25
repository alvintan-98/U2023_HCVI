#!/user/tools/Linux/bin/python

import sys, getopt, exceptions, traceback, shutil
import os, stat
#import xml.dom # interesting, but not needed.

# GX1_TCal_Gen_Pat_Support.py - support module for generating GX1 Timing Calibration Patterns
# Code commmon to both Drive and Compare Alignment Timing Cal


def hi_there():
	print "Hi!"

nCHANS_PER_NODE = 16		# constant

# internal parameters
baseAddr = 0x0000		# from where the sequencers and the patters start loading
loadAddrInc = 0x0100	# by how much they offset from each other

def printHelp(which_cal = ""):
    """Print help message."""

    sys.stderr.write(
        """
        GX1_TCal_{0:s}_Gen_Pats.py [--help] [--nFBnodes] 

        [ -h   | --help ]         - Prints this help message
        [ -n # | --nFBnodes= #]   - number of FB nodes used per board;
                                    Must be between 1 and 12.
                                    Use 12 for a full board: 12 x 16 = 192 channels.
                                    !IMPORTANT! Use 3 for the SPEARlette:
                                        => 3 x 16 = 48 channels
	If the number of FB nodes used is less than 12, FB nodes will be filled from channel 0. 
	E.g., if nFBnodes == 5, there will be 5 x 16 = 60 channels per board and:
	 -  the first segment will have 4 FB nodes
	 -  the second segment will have 1 FB node
	 -  the third segment will have none.
	So for the SPEARlette, there will be only 3 nodes, all on segment 1.
	""".format(which_cal))


def DoCommandLineOptions(which_cal = ""):
	global nFBnodes
	# Get command line options using 'getopt' object.
	try:
		opts, args = getopt.getopt(
			sys.argv[1:], "hn:",				# no required options
			["help", "nFBnodes="])
	except getopt.GetoptError:
		printHelp("Drv")
		sys.exit(2);

	# If no command line options specified, print help message.
	if not opts:
		printHelp("which_cal")
		sys.exit(0)

	#print "opts:", opts
	#print "args:", args

	# Process command line options.
	##### nFBnodes = 12 # default value
	# for opt, arg in opts:
	for opt, arg in opts:
		if opt in ("-h", "--help"):
			printHelp("which_cal")
			sys.exit(0)
		elif opt in ("-n", "--nFBnodes"):
			nFBnodes = arg
			# Check range
			nFBnodes = int(nFBnodes)	# convert string input to a proper int
			if not (nFBnodes in range(0+1,12+1) ):
				print "ERROR: number of FB nodes not in the range between 1,12 inclusive; got ", nFBnodes	
				sys.exit(-1)
		# print "nFBnodes: ", nFBnodes	# DEBUG
	global FILE
	if (which_cal == "Drv"):
		FILE = open('GX1_TCal_DriveAlignment_Patterns.xml', 'w')
	elif (which_cal == "Cmp"):
		FILE = open('GX1_TCal_CompareAlignment_Patterns.xml', 'w')
	else:
		print "ERROR: Cannot determine which file to open"
		sys.exit(-1)
			
def doCalculations():
# Calculate number of FB nodes in eachs segment, 1 thru 3
	global lastChan, nFullSegments,sizeResidualSegment  
	FBnodesPerSegment = [0,0,0]
	lastChan = [-1,-1,-1]
	nFullSegments = nFBnodes / 4
	sizeResidualSegment = nFBnodes % 4

	remainingNodes = nFBnodes 
	for segIdx in range(nFullSegments):
		FBnodesPerSegment[segIdx] = 4
		lastChan[segIdx] = 63
	if (sizeResidualSegment != 0):
		FBnodesPerSegment[nFullSegments] = sizeResidualSegment
		lastChan[nFullSegments] = sizeResidualSegment * nCHANS_PER_NODE - 1

	nChans = nFBnodes * nCHANS_PER_NODE
	print "number of TCal Finger Board nodes used.. ", nFBnodes
	print "number of channels per board............ ", nChans
	print "FB nodes per segments 1,2,3............. ", FBnodesPerSegment
	print "number of full segments................. ", nFullSegments
	print "size of residual segment................ ", sizeResidualSegment
	print "last channel............................ ", lastChan

# skipping seqTemplate

# Compare cal is different (a little)
def doSequences(seqTemplate="", edgeTitle = "", edgeType = ""):
	FILE.write("""

	<!-- ************ {0:s} {1:s} Sequencers ************ -->
	""".format(edgeTitle, edgeType))
	global baseAddr, loadAddrInc
	for N in range(0, 16):
		sequence = seqTemplate.format(edgeType, N, baseAddr)
		FILE.write(sequence)
		baseAddr += loadAddrInc

# 	The KAP pattern does need any looping construct: it naturally loops by itself.
#	This KAP pattern loops by itself for exactly 8 vectors per loop.
#	It must have its own dedicated time set, viz, TS0, since its markers cannot be written to while its
#	running
#	7/24/2014 - Tim A says this must be 128 (= 8 x 16) vectors long, not 16, because StgPat looks too far
#	ahead; 
kapTemplate = """
<Pattern Name="KAP_Pat" Type="KAP" TS="0" LoadAddress="{3:#06x}" Segment="{0:1d}-{1:1d}" >
	<Pattrec Label="begin_KAP"
			 Vector="[X]{2:d}"/>   <!-- 1 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 2 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 3 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 4 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 5 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 6 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 7 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 8 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 9 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 10 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 11 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 12 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 13 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 14 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 15 of 16 -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>

	<Pattrec Vector="[X]{2:d}"/>   <!-- 16 of 16 == Total of 16 x 8 = 128 vectors -->
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Vector="[X]{2:d}"/>
	<Pattrec Label="end_KAP"
			 Vector="[X]{2:d}"/>
</Pattern>
"""
# {0} = first segment number
# {1} = last segment number
# {2} = *number* of channels in this segment
# {3} = load address

theFormatPaletteTemplate = """
<!-- vector symbol 'M' is used in falling Clock Mode only 
	vector symbol 'V' is used in Clock Mode only as the background data for rising and falling
-->
<Palette HwType="GX1" Segment="{0:1d}-{1:1d}" >
	<Format Chans="0-{2:d}" >
		<FS2 TGData="1" TGIO="0" Exp="1" Mask="1" />  <!-- symbol 'M' --> 
		<FS3 TGData="0" TGIO="0" Exp="0" Mask="1" />  <!-- symbol 'V' like 'X' but with data zero --> 
	</Format>
</Palette>
"""
# {0} = first segment number
# {1} = last segment number
# {2} = last channel number in this segment (typically 63)

# skipping patTemplate

vecTemplate = """ Vector="[{0:s}]{1:1d}" """			
# {0} = 16 channels of vector data
# {1} = number of FB nodes in current segment; max (typical) == 4

# Walk the marker across the vector's background

# across each pin in an FB node,
# storing them into vectors for each FB 16 nodes
def walkPatternIn8PinGrp(marker='', background='', vectors=[]):
	for node in range(0, 16): 		# number of FB nodes 
		vector = ""
		for pin in range(0, 16):	# number of pins per FB node
			if node < 8:
				if pin < 8:
					vector += marker	# walking a pin at a time
				else:
					vector += background
			else:
				if pin > 7:
					vector += marker	# walking a pin at a time
				else:
					vector += background     
			if not( ((pin % 4) + 1) % 4 ):  # add a column space
				vector += " "
		# print vector
		vectors.append(vector)
	# print " "

# across each pin in an FB node,
# storing them into vectors for each FB 16 nodes
def walkPattern(marker='', background='', vectors=[]):
	for node in range(0, 16): 		# number of FB nodes 
		vector = ""
		for pin in range(0, 16):	# number of pins per FB node
			if pin == node:
				vector += marker	# walking a pin at a time
			else:
				vector += background
			if not( ((pin % 4) + 1) % 4 ):  # add a column space
				vector += " "
		# print vector
		vectors.append(vector)
	# print ""

# Walk the marker across the vector's background
# across each pin *group* (8 channels = 1 SPEAR) in an FB node,
# storing them into vectors for each FB 16 nodes
def walkPinGrpPattern(marker='', background='', vectors=[]):
	for node in range(0, 16): 		# number of FB nodes 
		vector = ""
		for pin in range(0, 16):	# number of pins per FB node
			if node < 8 :			# walking a pin *group* at a time.
				if pin < 8:
					vector += marker
				else:
					vector += background
			else:
				if pin < 8:
					vector += background
				else:
					vector += marker
			if not( ((pin % 4) + 1) % 4 ):  # add a column space
				vector += " "
		# print vector
		vectors.append(vector)
	# print ""

def doPatternsOneSeg(patTemplate = "", edgeType = "", cycle0Vectors = [], cycle1Vectors = [], cycleXVectors = [], firstSeg = 1, lastSeg = 3, nFBnodes = 4, timeSetA = 0, timeSetB = 0):
	global baseAddr, loadAddrInc
	for N in range(0, 16):
		cycle0Vector = vecTemplate.format(cycle0Vectors[N], nFBnodes, timeSetA, timeSetB )
		cycle1Vector = vecTemplate.format(cycle1Vectors[N], nFBnodes, timeSetA, timeSetB)
		if (cycleXVectors != []):
			cycleXVector = vecTemplate.format(cycleXVectors[N], nFBnodes, timeSetA, timeSetB )
		# print cycle0Vector
		# print cycle1Vector
		# print cycleXVector
		if (cycleXVectors != []):
			pat = patTemplate.format(edgeType, N, baseAddr, cycle0Vector, cycle1Vector, cycleXVector, firstSeg, lastSeg, timeSetA, timeSetB)
		else:
			pat = patTemplate.format(edgeType, N, baseAddr, cycle0Vector, cycle1Vector,               firstSeg, lastSeg, timeSetA, timeSetB)
		FILE.write(pat)
		baseAddr += loadAddrInc

def doPatterns(patTemplate = "", edgeType = "", cycle0Vectors = [], cycle1Vectors = [], cycleXVectors = [], timeSetA=0, timeSetB=0):
	# Do complete segments
	if (nFullSegments != 0):
		doPatternsOneSeg(patTemplate, edgeType,cycle0Vectors,cycle1Vectors,cycleXVectors, 1,               nFullSegments,   4                  , timeSetA, timeSetB)
	# and any incomplete segment
	if (sizeResidualSegment != 0):
		doPatternsOneSeg(patTemplate, edgeType,cycle0Vectors,cycle1Vectors,cycleXVectors, nFullSegments+1, nFullSegments+1, sizeResidualSegment, timeSetA, timeSetB)

# Note: Time Sets do not have a load address
def doTimeSets(timingTemplate = ""):
	# Do complete segments
	if (nFullSegments != 0):
		timing = timingTemplate.format(1,               nFullSegments,   63,                     )
		FILE.write(timing)
	# and any incomplete segment
	if (sizeResidualSegment != 0):
		timing = timingTemplate.format(nFullSegments+1, nFullSegments+1, lastChan[nFullSegments] )
		FILE.write(timing)

KAP_LoadAddress = 0xFFF00
# Note: The KAP *does* have a load address

def doKAP():
	global KAP_LoadAddress
	FILE.write("""
	<!-- ***************** KAP ****************** See NOTE_KAP -->

	""")
	# Do complete segments
	if (nFullSegments != 0):
		kap = kapTemplate.format(1,               nFullSegments,   63 + 1                     , KAP_LoadAddress)
		FILE.write(kap)
		KAP_LoadAddress += loadAddrInc
	# and any incomplete segment
	if (sizeResidualSegment != 0):
		kap = kapTemplate.format(nFullSegments+1, nFullSegments+1, lastChan[nFullSegments] + 1, KAP_LoadAddress)
		FILE.write(kap)
		KAP_LoadAddress += loadAddrInc

def doTheFormatPalette():
	FILE.write("""
	<!-- ***************** Format Pallet Set ******************  -->

	""")
	# Do complete segments
	if (nFullSegments != 0):
		palette = theFormatPaletteTemplate.format(1,               nFullSegments,   63                     )
		FILE.write(palette)
	# and any incomplete segment
	if (sizeResidualSegment != 0):
		palette = theFormatPaletteTemplate.format(nFullSegments+1, nFullSegments+1, lastChan[nFullSegments])
		FILE.write(palette)

