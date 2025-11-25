#!/usr/bin/python3

# When running unit tests inside a nightly build,
# neither "/ltx/python" (set_os) nor "$LATEST_BUILD" has been set.
# Import the modules from the VOB:
import sys
sys.path.append("/vobs/lc-comp/core/instrument_generic/capconnect")
sys.path.append("/vobs/lc-comp/core/testerbus/capconnect")
sys.path.append("/vobs/lc-comp/cosmos/cap/area")

import InstrGeneric
from InstrGeneric import TesterBus # Make testerBus local for access.
from TesterBus import CAP # Make Cap local for access.

parser = CAP.CapArea("hw.MP1DiagPattern.Parser")

# helpful commands:
# dirs (parser)
# parser.help("*")
# parser.getAreaName()

parser.setS("File.Name", "mp1testSlot3.pat")
parser.setB("File.Clear", true)
parser.setB("File.Parallel40", false)
print("parsing file: ", parser.getS("File.Name"), " isClear=", loader.getB("File.Clear"), " isParallel40=", loader.getB("File.Parallel40"))
parser.invoke("File.Parse")

seqs = parser.getSarray("Sequence.Name", 0, 0)
print("Sequence names: ", seqs)
for seq in seqs:
  parser.setS("Sequence.Name", seq)
  print("Sequence: ", parser.getS("Sequence.Name"))
  parser.setS("Sequence.Display", "")
  print(parser.getS("Sequence.Display"))
  print("numMainSegments=", parser.getI("Sequence.MainSegments"))
  #print "".join("%x "%i for i in parser.getIarray("Sequence.MainSegments", 0, 0))
  print(parser.getIarray("Sequence.MainSegments", 0, 0))
  print("numScanSegments=", parser.getI("Sequence.ScanSegments"))
  #print "".join("%x "%i for i in parser.getIarray("Sequence.ScanSegments", 0, 0))
  print(parser.getIarray("Sequence.ScanSegments", 0, 0))

pats = parser.getSarray("Pattern.Name", 0, 0)
print("Pattern names: ", seqs)
for pat in pats:
  parser.setS("Pattern.Name", pat)
  print("Pattern: ", parser.getS("Pattern.Name"))
  parser.setS("Pattern.Display", "")
  print(parser.getS("Pattern.Display"))
  print("numPages=", parser.getI("Pattern.Vectors"))
  #print "".join("%x "%i for i in parser.getIarray("Pattern.Vectors", 0, 0))
  print(parser.getIarray("Pattern.Vectors", 0, 0))

parser.setS("IOSet.Display", "")
print(parser.getS("IOSet.Display"))
print(parser.getIarray("IOSet.Generated", 0, 0))
print(parser.getIarray("IOSet.Current", 0, 0))

ioss = parser.getSarray("IOSet.Name", 0, 0)
print("IOSet names: ", ioss)
for ios in ioss:
  parser.setS("IOSet.Name", ios)
  print("IOSet: ", parser.getS("IOSet.Name"))
  parser.setS("IOSet.Display", "")
  print(parser.getS("IOSet.Display"))
  print(parser.getIarray("IOSet.Named", 0, 0))
