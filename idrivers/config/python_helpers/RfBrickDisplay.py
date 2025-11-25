#!/usr/bin/python3
import os, sys

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

lineLimit =100
monIds=0
doDump=0
dspCfg=0
dspNav=0

#--------------------------------------------------------------------------------------
usage = """RfBrickDisplay:

Optional Parameters:
	-monIds=Id1,Id2.. : monitors to display, =""/all, ='?' display names available
	-doDump        : Do data dump
	-dispCfg       : Display Rf configuration info
	-dispNav       : Display CAP Navigator
"""

def processMyArgs():
	global monIds
	global doDump
	global dspCfg
	global dspNav
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) != 2): 
			if (len(asplit) != 1): err = 1
			elif (cmd == "-dodump"):  doDump=1
			elif (cmd == "-dispcfg"): dspCfg=1
			elif (cmd == "-dispnav"): dspNav=1
			elif (cmd == "-monids"):  monIds="*"
			else: err = 1
		elif (cmd == "-monids"):  monIds = asplit[1].lower().split(",")
		elif (cmd == "-caphost"): pass # CAP picks this up.
		elif (cmd == "-capport"): pass # CAP picks this up.
		else: err = 1

	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
	print(usage)
	sys.exit()

import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex



#########################################################################
class MonIdMap:
	"""MonIdMap Container class used to manage and display Monitor results in a consice manner."""

	def __init__(self, monIdNames, monFlags):
		"""MonIdMap(monIdNames(arrayofString), monitorStringToMeasure)"""

		self.valMap = {}
		self.idList = []
		if not monIdNames:
			return

		doAll = 0
		for x in monFlags:
			if (x == "*"): doAll = 1
			elif x.lower() == "all": doAll = 1
			elif (x == "?"):
				print("AvailableIDs:", monIdNames)
				return

		if doAll: self.idList = monIdNames
		else:
			for x in monIdNames:
				y = x.lower()
				for z in monFlags:
					if y.find(z) >= 0:
						self.idList.append(x)
						break;

	def	prettyPrint(self, pathm):
		if not self.valMap: return   # No contents, nothing to print.

		print (self.valMap)
		return

		commIds={} # First determine common value Ids to format into a header/row display.
		for x in self.idList:
			commIds[x[:-1]] = [0,set()]
		for x in self.idList:
			i = x[:-1]
			commIds[i][0] += 1
			commIds[i][1].add(x[-1])

		grpIds=[] # Sort data into groupIds based on common data.
		for x in self.idList:
			i = x[:-1]
			numMatchs = commIds[i][0]
			while len(grpIds) <= numMatchs:
				grpIds.append(0)
			if not grpIds[numMatchs]:
				grpIds[numMatchs] = [set(commIds[i][1]),[x,]]
			else:
				grpIds[numMatchs][0] |= commIds[i][1]
				grpIds[numMatchs][1].append(x)

		printMap = [] # Assemble data into a printMap
		x = len(grpIds)-1
		while(x > 0):
			if not grpIds[x]:
				x -= 1
				continue

			hlist = [] # Next group with a common header.
			printGrp= (hlist,[])
			printMap.append(printGrp)
			if (x > 1): # Multi lines for one header
				for y in sorted(grpIds[x][0]):
					dataGrp = (y,[])
					printGrp[1].append(dataGrp)
					for z in sorted(grpIds[x][1]):
						if y == z[-1]: 
							dataGrp[1].append(self.valMap[z])
							hname = z[:-1]
							if hname not in hlist:
								hlist.append(hname)

			else: # The remaining single item Ids
				dataGrp = ['',[]]
				printGrp[1].append(dataGrp)
				for z in sorted(grpIds[x][1]):
					dataGrp[1].append(self.valMap[z])
					hlist.append(z)
			x-=1

		hstr = "== Monitors: "+pathm+" "
		print(hstr.ljust(60, '='))
		for pGrp in printMap:
			maxhitm = 0
			grpItems = len(pGrp[0])
			for x in pGrp[0]: # print header line, 10 characters per item
				if len(x) > maxhitm: maxhitm = len(x)
			if (maxhitm < 8):  maxhitm = 8
			if (maxhitm > 14): maxhitm = 14
			printLen = grpItems * (maxhitm+1)

			iPerLine = grpItems  # determine items per line
			if printLen > lineLimit:
				iPerLine = int(lineLimit / maxhitm)

			nextOffs = 0
			while nextOffs < grpItems:
				idxOffs = nextOffs
				nextOffs += iPerLine
				lineItems = iPerLine
				if nextOffs > grpItems:
					lineItems -= (nextOffs - grpItems)
				lChr=0 # leading char count
				for dItem in pGrp[1]:
					if len(dItem[0]) > lChr: lChr=len(dItem[0])
				hstr = str("").rjust(lChr)
				if len(hstr) > 0: hstr+=":"
				for x in range(lineItems): 
					hstr += ' '
					hstr += str(pGrp[0][x+idxOffs]).rjust(maxhitm)
				print(hstr)
				for dItem in pGrp[1]:
					dstr = str(dItem[0]).rjust(lChr)
					if len(dstr) > 0: dstr+=":"
					for x in range(lineItems): 
						val = dItem[1][x+idxOffs]
						prec = 5
						while val >= 10.0: 
							prec-=1
							val /= 10.0
							if (prec <= 1): break
						dstr += ' '
						dstr += '%*.*f' % (maxhitm, prec, dItem[1][x+idxOffs])
					print(dstr)
		return

#########################################################################
def getGenIdString(inCap):
	idCap = inCap.getArea("InstrId")
	r1 = inCap.requestS("IndexName")
	r2 = inCap.requestI("SlotId")
	r3 = idCap.requestS("FullName")
	r4 = idCap.requestS("PartNum")
	r5 = idCap.requestS("SerialNum")
	r6 = idCap.requestS("VRev")
	r7 = idCap.requestS("Comment")
	gstr = inCap.retrieveS(r1)
	gstr+= " Slot["+str(inCap.retrieveI(r2))+"]:"
	gstr+= idCap.retrieveS(r3)
	gstr+= ", PN# "+idCap.retrieveS(r4)
	gstr+= ", SN# "+idCap.retrieveS(r5)
	gstr+= ", VRef "+idCap.retrieveS(r6)
	gstr+= ", Comment \""+idCap.retrieveS(r7)+"\""
	return gstr


#########################################################################
#########################################################################
rfcap = TesterBus.CAP.CapArea("RFSystem")
rfOk = 0
try:
	rfcap.getSarray("Area.Id",0,0)
	rfOk = 1
except Exception as msg:
	rfOk = 0

if not rfOk:
	if 'utlrt' not in rfcap.getSarray("CAP.RootNavigator.Areas",0,0):
		print("looking for utlrt")
		try:
			addVal = navCap.getS("utlrt")	
			rfcap = TesterBus.CAP.CapArea("utlrt")		
			rfcap.setAreaName("RFSystem")
		except Exception as msg:
			rfOk = 0

if (dspNav):
	print(rfcap.getS("CAP.RootNavigator.Display"))

print("============================================================")
if (dspCfg):
	rfcap.setB("Config.Display", 1)
	print(rfcap.getS("Config.Display"))	
else:
	print(rfcap.getS("Config.Display"))
	print()

if not rfOk:
	print("**** RFSystem.Area not available with current process: ", rfcap.getS("CAP.RootNavigator.Server.Name"))
	print()
	sys.exit()

rfbase = rfcap
for a in rfbase.getSarray("Area.Id",0,0):
	rfcap = rfbase.getArea("CAP.RFSystem") # Get new cap area for area setup
	rfcap.setS("Area.Id",a)
	if dspCfg:
		print("\n============================================================")
		for b in rfcap.getIarray("Brick.Id",0,0):
			rfcap.setI("Brick.Id",b)
			print(InstrGeneric.Instrument(rfcap.getArea("Brick.Instrument")).display(), end=' ')
		for g in rfcap.getSarray("Generator.Id",0,0):
			rfcap.setS("Generator.Id",g)
			print(getGenIdString(rfcap.getArea("Generator.Instrument")))
		print("============================================================\n")

	if doDump:
		print(rfcap.getS("Area.Display"))

	if monIds:
		print("============================================================")
		for b in rfcap.getIarray("Brick.Id",0,0):
			path= a+"."+str(b)
			rfcap.setI("Brick.Id",b)
			monData = MonIdMap(rfcap.getSarray("Brick.Monitor",0,0), monIds)
			for v in monData.idList:
				rfcap.setS("Brick.Monitor",v)
				monData.valMap[v] = rfcap.getD("Brick.Monitor")
			if monData.idList: 
				monData.prettyPrint(path)

			for m in rfcap.getSarray("Module.Id",0,0):
				pathm= path+"."+m
				rfcap.setS("Module.Id",m)
				monData = MonIdMap(rfcap.getSarray("Module.Monitor",0,0), monIds)
				for v in monData.idList:
					rfcap.setS("Module.Monitor",v)
					monData.valMap[v] = rfcap.getD("Module.Monitor")
				if monData.idList: 
					monData.prettyPrint(pathm)

		for g in rfcap.getSarray("Generator.Id",0,0):
			path= a+"."+g
			rfcap.setS("Generator.Id",g)
			monData = MonIdMap(rfcap.getSarray("Generator.Monitor",0,0), monIds)
			for v in monData.idList:
				rfcap.setS("Generator.Monitor",v)
				monData.valMap[v] = rfcap.getD("Generator.Monitor")
			if monData.idList: 
				monData.prettyPrint(path)

		print("============================================================")
