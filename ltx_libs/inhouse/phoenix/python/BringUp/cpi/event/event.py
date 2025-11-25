#! /usr/bin/python
import sys, getopt, traceback, os, string, time, re
from stat import *

PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../../utils")
sys.path.append(UTIL_PATH)
import InstrSlot

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

__processTHCTL = True

if __processTHCTL :
    try:
        #print (sys.path)
        import InstrGeneric
        import THCTL
        import PHX_DADAPTER
        import PHX_XADAPTER
        from InstrGeneric import TesterBus
        from TesterBus import CAP
        #print ("OK OK")

    except:
        print ("Can't find import files")
        sys.exit(1)


#--------------------Variables Block---------------
# Gui Mode Indicator
GUImode = False

global __selectedHwSlot, __userSelectedSlot, __selectedSegment, __userSelectedIMA
global __selectedCpin, __selectedCpid, __selectedCpix
global s0, s1, s2, ds0, ds1, xs0, xs1
global slotLst
global slotNameId
global instIdName
global regAddrNameMap
global Evsw_Segment

regAddrNameMap= {}

__selectedHwSlot = 30
__userSelectedSlot = 20
__selectedSegment = 1
__selectedCpid = 0
__selectedCpix = 0
__selectedCpin = 0
__userSelectedIMA = 0

#Instrument Resource and Object Definition
Thctl_Reg    = None
Evsw_Segment = THCTL.SEG1.EVS
instrThctl   = None



if __processTHCTL :

    reg0 = TesterBus.Register()
    reg     = TesterBus.Register()


    s0 = THCTL.SEG0.CPIN  # make shortcut to register
    s1 = THCTL.SEG1.CPIN  # make shortcut to register
    s2 = THCTL.SEG2.CPIN  # make shortcut to register
    ds0 = PHX_DADAPTER.SEG0.CPID
    ds1 = PHX_DADAPTER.SEG1.CPID
    xs0 = PHX_XADAPTER.SEG0.CPIX
    xs1 = PHX_XADAPTER.SEG1.CPIX

    instrRsrc = TesterBus.Resource("AllSystemResources")
    slotLst = instrRsrc.listSlots()

    ima0Rsrc = TesterBus.Resource("IMA0_ActiveEvsSlots")
    ima0SlotLst = ima0Rsrc.listSlots()

    if('Slot62' in TesterBus.Resource("AllSystemResources").listSlots()):
        ima1Rsrc = TesterBus.Resource("IMA1_ActiveEvsSlots")
        ima1SlotLst = ima1Rsrc.listSlots()
    
    slotNameId = {}
    instIdName = {}
    for slotName in slotLst:
        instrRsrc = TesterBus.Resource(slotName)
        instrObj = instrRsrc.getInstrument()
        slotId = instrObj.getSlotId()
        instrName = instrObj.getName()
        slotNameId[slotName] = slotId 
        instIdName[slotId] = instrName

#################################################################
##### find THCTL slots


def findSlots() :

    retLst = []
    for lst in InstrSlot.slotIdName.values() :
        retLst.append(lst[0] + "." + lst[1])

    return retLst

isSlotSet = False
isSegSet  = False

global lastError
lastError = ''

segEvmapScrn = {
              1: [ ['Alias','Description',['Value'] ],
                     ['[SLOT]', 'Slot',['-','-'] ],
                     ['[SEG]', '(Seg1/Seg 2) 1/2', ['-'] ] ] }

__slotTxt = segEvmapScrn[1][1][2]     # Slot value
__memSegTxt = segEvmapScrn[1][2][2]   # Segment value

errMsg = ''
#---Dictionaries for GUI---
# Don't show key in GUI
slx_mem_dict       = dict()
sox_mem_dict       = dict()
sox_th_mem_dict    = dict()
lnk_stat_mem_dict  = dict()
seg_evmap_mem_dict = dict()


# Utility functions
def toInt(arg):
    if(re.match("^0x[0-9a-f]+$",arg) != None):
        return int(arg,16)
    elif(re.match("^[0]+b[0-1]+$",arg) != None):
        bin_arg = arg.replace("0b","")
        bin_arg = bin_arg.replace("b","")
        return int(bin_arg,2)
    elif(re.match("^[0-9]+$",arg)):
        return int(arg,10)
    elif(re.match("^[a-zA-Z]{1,1}$",arg)):
        return ord(arg)
    else:
        return -1

# Clear functions for dictionaries
def clearSlxMemDict():
    global slx_mem_dict
    slx_mem_dict.clear()

    for i in range(64):        
        slx_mem_dict[i] = [str(i), "-","-","-"]

def clearSoxMemDict():
    global sox_mem_dict
    sox_mem_dict.clear()

    if __userSelectedIMA == 0:
        imaSlotLst = ima0SlotLst
    else:
        imaSlotLst = ima1SlotLst
    for slotId in imaSlotLst:
        if slotId in range(64):        
            sox_mem_dict[slotId] = [str(slotId), "-","-","-","-","-","-","-","-","-","-","-","-","-","-","-","-"]

def clearSoxThMemDict():
    global sox_th_mem_dict
    sox_th_mem_dict.clear()

    sox_th_mem_dict[0] = ["-"]

def clearSegEvmapMemDict():
    global seg_evmap_mem_dict
    seg_evmap_mem_dict.clear()

    
    if __userSelectedIMA == 0:
        imaSlotLst = ima0SlotLst
    else:
        imaSlotLst = ima1SlotLst
    i = 0
    for slotName in imaSlotLst:
        slotId = slotNameId[slotName]
        if slotId in range(63):
            seg_evmap_mem_dict[i*2]   = [str(slotId), "-", "-","-","-","-","-","-","-","-","-","-","-","-","-","-","-","-"] # seg1 EVMAP
            seg_evmap_mem_dict[i*2+1] = [str(slotId), "-", "-","-","-","-","-","-","-","-","-","-","-","-","-","-","-","-"] # seg2 EVMAP
            i=i+1
            
def clearLnkStatMemDict():
    global lnk_stat_mem_dict
    lnk_stat_mem_dict.clear()

    if __userSelectedIMA == 0:
        imaSlotLst = ima0SlotLst
    else:
        imaSlotLst = ima1SlotLst
        
    for slotName in imaSlotLst:
        slotId = slotNameId[slotName]
        if slotId in range(64):
            lnk_stat_mem_dict[slotId] = [str(slotId), "-"," ","-","-"]            
            

def clearAll():
    clearSlxMemDict()
    clearSoxMemDict()
    clearSegEvmapMemDict()
    clearLnkStatMemDict()
    clearSoxThMemDict()


#--- End of Dictionaries---


#------------------- Utilities -------------------

# This function refresh all dictionaries content
def refresh():
    getSeg()
    getSlxMem()
    getSoxMem()
    getSoxThData()
    getLnkStatMem()
    getSegEvmapMem()


# This function prints all dictionaries, it is used in console version
def dumpValues():
    printDict(slx_mem_dict)
    printDict(sox_mem_dict)
    printDict(lnk_stat_mem_dict)
    printDict(seg_evmap_mem_dict)
    printDict(sox_th_mem_dict)


# This utility prints dictionary, it is used in console version
def printDict(dct):
    keys = dct.keys()
    keys.sort()
    for key in keys:
        print (dct[key])

def printError(errStr):
    globals()["lastError"] = errStr
    if not GUImode:
        print (errStr)

def getLastError():
    return globals()["lastError"]

def checkSlot():
    global isSlotSet
    if(not isSlotSet):
        printError("ERROR: Set the slot first")
        return False

    return True

def checkSeg():
    global isSegSet
    if(not isSegSet):
        printError("ERROR: Set the segment first")
        return False

    return True

def checkState():
    if(checkSeg()):
        return True

    return False

def pBHex(buf,id):
    var = CAP.phex(buf.retrieveRead(id))
    return var

def toHex(var):
    var_str = re.sub("[lL]","",hex(var))
    return var_str

def evsSetRsrc(rsrcName="NullResourceGroup"):
    rsrc = TesterBus.Resource(rsrcName)
    Thctl_Reg.setResource(rsrc)
    return True


def evsCreateRsrcGroup(rsrcName, rsrcNameArr):
    rsrc = TesterBus.Resource("NullResourceGroup")
    rsrc.createResourceGroup(rsrcName, rsrcNameArr)
    return True


#----------------End Utilities -------------------

#-------------------------------------------------
#
#                Get Functions
#
#-------------------------------------------------
# Reading data for 'EVSW Src selection' table
def getSlxMem():

    clearSlxMemDict()
    global slx_mem_dict
    
    Thctl_Reg.write (Evsw_Segment.SL_EVNT_P, 0x0)
    Thctl_Reg.write (Evsw_Segment.MR_EVNT_P, 0x0)
    for slx_num in range(64):            
        sl_data = Thctl_Reg.read (Evsw_Segment.SL_EVNT)
        if (slx_num%16 == 0):
            mr_data = Thctl_Reg.read (Evsw_Segment.MR_EVNT)
            
        slx_mem_dict[slx_num] = [str(slx_num),str(((sl_data >> 3) & 0x1F)), str(sl_data & 0x7), str((mr_data >> (slx_num*2)%32) & 0x1)] # [slx#, slot,evnt,th]

    return slx_mem_dict

# Reading data for 'SLOT Event Crosspoint' table
def getSoxMem():

    clearSoxMemDict()
    global sox_mem_dict

    if __userSelectedIMA == 0:
        imaSlotLst = ima0SlotLst
    else:
        imaSlotLst = ima1SlotLst

    for slotName in imaSlotLst:
        slotId = slotNameId[slotName]
        if slotId in range(63):
            if (slotId == 30):
                evsSetRsrc("EVSIMA0_THCTL_CPIN")
            elif (slotId == 62):
                evsSetRsrc("EVSIMA1_THCTL_CPIN")
            elif slotId in range(20):
                if ("VTMC" in instrObj.listModules()):
                    if (slotId > 4 ) :
                        slotId = 4
                evsSetRsrc("EVSIMA0_SLOT"+str(slotId))
            elif slotId in range(32,52):
                slot = slotId - 32
                if ("VTMC" in instrObj.listModules()):
                    if (slotId > 4 ) :
                        slotId = 4
                evsSetRsrc("EVSIMA1_SLOT"+str(slot))
            Thctl_Reg.write(Evsw_Segment.SLT_EVNT_P, Evsw_Segment.SLT_EVNT_P_ADR_WE | (0x0 & Evsw_Segment.SLT_EVNT_P_ADR))
            sox_ev = ["-","-","-","-","-","-","-","-"]
            slt_evnt_en = ["-","-","-","-","-","-","-","-"]
            rdata = 0x0
            f0m0  = 0x0
            f0m1  = 0x0
            f1m0  = 0x0
            f1m1  = 0x0
            for i in range(8):
                rdata = Thctl_Reg.read(Evsw_Segment.SLT_EVNT)
                sox_ev[i] = (rdata & Evsw_Segment.SLT_EVNT_SEL) >> Evsw_Segment.SLT_EVNT_SEL_OFFSET
                slt_evnt_en[i] = (rdata & Evsw_Segment.SLT_EVNT_EN) >> Evsw_Segment.SLT_EVNT_EN_OFFSET
            f0m0 = Thctl_Reg.read(Evsw_Segment.F0_MASK0) & 0xFFFFF
            f0m1 = Thctl_Reg.read(Evsw_Segment.F0_MASK1) & 0xFFFFF
            f1m0 = Thctl_Reg.read(Evsw_Segment.F1_MASK0) & 0xFFFFF
            f1m1 = Thctl_Reg.read(Evsw_Segment.F1_MASK1) & 0xFFFFF
            sox_mem_dict[slotId] = [str(slotId),\
                                    str(sox_ev[0])+","+str(slt_evnt_en[0]),\
                                    str(sox_ev[1])+","+str(slt_evnt_en[1]),\
                                    str(sox_ev[2])+","+str(slt_evnt_en[2]),\
                                    str(sox_ev[3])+","+str(slt_evnt_en[3]),\
                                    str(sox_ev[4])+","+str(slt_evnt_en[4]),\
                                    str(sox_ev[5])+","+str(slt_evnt_en[5]),\
                                    str(sox_ev[6])+","+str(slt_evnt_en[6]),\
                                    str(sox_ev[7])+","+str(slt_evnt_en[7]),\
                                    toHex(f1m1),\
                                    toHex(f1m0),\
                                    toHex(f0m1),\
                                    toHex(f0m0)]

    return sox_mem_dict

# Reading data for 'Segment select' table
def getSoxThData():

    clearSoxThMemDict()
    global sox_th_mem_dict

    rdata = Thctl_Reg.read(Evsw_Segment.EV_STAT)
    sox_th_mem_dict[0] = str((rdata & Evsw_Segment.EV_STAT_SLAVE) >> Evsw_Segment.EV_STAT_SLAVE_OFFSET) 

    return sox_th_mem_dict


# Reading data for 'Segment Event Map Input/Output' table
def getSegEvmapMem():

    clearSegEvmapMemDict()
    global seg_evmap_mem_dict
    global s1,s2,ds1,xs1
    
    seg_evmap_dict = {}
    for i in range(64):
        seg_evmap_dict[i] = [[str(i), "seg1", "-","-","-","-","-","-","-","-","-","-","-","-","-","-","-","-"],\
                             [str(i), "seg2", "-","-","-","-","-","-","-","-","-","-","-","-","-","-","-","-"]]
    if __userSelectedIMA == 0:
        imaSlotLst = ima0SlotLst
    else:
        imaSlotLst = ima1SlotLst

    s=0
    for slotName in imaSlotLst:
        slotId = slotNameId[slotName]
        if slotId in range(63):
            instrRsrc = TesterBus.Resource(slotName)
            instrObj = instrRsrc.getInstrument()
            busLst = instrObj.listRegisterBuss()
            reg = TesterBus.Register()
            seg1_evmap = ["-","-","-","-","-","-","-","-","-","-","-","-","-","-","-","-"]
            seg2_evmap = ["-","-","-","-","-","-","-","-","-","-","-","-","-","-","-","-"]
            if ("Seg1" in busLst):
                reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
                #print (" Line 422 instrObj.listModules() =   ", instrObj.listModules())
                if ("CPIn" in instrObj.listModules()):
                    seg = s1
                elif ("CPId" in instrObj.listModules()):
                    seg = ds1
                elif ("CPIx" in instrObj.listModules()):
                    seg = xs1
                else:
                    seg = s1
                i = 0
                for out in range(2):
                    for seg_ev in range(8):
                        reg.write(seg.EVMAP, seg.EVMAP_PTR_WE | (out << seg.EVMAP_OUT_OFFSET) | (seg_ev << seg.EVMAP_PTR_OFFSET))
                        rdata = reg.read(seg.EVMAP)
                        slt_ev = ((rdata & seg.EVMAP_EV) >> seg.EVMAP_EV_OFFSET)
                        seg1_evmap[i] = str(slt_ev)
                        i=i+1
                seg_evmap_dict[slotId][0] = [str(slotId), "seg1"]
                seg_evmap_dict[slotId][0].extend(seg1_evmap)
                seg_evmap_mem_dict[s*2]   = seg_evmap_dict[slotId][0]
                
            if ("Seg2" in busLst):
                reg.setRegisterBus(instrObj.getRegisterBus("Seg2"))
                #print (" Line 443 instrObj.listModules() =   ", instrObj.listModules())
                if ("CPIn" in instrObj.listModules()):
                    seg = s2
                elif ("VTMC_SDU" in instrObj.listModules()):
                    seg = s2
                i = 0
                for out in range(2):
                    for seg_ev in range(8):
                        reg.write(seg.EVMAP, seg.EVMAP_PTR_WE | (out << seg.EVMAP_OUT_OFFSET) | (seg_ev << seg.EVMAP_PTR_OFFSET))
                        rdata = reg.read(seg.EVMAP)
                        slt_ev = ((rdata & seg.EVMAP_EV) >> seg.EVMAP_EV_OFFSET)
                        seg2_evmap[i] = str(slt_ev)
                        i=i+1
                seg_evmap_dict[slotId][1] = [str(slotId), "seg2"]
                seg_evmap_dict[slotId][1].extend(seg2_evmap)
                seg_evmap_mem_dict[s*2+1] = seg_evmap_dict[slotId][1]
            
            #Increment the seg_evmap_mem_dict index
            s=s+1
                
    return seg_evmap_mem_dict

# Reading data for 'SLOT Link status' table
def getLnkStatMem():

    clearLnkStatMemDict()
    global lnk_stat_mem_dict
    global slotNameId, slotLst, instIdName

    srx_slot   = Thctl_Reg.read(Evsw_Segment.SRX_SLOT)
    srx_phyup  = Thctl_Reg.read(Evsw_Segment.SRX_PHYUP)
    srx_lnkerr = Thctl_Reg.read(Evsw_Segment.SRX_ERR)

    ima_csr0   = Thctl_Reg.read(Evsw_Segment.IMA_CSR0)
    ima_phyup  = (ima_csr0 & Evsw_Segment.IMA_CSR0_PHYUP) >> Evsw_Segment.IMA_CSR0_PHYUP_OFFSET
    ima_lnkerr = (ima_csr0 & Evsw_Segment.IMA_CSR0_LNKERR) >> Evsw_Segment.IMA_CSR0_LNKERR_OFFSET

    if __userSelectedIMA == 0:
        imaSlotLst = ima0SlotLst
    else:
        imaSlotLst = ima1SlotLst

    for slotName in imaSlotLst:
        slotId = slotNameId[slotName]
        if slotId in range(64):                
            if (slotId == 31 or slotId ==63):
                lnk_stat_mem_dict[slotId] = [str(slotId),\
                                 str(ima_phyup),\
                                 "N/A",\
                                 str(ima_lnkerr),\
                                 str(instIdName[slotId])]
            else:

                if (int(slotId) == 30):
                    slot = 20
                elif (int(slotId) == 62):
                    slot = 52 - 32
                elif int(slotId) in range(20):
                    slot = slotId
                elif int(slotId) in range(32,52):
                    slot = slotId%32

                lnk_stat_mem_dict[slotId] = [str(slotId), \
                                 str((srx_phyup >> slot) & 0x1),\
                                 str((srx_slot >> slot) & 0x1),\
                                 str((srx_lnkerr >> slot) & 0x1),\
                                 str(instIdName[slotId])]
                
    return lnk_stat_mem_dict

def getSlot():

    # pass over all available segs and store register Addr/Name
    #               for each segment:
    #                   registers
    #segIdName     = {segId:segName,...}
    #                { segment index : segment name,...}
    #segIdFuncName = {segId:segFuncList,...}
    #                {segment index : segment function list,...}
    #segIdFuncAddr = {segId:segAddrList,...}
    #                {segment index : segment address list,...}
    #
    #segNameId     = {slotName+segName:segId,...}
    #
    ret = True
    global __isSeg0Error,errMsg, regAddrNameMap, __selectedHwSlot
    global reg0, reg
    global __selectedSegment
    global instrRes
    global instrObj
    global __selectedCpin
    global __selectedCpid
    global __selectedCpix
    global s1
    global s2
    global xs1
    global ds1
    global seg

    instrRsrc = TesterBus.Resource("AllSystemResources")
    slotLst = instrRsrc.listSlots()
    slotName = 'Slot' + str(int(__selectedHwSlot))
    segIdName = {}
    segIdFuncName = {}
    segIdFuncAddr = {}
    segNameId = {}
    slotIdSeg = {}
    if slotName in slotLst :
        instrRsrc = TesterBus.Resource(slotName)
        instrObj = instrRsrc.getInstrument()
        busLst = instrObj.listRegisterBuss()
        reg0 = TesterBus.Register()

        __selectedCpid = 0
        __selectedCpix = 0
        __selectedCpin = 0
        if 'Seg0' in busLst:
            __isSeg0Error = False
            reg0.setRegisterBus(instrObj.getRegisterBus("Seg0"))
            __selectedSegment = 1

            if ("CPIn" in instrObj.listModules()):
                __selectedCpin = 1
                seg = s1
            elif ("CPId" in instrObj.listModules()):
                __selectedCpid = 1
                seg = ds1
            elif ("CPIx" in instrObj.listModules()):
                __selectedCpix = 1
                seg = xs1
            else:
                errMsg = 'CPI not found in Instrument'
                ret = False

            ret = True

        else:
            __isSeg0Error = True
            errMsg = 'Seg0 is absent for the slot ' + str(int(__selectedHwSlot))
            ret = False
            
        __slotTxt[0] = int(__userSelectedSlot)
        __slotTxt[1] = instrObj.getName()

        if len(busLst) > 0 and busLst[0] != '<NULL>' and busLst[0] != '0':
            segIdLst = []
            for bus in busLst :
                regBus = instrObj.getRegisterBus(bus)
                rBusId = regBus.getId()
                segIdLst.append(rBusId)
                rBusName = regBus.getName()
                segIdName[rBusId] = bus
                segNameId[slotName + bus] = rBusId
                segmentReg = TesterBus.Register()
                busReg = instrObj.getRegisterBus(bus)
                segmentReg.setRegisterBus(busReg)
                segIdFuncName[rBusId] = segmentReg.listFuncNames()
                segIdFuncAddr[rBusId] = segmentReg.listFuncAddr()

            slotId = int(__selectedHwSlot)
            slotIdSeg[slotId] = segIdLst

        instr_slot = int(__selectedHwSlot)
        segLst = slotIdSeg[instr_slot]
        #print (segLst)
        for i in  range(len(segLst)) :
            id = segLst[i]
            name = segIdName[id]
            #print ("Segment number:" , i, "Id:", id, "Name:", name)

        for i in range(3):
            segNum = i
            segId = segLst[segNum]
            regNameLst = segIdFuncName[segId]
            regAddrLst = segIdFuncAddr[segId]
            regAddrNameMap[segNum] = {}
            for i in range(len(regAddrLst)):
                regAddrNameMap[segNum][regAddrLst[i]] = regNameLst[i]
    else:
        errMsg = slotName + ' is empty'
        __isSeg0Error = True
        __slotTxt[0] = int(__userSelectedSlot)
        __slotTxt[1] = ''
        
        ret = False

    if ret:
        setSeg(__selectedSegment)

    return ret

def getSeg():
    #if ((__selectedSegment == 1) or (__selectedCpid == 1) or (__selectedCpix == 1)):
    if __selectedSegment == 1:
        __memSegTxt[0] = '1'
    else :
        __memSegTxt[0] = '2'
    return segEvmapScrn[1][1]
#-------------------------------------------------
#
#                End Get Functions
#
#-------------------------------------------------

#-------------------------------------------------
#
#                Set Functions
#
#-------------------------------------------------

# set the source slot and event number to drive the slave event line
# Normalize the slot number to 0 for the other IMAs
def setSlxEvntSrc(slx_num, slotId, evnt):
    if(not checkSlot()):
        return False
    
    if (int(slotId) == 30):
        slot = 20
    elif (int(slotId) == 62):
        slot = 52 - 32
    elif int(slotId) in range(20):
        slot = slotId
    elif int(slotId) in range(32,52):
        slot = slotId%32

    Thctl_Reg.write (Evsw_Segment.SL_EVNT_P, slx_num )
    Thctl_Reg.write (Evsw_Segment.SL_EVNT,   ((evnt + slot*8) << Evsw_Segment.SL_EVNT_SEL_OFFSET) & Evsw_Segment.SL_EVNT_SEL)

    getSlxMem()
    return True

# set the fail mask AND/OR Tree
def setSoxFailMsk(FMskId, slotId, failMsk):
    if (int(slotId) == 30):
        evsSetRsrc("EVSIMA0_THCTL_CPIN")
    elif (int(slotId) == 62):
        evsSetRsrc("EVSIMA1_THCTL_CPIN")
    elif slotId in range(20):
        if ("VTMC" in instrObj.listModules()):
            if (slotId > 4 ) :
                slotId = 4
        evsSetRsrc("EVSIMA0_SLOT"+str(slotId))
    elif slotId in range(32,52):
        slot = slotId%32
        if ("VTMC" in instrObj.listModules()):
            if (slotId > 4 ) :
                slotId = 4
        evsSetRsrc("EVSIMA1_SLOT"+str(slot))
            
    fmskAdr = vars(Evsw_Segment)[FMskId]
    Thctl_Reg.write(fmskAdr, failMsk)
    
    getSoxMem()
    return True

# set the slot event selection line
def setSoxEvntSrc(slotId,slt_evnt, sox_ev,slt_evnt_en):

    if (int(slotId) == 30):
        evsSetRsrc("EVSIMA0_THCTL_CPIN")
    elif (int(slotId) == 62):
        evsSetRsrc("EVSIMA1_THCTL_CPIN")
    elif slotId in range(20):
        if ("VTMC" in instrObj.listModules()):
            if (slotId > 4 ) :
                slotId = 4
        evsSetRsrc("EVSIMA0_SLOT"+str(slotId))
    elif slotId in range(32,52):
        slot = slotId%32
        if ("VTMC" in instrObj.listModules()):
            if (slotId > 4 ) :
                slotId = 4
        evsSetRsrc("EVSIMA1_SLOT"+str(slot))

        
    Thctl_Reg.write(Evsw_Segment.SLT_EVNT_P, Evsw_Segment.SLT_EVNT_P_ADR_WE | (slt_evnt & Evsw_Segment.SLT_EVNT_P_ADR))
    Thctl_Reg.write(Evsw_Segment.SLT_EVNT, (slt_evnt_en << Evsw_Segment.SLT_EVNT_EN_OFFSET) | (sox_ev << Evsw_Segment.SLT_EVNT_SEL_OFFSET))
    
    getSoxMem()
    return True

# set the slot Link Enable
def setSrxSlotLnkEn(slotId, en):
    if(not checkSlot()):
        return False

    if (int(slotId) == 30):
        slot = 20
    elif (int(slotId) == 62):
        slot = 52 - 32
    elif int(slotId) in range(20):
        slot = slotId
    elif int(slotId) in range(32,52):
        slot = slotId%32

    # use read modify write to set the LNKEN bit.
    rd = Thctl_Reg.read(Evsw_Segment.SRX_SLOT)
    if (en):
        Thctl_Reg.write(Evsw_Segment.SRX_SLOT, rd | ((1 << slot) & Evsw_Segment.SRX_SLOT_EN))
    else:
        Thctl_Reg.write(Evsw_Segment.SRX_SLOT, rd & (~((1 << slot) & Evsw_Segment.SRX_SLOT_EN)))
    
    getLnkStatMem()
    return True

# set the Master Event crosspoint mux. Select between local or IMA slave event input    
# th_slv = 0, selects the local slave event
# th_slv = 1, selects the IMA slave event
def setMsxEvntSrc(slx_num, th):
    if(not checkSlot()):
        return False

    #setup the Master Event Xpoint Mux, 
    Thctl_Reg.write (Evsw_Segment.MR_EVNT_P, int(slx_num/16) & Evsw_Segment.MR_EVNT_P_ADR)
    Thctl_Reg.write (Evsw_Segment.MR_EVNT,  ((th & 0x1) << ((slx_num*2)%32)) | (1 << (((slx_num*2)%32)+1)))

    getSlxMem()
    return True
    
# set the Slot slave input mux. Select between IMA link input in slave mode or delay match fifo output.
def setSoxSlaveSel(sox_th_slv):
    if(not checkSlot()):
        return False
    
    Thctl_Reg.write(Evsw_Segment.EV_STAT, (sox_th_slv << Evsw_Segment.EV_STAT_SLAVE_OFFSET) & Evsw_Segment.EV_STAT_SLAVE)

    getSoxThData()
    return True

# Map user events in the segment to an EVSW slot link event number
def setSegEvmap(out, sl_evnt, seg_evnt):
    
    if (not checkSlot()):
        return False
    if (not checkSeg()):
        return False
    
    reg.write(seg.EVMAP, \
                seg.EVMAP_PTR_WE |\
                 ((out << seg.EVMAP_OUT_OFFSET) & seg.EVMAP_OUT) |\
                 ((sl_evnt << seg.EVMAP_PTR_OFFSET) & seg.EVMAP_PTR) |\
                 seg.EVMAP_EV_WE |\
                    ((seg_evnt  << seg.EVMAP_EV_OFFSET) &  seg.EVMAP_EV))

    getSegEvmapMem()
    return True

def setSlot(slotId):
    """
       Set Slot number
    """
    global isSlotSet

    global __userSelectedSlot, __selectedHwSlot
    if( slotId == 20 ):
        __selectedHwSlot = 30

    elif( slotId == 52 ):
        __selectedHwSlot = 62

    else:
        __selectedHwSlot = slotId

    __userSelectedSlot = __selectedHwSlot
    sn = "Slot"+str(__selectedHwSlot)

    try:
        if(not sn in TesterBus.Resource("AllSystemResources").listSlots()):
            printError("ERROR: Slot does not exist!")
            return False
    except:
        printError("Error getting slot list")
        return False

    
    isSlotSet = True
    
    return getSlot()

# Set Seg global variable to seg_num but first check if the slot is set,
# after that setSeg calls initFieldDict() and refresh() function
def setSeg(value):
    """
      Set Seg1/Seg2
    """
    global seg, __selectedSegment, reg,s1,s2,ds1,xs1
    global isSegSet
    __selectedSegment = value

    if ((value == 1) and (__selectedCpid == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = ds1
        __selectedSegment = 1

    elif ((value == 1) and (__selectedCpix == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = xs1
        __selectedSegment = 1

    elif ((value == 1) and (__selectedCpin == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = s1
        __selectedSegment = 1

    elif ((value == 2) and (__selectedCpin == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg2"))
        seg = s2
        __selectedSegment = 2

    else:
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = s1
        __selectedSegment = 1


    isSegSet = True

    #refresh()
    return True

def setIma(value):
    """
      Set IMA0/IMA1 global variable.
    """
    global __userSelectedIMA
    __userSelectedIMA = value

    return True
#-------------------------------------------------
#
#                End Set Functions
#
#-------------------------------------------------

# Use this function to refresh all data fields

#setSlot(20)
#init()
clearAll()
