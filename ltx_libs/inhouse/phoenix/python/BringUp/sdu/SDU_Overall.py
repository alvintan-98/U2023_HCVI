#!/usr/bin/python3


# Import modules.
import sys, getopt, traceback, os, string, time
from stat import *

PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../utils")
sys.path.append(UTIL_PATH)
sys.path.append("~/BR/")

sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

if (latest_build is not None):
    cust_inhouse_phx = os.path.realpath(latest_build + "/../inhouse/python/PHX")
    if (cust_inhouse_phx is not None):
        if (os.path.exists(cust_inhouse_phx)):
            sys.path.append(cust_inhouse_phx)

ltx_inhouse_phx = os.path.realpath("/ltx/../inhouse/python/PHX")
if (ltx_inhouse_phx is not None):
    if (os.path.exists(ltx_inhouse_phx)):
        sys.path.append(ltx_inhouse_phx)

import InstrSlot

# This trigger is intended for debugging script in offline mode.
# If it is False no connection with CAPserver is needed and
# in this case command input displays on the panel and there is
# no register access.
# If it is True the connection with CAPserver is established and
# instrument register read/write operation works through CAPserver


#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"
__logFile = "BringUpLog.txt"


try :
    import InstrGeneric
except :
    traceback.print_exc(file=open(__traceFile,"w"))
    print('CAP server is offline. Program terminated.')
    sys.exit(1)

#import InstrGeneric
import THCTL  # import the THCTL registers, ** assure path is in PYTHONPATH
import SDU
from InstrGeneric import TesterBus # Make testerBus local for access.
from TesterBus import CAP # Make Cap local for access.
phex = TesterBus.CAP.phex

# Private names.
__version = "1.0b"
__date = "$Date:$"
__line = 0

__isError = False
__isWarning = False


#Thctl_Reg     = None
#Thctl_Segment = THCTL.SEG2.THC
Sdu_Reg     = None
Sdu_Segment = SDU.SEG1.SDU

#################################################################
##### find THCTL slots
instrSdu = None

def findSlots() :

    retLst = []
    for lst in list(InstrSlot.slotIdName.values()) :
        retLst.append(lst[0] + "." + lst[1])

    return retLst
#################################################################

#################################################################
# dictionaries desribe display windows

# uper window shows switche states - open/close
# the switches window is desribed by allSwState and other xxxState dictionaries

# middle left text window ---------------
# the window contains clock and temperatue information
ClkChecks = {
            # [alias, desc, value]
            0: ['[WND50]', 'CLKREF50 window',       '', ''],  \
            1: ['',        'CLKREF50 counts',       '', ''],  \
            2: ['[WND74]', 'CLK1074 window',        '', ''],  \
            3: ['',        'CLK1074 counts',        '', ''],  \
            4: ['[WND10]', 'CLK10 window',          '', ''],  \
            5: ['',        'CLK10 counts',          '', ''],  \
            6: ['[DCP]',   'DCSync per(ns)',        '', ''],  \
            7: ['',        'DCsync frequency(KHz)', '', '']
          }

TmpSens = {
            # [alias, desc, value]
            0: ['', 'Outlet(sensor 0)', '', ''],  \
            1: ['', 'Inlet (sensor 1)', '', '']
          }

# CBITS states and load board interface register values
CBits = {
            # [alias, desc, value_1, value_2, value_3]
            0: ['', 'Cbits 15..0',    '', ' '], \
            1: ['', 'Cbits 31..16',   '', ' '], \
            2: ['', 'Cbits 47..32',   '', ' '], \
            3: ['', 'Cbits 63..48',   '', ' '], \
            4: ['', 'Cbits 79..64',   '', ' '], \
            5: ['', 'Cbits 95..80',   '', ' '], \
            6: ['', 'Cbits 111..96',  '', ' '], \
            7: ['', 'Cbits 127..112', '', ' ']
          }

PwrMon = {
            #   [alias, desc, value]
            0:  ['[TGLLOCK]', 'TGL_LOCK EE State', '', ''], \
            1: ['', 'Description', 'Meas  OverV UnderV  FaultMem', ''], \
            4:  ['', 'Mon4  P3V3', '', ''], \
            5:  ['', 'Mon5  P1V2', '', ''], \
            6:  ['', 'Mon6  P5V', '', ''], \
            7:  ['', 'Mon7  P0V9', '', ''], \
            8:  ['', 'Mon8  P2V5', '', ''], \
            9:  ['', 'Mon9  P1V8', '', ''], \
            10: ['','Mon10  P1V5', '',''], \
            11: ['','Mon11  P1V1', '', ''], \
            12: ['','Power Fault detect Slot', '', ''], \
         }


LBReg = {
            # [alias, desc, value_1, value_2, value_3]
            1: ['[LBRW]', 'LB register wr', '', ''], \
            0: ['[LBRR]', 'LB register rd', '', ''], \
            2: ['[LBRA]', 'LB reg address', '', ''], \
            3: ['[LBRD]', 'LB reg data',    '', '']
          }

# middle right text window ---------------
# the window contains power, system event connection to load board,
# and load board connection to system events information
LoadBrdPwr = {
            # [alias, desc, value_1, value_2]
            0: ['', '0:  LB Master 48V',    '/na',   'OK'],   \
            1: ['', '1:  -15V, 4A',         '',      '0.0'],  \
            2: ['', '2:  -5V, 6A',          '',      '0.0'],  \
            3: ['', '3:  +5V, 6A',          '',      '0.00'], \
            4: ['', '4:  +5VR, 6A',         '',      '0.00'], \
            5: ['', '5:  +12V, 2A',         '',      '0.0'],  \
            6: ['', '6:  +15V, 4A',         '',      '0.0'],  \
            7: ['', '7:  +48V, 2A',         '',      '0.0'],  \
            8: ['', '8:  +3.3V 200mA',      '',      '0.0']   \
          }

SysEvntToLB = {
            # [alias, desc, value]
            0: ['', 'Sys Event# to LB EventA', '',   ''],  \
            1: ['', 'Sys Event# to LB EventB', '', '']
          }

LBToSysEvnt = {
            # [alias, desc, value_1, value_2]
            0: ['', 'Sys Event 0 <--',    '', ''], \
            1: ['', 'Sys Event 1 <--',    '', ''], \
            2: ['', 'Sys Event 2 <--',    '', ''], \
            3: ['', 'Sys Event 3 <--',    '', ''], \
            4: ['', 'Sys Event 4 <--',    '', ''], \
            5: ['', 'Sys Event 5 <--',    '', ''], \
            6: ['', 'Sys Event 6 <--',    '', ''], \
            7: ['', 'Sys Event 7 <--',    '', ''], \
            8: ['', 'LB readback status', '', '']
          }

LBCSR = {
            #  [alias]        desc             value_1, value_2
            0: ['' , '0:  DIAG_MODE',         '',   ''],  \
            #1: ['' , '1:  XMODE'    ,         '',   ''],  \
            2: ['' , '2:  PWR_EN'   ,         '',   ''],  \
            3: ['' , '3:  BP_LB_PRESENT' ,    '',   ''],  \
            4: ['' , '4:  HVAUTHZD' ,         '',   ''],  \
            5: ['' , '5:  LB_PRESENT',        '',   '']   \
          }
################################################################################

# next dictionaries contain:
# 1. xxxGroup dictionary. Format is:
#       {K-value:[switch name, number output order]}
#       start number is '0'. It can be any number. If it is not "0"
#       you should do the change in GUI __GetSwitchInfo__ too. The block of re-ordering
#       "switchNameLst" list.
#       Some switches have not K-value and fictive values are assigned.
#       The fictive K-value first character is 'F'.
# 2. Register filed dictionary - {'switch key':[write enable bit  ,write bit for a switch]}


BPGroup = {
            'K7' :['R_BHG_SHG',0], \
            'K10':['R_BLS_SLS',1], \
            'K8' :['R_BHS_SHS',2], \
            'K9' :['R_BLF_SLF',3], \
            'K6' :['R_BHF_SHF',4], \
          }

LBGroup = {
            'K12' :['R_SHG_LHG',0], \
            'K15' :['R_SLS_LLS',1], \
            'K13' :['R_SHS_LHS',2], \
            'K14' :['R_SLF_LLF',3], \
            'K11':['R_SHF_LHF',4],  \
          }


LOOPGroup = {
            'K17' :['O_LHG_GND',0], \
            'K19' :['O_LHS_LLS',1], \
            'K18' :['O_LHF_LLF',2], \
            }

DC_CAL_CSR = {
            'K7'  :[Sdu_Segment.DC_CAL_CSR_R_BHG_SHG_WE, \
                    Sdu_Segment.DC_CAL_CSR_R_BHG_SHG],   \
            'K10' :[Sdu_Segment.DC_CAL_CSR_R_BLS_SLS_WE, \
                    Sdu_Segment.DC_CAL_CSR_R_BLS_SLS],   \
            'K8'  :[Sdu_Segment.DC_CAL_CSR_R_BHS_SHS_WE, \
                    Sdu_Segment.DC_CAL_CSR_R_BHS_SHS],   \
            'K9'  :[Sdu_Segment.DC_CAL_CSR_R_BLF_SLF_WE, \
                    Sdu_Segment.DC_CAL_CSR_R_BLF_SLF],   \
            'K6'  :[Sdu_Segment.DC_CAL_CSR_R_BHF_SHF_WE, \
                    Sdu_Segment.DC_CAL_CSR_R_BHF_SHF],   \
            'K12' :[Sdu_Segment.DC_CAL_CSR_R_SHG_LHG_WE, \
                    Sdu_Segment.DC_CAL_CSR_R_SHG_LHG],   \
            'K15' :[Sdu_Segment.DC_CAL_CSR_R_SLS_LLS_WE, \
                    Sdu_Segment.DC_CAL_CSR_R_SLS_LLS],   \
            'K13' :[Sdu_Segment.DC_CAL_CSR_R_SHS_LHS_WE, \
                    Sdu_Segment.DC_CAL_CSR_R_SHS_LHS],   \
            'K14' :[Sdu_Segment.DC_CAL_CSR_R_SLF_LLF_WE, \
                    Sdu_Segment.DC_CAL_CSR_R_SLF_LLF],   \
            'K11':[Sdu_Segment.DC_CAL_CSR_R_SHF_LHF_WE,  \
                    Sdu_Segment.DC_CAL_CSR_R_SHF_LHF],   \
            'K17':[Sdu_Segment.DC_CAL_CSR_O_LHG_GND_WE,  \
                    Sdu_Segment.DC_CAL_CSR_O_LHG_GND],   \
            'K19':[Sdu_Segment.DC_CAL_CSR_O_LHS_LLS_WE,  \
                    Sdu_Segment.DC_CAL_CSR_O_LHS_LLS],   \
            'K18':[Sdu_Segment.DC_CAL_CSR_O_LHF_LLF_WE,  \
                    Sdu_Segment.DC_CAL_CSR_O_LHF_LLF],   \
            }


#####################################

ABUSGroup = {
            'K16' :['O_SAB2_SAB4',0], \
            'K20' :['O_SAB1_SAB3',1], \
            'K5'  :['R_BAB4_SAB4',2], \
            'K4'  :['R_BAB3_SAB3',3], \
            'K3'  :['R_BAB2_SAB2',4], \
            'K2'  :['R_BAB1_SAB1',5], \
            }
ABUS_CSR = {
            'K16':[Sdu_Segment.ABUS_CSR_O_SAB2_SAB4_WE, \
                   Sdu_Segment.ABUS_CSR_O_SAB2_SAB4], \
            'K20':[Sdu_Segment.ABUS_CSR_O_SAB1_SAB3_WE, \
                   Sdu_Segment.ABUS_CSR_O_SAB1_SAB3], \
            'K5' :[Sdu_Segment.ABUS_CSR_R_BAB4_SAB4_WE, \
                   Sdu_Segment.ABUS_CSR_R_BAB4_SAB4], \
            'K4' :[Sdu_Segment.ABUS_CSR_R_BAB3_SAB3_WE, \
                   Sdu_Segment.ABUS_CSR_R_BAB3_SAB3], \
            'K3' :[Sdu_Segment.ABUS_CSR_R_BAB2_SAB2_WE, \
                   Sdu_Segment.ABUS_CSR_R_BAB2_SAB2], \
            'K2' :[Sdu_Segment.ABUS_CSR_R_BAB1_SAB1_WE, \
                   Sdu_Segment.ABUS_CSR_R_BAB1_SAB1], \
           }

#####################################

# the list of SDU register
# general commands work with these register fields
Registers = {
            1:DC_CAL_CSR, \
            2:ABUS_CSR,   \
            }


RegisterAddr = {
                1:Sdu_Segment.DC_CAL_CSR, \
                2:Sdu_Segment.ABUS_CSR,   \
               }

LBPSwe = {
            0:(Sdu_Segment.LBPS_CSR_PWR_ENA_WE,     \
               Sdu_Segment.LBPS_CSR_PWR_ENA),       \
            1:(Sdu_Segment.LBPS_CSR_PWR_EN_M15V_WE, \
               Sdu_Segment.LBPS_CSR_PWR_EN_M15V),   \
            2:(Sdu_Segment.LBPS_CSR_PWR_EN_M5V_WE,  \
               Sdu_Segment.LBPS_CSR_PWR_EN_M5V),    \
            3:(Sdu_Segment.LBPS_CSR_PWR_EN_5V_WE,   \
               Sdu_Segment.LBPS_CSR_PWR_EN_5V),     \
            4:(Sdu_Segment.LBPS_CSR_PWR_EN_5VR_WE,  \
               Sdu_Segment.LBPS_CSR_PWR_EN_5VR),    \
            5:(Sdu_Segment.LBPS_CSR_PWR_EN_12V_WE,  \
               Sdu_Segment.LBPS_CSR_PWR_EN_12V),    \
            6:(Sdu_Segment.LBPS_CSR_PWR_EN_15V_WE,  \
               Sdu_Segment.LBPS_CSR_PWR_EN_15V),    \
            7:(Sdu_Segment.LBPS_CSR_PWR_EN_48V_WE,  \
               Sdu_Segment.LBPS_CSR_PWR_EN_48V),    \
           }

# second value field - status
# third  value field - enable
LBCSRwe = {
            0:(Sdu_Segment.LB_CSR_DIAG_MODE_WE,    \
               Sdu_Segment.LB_CSR_DIAG_MODE,       \
               0),                                 \
            1:(0,        \
               0,           \
               0),                                 \
            2:(Sdu_Segment.LB_CSR_PS_EN_WE,        \
               Sdu_Segment.LB_CSR_PS_EN,           \
               0),                                 \
            3:(Sdu_Segment.LB_CSR_BP_LB_PRESENT_OVR_WE, \
               Sdu_Segment.LB_CSR_BP_LB_PRESENT_OVR,    \
               0),                                 \
            4:(Sdu_Segment.LB_CSR_HVAUTHZD_WE,     \
               Sdu_Segment.LB_CSR_HVAUTHZD_OE,     \
               Sdu_Segment.LB_CSR_HVAUTHZD_FRC ),  \
            5:(Sdu_Segment.LB_CSR_LB_PRESENT_WE,      \
               Sdu_Segment.LB_CSR_LB_PRESENT_OE,      \
               Sdu_Segment.LB_CSR_LB_PRESENT_FRC)     \
           }

EVNTI_CSR = {
            0:(Sdu_Segment.EVNTI_CSR_SEL0_WE, \
               Sdu_Segment.EVNTI_CSR_SEL0),   \
            1:(Sdu_Segment.EVNTI_CSR_SEL1_WE, \
               Sdu_Segment.EVNTI_CSR_SEL1),   \
            2:(Sdu_Segment.EVNTI_CSR_SEL2_WE, \
               Sdu_Segment.EVNTI_CSR_SEL2),   \
            3:(Sdu_Segment.EVNTI_CSR_SEL3_WE, \
               Sdu_Segment.EVNTI_CSR_SEL3),   \
            4:(Sdu_Segment.EVNTI_CSR_SEL4_WE, \
               Sdu_Segment.EVNTI_CSR_SEL4),   \
            5:(Sdu_Segment.EVNTI_CSR_SEL5_WE, \
               Sdu_Segment.EVNTI_CSR_SEL5),   \
            6:(Sdu_Segment.EVNTI_CSR_SEL6_WE, \
               Sdu_Segment.EVNTI_CSR_SEL6),   \
            7:(Sdu_Segment.EVNTI_CSR_SEL7_WE, \
               Sdu_Segment.EVNTI_CSR_SEL7),   \
           }

# Group types
# groupType = {groupTypeNumber:groupName}
# New group can be added.
# Define new group as a dictionary (see exist group definitions)
# and add it to groupType.
# Then add new group name to the allSwitchByGroup dictionary.
# The state group section must be changed too.
groupType = {
            1:'BackPlane [Open/Close]', \
            2:'LoadBoard [Open/Close]', \
            3:'Loop [Open/Close]',      \
            4:'ABUS [Open/Close]',      \
            }

# Collection of the all switches
# For a new switch simply add it to appropriate group.
# New group should be desribed in groupType
allSwitchByGroup = {1:BPGroup, 2:LBGroup, 3:LOOPGroup, 4:ABUSGroup}

# allSwState dictionary contains information about switches's states
# format of allSwState {SwitchName:[0/1(open/close),'text']}
allSwState        = {}

# allStateByGroup dictionary contains information about switches's states
# format of allStateByGroup {groupTypeNumber:groupState}
# groupState = {SwitchName:[open/close, string]}}
allSwStateByGroup = {}

# If new group of the switches is added the stateInit function
# must be modified too.

BPState    = {} # {SwitchName:[0/1(open/close),'text']}
LBState    = {} # {SwitchName:[0/1(open/close),'text']}
LOOPState  = {} # {SwitchName:[0/1(open/close),'text']}
ABUSState  = {} # {SwitchName:[0/1(open/close),'text']}


# command aliases
# {'alias':'command',...}
alias = {
         'CB1'   :'CBIT1',     \
         'CB0'   :'CBIT0',     \
         'CL'    :'CLOSE',     \
         'CON'   :'LBCSRON',   \
         'COFF'  :'LBCSROFF',  \
         'DCP'   :'DCSYNC',    \
         'EVA'   :'EV2LBA',    \
         'EVB'   :'EV2LBB',    \
         'LA'    :'LBA2EV',    \
         'LB'    :'LBB2EV',    \
         'OF'    :'LBOFF',     \
         'ON'    :'LBON',      \
         'OP'    :'OPEN',      \
         'RA'    :'LBRA',      \
         'RD'    :'LBRD',      \
         # RL - run sequence RR, RW, RA, RD
         'RL'    :'LBALL',       \
         'RR'    :'LBRR',      \
         'RW'    :'LBRW',      \
         'WND10' :'CLK10',     \
         'WND50' :'CLKREF50',  \
         'WND74' :'CLK1074',    \
         'TGLLOC' :'TGL_LOCK'    \
       }

genCommands = list(alias.values())

switchAlias = {
               'BPHF':'R_BHF_SHF',   \
               'BPHS':'R_BHS_SHS',   \
               'BPLF':'R_BLF_SLF',   \
               'BPLS':'R_BLS_SLS',   \
               'BPG' :'R_BHG_SHG',   \
               'LBHF':'R_SHF_LHF',   \
               'LBHS':'R_SHS_LHS',   \
               'LBLF':'R_SLF_LLF',   \
               'LBLS':'R_SLS_LLS',   \
               'LBG' :'R_SHG_LHG',   \
               'HFG' :'O_LHG_GND',   \
               'HFLF':'O_LHF_LLF',   \
               'HSLS':'O_LHS_LLS',   \
               'AB1' :'R_BAB1_SAB1', \
               'AB2' :'R_BAB2_SAB2', \
               'AB3' :'R_BAB3_SAB3', \
               'AB4' :'R_BAB4_SAB4', \
               'AB42':'O_SAB2_SAB4', \
               'AB31':'O_SAB1_SAB3', \
              }      

errorLst = []
warningLst = []

class SwitchDict:
    """
        class SwitchDict() is a class of switch names and their K-values.
        It is a sigleton class.

        switchNumName - is a dictionary of switch names and their K-values
        K-value - is a dictionary's key
        Name - is a dictionary value

        wrongKvalue - is a list of K-values thar are omitted in the dictionary

        Methods:
            getName      - return switch name for K-value if K-value
                           is switchNumName key. Otherwise '' is returned.
            getNunm      - return switch K-value for swith name if name
                           is switchNumName value. Otherwise "0" is returned.

            getGroupById - return switches by group id (group number) if id is valid.
                           Otherwise return empty group.

            getGroupByName - return switches by group name if name is valid.
                             Otherwise return empty group.
    """

    ######################################################
    # Start of sigleton interface

    # The following class iplements singleton interface.
    # It allows to have only one instance.
    class __impl:
        """
            Implementation of the singleton interface
        """

        def getId(self):
            """
                Test method, return singleton id
            """
            return id(self)

    # storage for the instance reference
    __instance = None

    def __init__(self):
        """
            Create singleton instance
        """
        # Check whether we already have an instance
        if SwitchDict.__instance is None:
            # Create and remember instance
            SwitchDict.__instance = SwitchDict.__impl()
            # Initialization of switchNumName dictionary
            SwitchDict.switchNumNameInit(self)

        # Store instance reference as the only member in the handle
        self.__dict__['_SwitchDict__instance'] = SwitchDict.__instance

    def __getattr__(self, attr):
        """
            Delegate access to implementation
        """
        return getattr(self.__instance, attr)

    def __setattr__(self, attr, value):
        """
            Delegate access to implementation
        """
        return setattr(self.__instance, attr, value)

    # End of singleton iplementation
    ######################################################

    # switchNumName = {K-value:SwitchName,...}
    switchNumName = {}
    #wrongKvalue = ['K9', 'K13', 'K40', 'K49']

    # switchNumName initializtion
    def switchNumNameInit(self):
        for key,val in list(allSwitchByGroup.items()) :
            self.switchNumName[key] = val


    # get switch name by number
    def getName(self,num):
        for groupId,groupDict in list(self.switchNumName.items()) :
            for swId, swName in list(groupDict.items()) :
                if swId == num :
                    return swName
        return None

    # get switch number by name
    def getNum(self,name):
        retName = self.replaceAlias(name)
        if retName == '' :
            retName = name
            
        for groupName in list(allSwitchByGroup.values()) :
            for swId, lst in list(groupName.items()) :
                swName = lst[0]
                if swName == retName :
                    return swId
        return 0


    # replace switch alias by name
    def replaceAlias(self,name):
        retName = ''
        if ( name in switchAlias) :
            retName = switchAlias[name]
        return retName
            


    # get all switch numbers
    def getAllSwNum(self):
        retNum = []
        for groupDict in list(self.switchNumName.values()) :
            retNum += list(groupDict.keys())
        return retNum

    # get all switch names
    def getAllSwName(self):
        retName = []
        for groupDict in list(self.switchNumName.values()) :
            retName += list(groupDict.values())
        return retName

    # get switches by group id (group number)
    def getGroupById(self, num):
        if num in self.switchNumName :
            return self.switchNumName[num]
        else :
            return {}

    # get switches by group name
    def getGroupByName(self, name):
        for key,val in list(groupType.items()) :
            if val == name :
                return self.switchNumName[key]

        return {}

# end switches' dictionary class definition


def printError(reason):
    """
        printError - output error message

        Input      - string meassge

        Return     - none

    """

    errorLst.append('ERROR: ' + reason)


def printWarning(reason):
    """
        printError - output error message

        Input      - string meassge

        Return     - none

    """

    warningLst.append('WARNING: ' + reason)


def getCommand():
    """
        getCommand    - it is a command line interface.
                        Read input line and pass control to standard
                        command processor if input command is in a standard
                        command list. Otherwise pass control to the general
                        command processor.

        Input         - none

        Return        - none

        Called from   - main

        Call function - cmdStandard, cmdGeneral

        Standard command list - '?', 'help', 'ref', 'block'
    """

    line = ''
    while line != 'end' and line != 'e' :
        line = input('Input command:').lstrip(' ').rstrip(' ')
        if line == 'end' or line == 'e' :
            continue

        # replace comma by space. both comma and space can delimit the commands
        line = line.replace(',', ' ')

        # create a list of the strings
        line = line.upper()
        lineLst = line.split(' ')
        lineCmd = lineLst[0]
        isGeneral = True

        # check - is a first string a standard command?
        standardCmdLst = ('A')
        for cmd in standardCmdLst :
            if cmd == lineCmd :
                # call standard command processor
                cmdStandard(cmd)
                isGeneral = False

        # input command is not standard
        # pass it general command processor
        if isGeneral :
            # replace command argument delimiters by ":"
            retLst = checkSpaceLst(lineLst)
            newLst = []
            for arg in retLst :
                isFound = False
                for cmd, val in list(alias.items()) :
                    if arg == cmd :
                        newLst.append(val)
                        isFound = True
                        break
                if isFound == False :
                    newLst.append(arg)

            retVal = cmdGeneral(newLst, line)
            if not retVal:
                for err in errorLst:
                    print(err)
                globals()["errorLst"] = []

            for warning in warningLst:
                    print(warning)
            globals()["warningLst"] = []


def cmdStandard(cmd):
    """
        cmdStandard - Standard command processor.

        Input       - the value of standard command list

        Return      - none

        Called from   - getCommand
    """

    return
    # do not print

    if cmd == "A" :
        print('Command aliases:')
        aLst = sorted(alias.keys())
        for a in aLst :
            print('\tAlias -', a, '\tCommand - ', alias[a])



def cmdGeneral(lineLst, line):
    """
        cmdGeneral   - General command processor. It analyzes command list.
                       1.For every command in the list check command arguments.
                         If check command finds the inconsistency in the arguments
                         break processing, output error message and return to the calling
                         function.
                        2. For every command in the list run command processor.

        General
        command list - genCommands list

        Input        - 'line' is the input line and is used wor error message only
                       'lineLst' is a list of words extracted from 'line'

        Return       - True: if input line contains no syntax error in command definition
                       and command's arguments are correct
                       False: otherwise

       Called from   - getCommand

       Call function - all general

    """

    # scan lineLst and find command
    cmdLst = []   # command list
    numCmd = 0    # command position
    for strCmd in lineLst :
        strCmd = strCmd.upper()
        for cmd in genCommands :
            if cmd == strCmd :
                cmdLst.append(numCmd)
        numCmd += 1


    if len(cmdLst) == 0 :
        printError('Wrong command line: %s' %line)
        #printError('Command line is ignored.')
        return False

    """
                       start step 1:
                   check command arguments
    """
    retVal = True
    size = len(cmdLst)
    runCmdLst = []     # recognize command list, will be used by step 2
    runCmdArgLst = []  # command arguments, will be used by step 2
    for i in range(size) :
        cmdId = cmdLst[i]
        num = int(cmdId)
        cmd = lineLst[num].upper()
        if i < size - 1 :
            next = int(cmdLst[i + 1])
            argLst = lineLst[num + 1:next]
        else:
            argLst = lineLst[num + 1:]

        runCmdLst.append(cmd)

        # run check argument commands
        str = 'check' + cmd
        str += '(argLst)'

        retVal, argLst = eval(str)
        if retVal == False :
            printError('Wrong command line: %s' %line)
            #printError('Command line is ignored.')
            return retVal
        runCmdArgLst.append(argLst)


    """
                       step 2
                   run command processors
    """
    for cmd, argLst in zip(runCmdLst, runCmdArgLst) :
        str = 'cmd' + cmd + '(argLst)'
        retVal = eval(str)
        if retVal == False :
            printError('ERROR. "%s" command execution error.' %cmd)
            return retVal


    return retVal



"""
           Section of general command processors
"""

def cmdOPEN(argLst):

    retVal = True

    allSwitches = SwitchDict()

    for argNum in argLst :
        bits = []
        for regNum,reg in list(Registers.items()):
            if argNum in reg:
                bits = reg[argNum]
                weBit = bits[0]
                swBit = bits[1]
                regBits = weBit & ~swBit

                Sdu_Reg.write(RegisterAddr[regNum], regBits)

    readReg()
    
    return retVal


def cmdCLOSE(argLst):

    retVal = True

    allSwitches = SwitchDict()

    for argNum in argLst :
        bits = []
        for regNum,reg in list(Registers.items()):
            if argNum in reg:
                bits = reg[argNum]
                weBit = bits[0]
                swBit = bits[1]
                regBits = weBit | swBit

                Sdu_Reg.write(RegisterAddr[regNum], regBits)

    readReg()
    
    return retVal


def cmdCLKREF50(argLst):


    retVal = True

    argVal = argLst[0]
    regBits = argVal << 1
    regBits += (Sdu_Segment.CLK50_CSR_WINDOW_WE + 1)
    Sdu_Reg.write(Sdu_Segment.CLK50_CSR, regBits)

    updateCLKREF50()

    return retVal


def cmdCLK1074(argLst):


    retVal = True

    argVal = argLst[0]
    regBits = argVal << 1
    regBits += (Sdu_Segment.CLK1074_CSR_WINDOW_WE + 1)
    Sdu_Reg.write(Sdu_Segment.CLK1074_CSR, regBits)

    updateCLK1074()

    return retVal


def cmdCLK10(argLst):


    retVal = True

    argVal = argLst[0]
    regBits = argVal << 1
    regBits += (Sdu_Segment.CLK10_CSR_WINDOW_WE + 1)
    Sdu_Reg.write(Sdu_Segment.CLK10_CSR, regBits)

    updateCLK10()

    return retVal


def cmdDCSYNC(argLst):


    retVal = True

    argVal = argLst[0]
    regBits = int ( argVal // 10 )
    Sdu_Reg.write(Sdu_Segment.CLK_DCSYNC, regBits)

    updateDCSYNC()

    return retVal


def cmdLBON(argLst):

    retVal = True

    regBits = Sdu_Reg.read(Sdu_Segment.LBPS_CSR)

    for argVal in argLst :
        we = LBPSwe[int(argVal)][0]
        rw =  LBPSwe[int(argVal)][1]
        weRW = we | rw
        regBits = regBits | weRW
    Sdu_Reg.write(Sdu_Segment.LBPS_CSR, regBits)

    time.sleep(0.07)

    updateLBONOFF()

    return retVal


def cmdLBOFF(argLst) :


    retVal = True

    regBits = Sdu_Reg.read(Sdu_Segment.LBPS_CSR)

    for argVal in argLst :
        we = LBPSwe[int(argVal)][0]
        rw =  LBPSwe[int(argVal)][1]
        weRW = we
        regBits = regBits | weRW
        regBits = regBits & ~rw
        Sdu_Reg.write(Sdu_Segment.LBPS_CSR, regBits)

    time.sleep(0.07)

    updateLBONOFF()

    return retVal


def cmdEV2LBA(argLst):

    retVal = True

    argVal = argLst[0]

    if argVal == 'OFF' :
        regBits = Sdu_Segment.EVNTO_CSR_OE0_WE
        Sdu_Reg.write(Sdu_Segment.EVNTO_CSR, regBits)
    elif argVal == 'L' :
        regBits  =  Sdu_Segment.EVNTO_CSR_OE0_WE + Sdu_Segment.EVNTO_CSR_OE0
        regBits += (Sdu_Segment.EVNTO_CSR_DIAG_EN_WE + Sdu_Segment.EVNTO_CSR_DIAG_EN)
        regBits += (Sdu_Segment.EVNTO_CSR_DIAG0_WE)
        Sdu_Reg.write(Sdu_Segment.EVNTO_CSR, regBits)
    elif argVal == 'H' :
        regBits  =  Sdu_Segment.EVNTO_CSR_OE0_WE + Sdu_Segment.EVNTO_CSR_OE0
        regBits += (Sdu_Segment.EVNTO_CSR_DIAG_EN_WE + Sdu_Segment.EVNTO_CSR_DIAG_EN)
        regBits += (Sdu_Segment.EVNTO_CSR_DIAG0_WE + Sdu_Segment.EVNTO_CSR_DIAG0)
        Sdu_Reg.write(Sdu_Segment.EVNTO_CSR, regBits)
    else :
        regBits  = Sdu_Segment.EVNTO_CSR_OE0_WE + Sdu_Segment.EVNTO_CSR_OE0 + \
                   Sdu_Segment.EVNTO_CSR_DIAG_EN_WE
        evnt = 0
        for argVal in argLst:
            val = int(argVal)
            evnt = evnt | val
        regBits  += (evnt + Sdu_Segment.EVNTO_CSR_SEL0_WE)
        Sdu_Reg.write(Sdu_Segment.EVNTO_CSR, regBits)

    updateEV2LBA()

    return retVal


def cmdEV2LBB(argLst):

    retVal = True

    argVal = argLst[0]

    if argVal == 'OFF' :
        regBits = Sdu_Segment.EVNTO_CSR_OE1_WE
        Sdu_Reg.write(Sdu_Segment.EVNTO_CSR, regBits)
    elif argVal == 'L' :
        regBits  =  Sdu_Segment.EVNTO_CSR_OE1_WE + Sdu_Segment.EVNTO_CSR_OE1
        regBits += (Sdu_Segment.EVNTO_CSR_DIAG_EN_WE + Sdu_Segment.EVNTO_CSR_DIAG_EN)
        regBits += (Sdu_Segment.EVNTO_CSR_DIAG1_WE)
        Sdu_Reg.write(Sdu_Segment.EVNTO_CSR, regBits)
    elif argVal == 'H' :
        regBits  =  Sdu_Segment.EVNTO_CSR_OE1_WE + Sdu_Segment.EVNTO_CSR_OE1
        regBits += (Sdu_Segment.EVNTO_CSR_DIAG_EN_WE + Sdu_Segment.EVNTO_CSR_DIAG_EN)
        regBits += (Sdu_Segment.EVNTO_CSR_DIAG1_WE + Sdu_Segment.EVNTO_CSR_DIAG1)
        Sdu_Reg.write(Sdu_Segment.EVNTO_CSR, regBits)
    else :
        regBits  = Sdu_Segment.EVNTO_CSR_OE1_WE + Sdu_Segment.EVNTO_CSR_OE1 + \
                   Sdu_Segment.EVNTO_CSR_DIAG_EN_WE
        evnt = 0
        for argVal in argLst:
            val = int(argVal)
            evnt = evnt | val
        evnt = evnt << 4
        regBits  += (evnt + Sdu_Segment.EVNTO_CSR_SEL1_WE)
        Sdu_Reg.write(Sdu_Segment.EVNTO_CSR, regBits)

    updateEV2LBB()

    return retVal


def cmdLBA2EV(argLst):

    retVal = True

    regBits  = 0
    for argVal in argLst:
        i = int(argVal)
        sel_we = EVNTI_CSR[i][0]
        sel    = EVNTI_CSR[i][1]
        val = (sel_we & ~sel)
        regBits  |= val
    Sdu_Reg.write(Sdu_Segment.EVNTI_CSR, regBits)

    updateLBAB2EV()

    return retVal


def cmdLBB2EV(argLst):

    retVal = True

    regBits  = 0
    for argVal in argLst:
        i = int(argVal)
        sel_we = EVNTI_CSR[i][0]
        sel    = EVNTI_CSR[i][1]
        regBits  |= (sel_we | sel)
    Sdu_Reg.write(Sdu_Segment.EVNTI_CSR, regBits)

    updateLBAB2EV()

    return retVal


def cmdCBIT0(argLst):

    retVal = True

    cmdCBIT01(argLst,0)

    updateCBIT01()

    return retVal

def cmdCBIT1(argLst):

    retVal = True

    cmdCBIT01(argLst,1)

    updateCBIT01()

    return retVal


def cmdCBIT01(argLst,setVal):

    retVal = True

    #0-15 16-31 32-47 48-63 64-79 80-95 96-111 112-127
    cbRegister = {
                0:Sdu_Segment.CBIT000_OUT,  \
                1:Sdu_Segment.CBIT016_OUT,  \
                2:Sdu_Segment.CBIT032_OUT,  \
                3:Sdu_Segment.CBIT048_OUT,  \
                4:Sdu_Segment.CBIT064_OUT,  \
                5:Sdu_Segment.CBIT080_OUT,  \
                6:Sdu_Segment.CBIT096_OUT,  \
                7:Sdu_Segment.CBIT112_OUT   \
                }

    writeVal = 0
    # cbBits = {i:[active - 1/no - 0, bit sum]}
    cbBits = {}
    cbBits[0] = [0,0]
    cbBits[1] = [0,0]
    cbBits[2] = [0,0]
    cbBits[3] = [0,0]
    cbBits[4] = [0,0]
    cbBits[5] = [0,0]
    cbBits[6] = [0,0]
    cbBits[7] = [0,0]
    for argVal in argLst:
        i = findRange(argVal)
        cbBits[i][0] = 1
        cbNum = argVal % 16
        regBits = setVal << cbNum
        regBits += (1 << (16 + cbNum))
        cbBits[i][1] += regBits

    for cb,val in list(cbBits.items()) :
        if val[0] == 1:
            #print ('%x cbBits = %x' %(cb, cbBits[cb][1]))
            Sdu_Reg.write(cbRegister[cb], val[1])

    return retVal

def findRange(argVal):

    retVal = 0

    cbRange = {0:15,1:31,2:47,3:63,4:79,5:95,6:111,7:127}
    size = list(cbRange.keys())
    for i in size :
        if argVal <= cbRange[i] :
            retVal = i
            break

    return retVal

def cmdLBALL(argLst):

    retVal = True

    rLst = [argLst[0]]
    retVal = cmdLBRR(rLst,False)
    if retVal == False :
        return retVal
    regBits = retVal
    
    rLst = [argLst[1]]
    retVal = cmdLBRW(rLst,False)
    if retVal == False :
        return retVal
    regBits |= retVal
    
    rLst = [int(argLst[2])]
    retVal = cmdLBRA(rLst,False)
    regBits |= retVal
    
    if retVal == False :
        return retVal
        
    rLst = [int(argLst[3])]
    retVal = cmdLBRD(rLst,False)
    if retVal == False :
        return retVal
    regBits |= retVal
    
    Sdu_Reg.write(Sdu_Segment.LB_RBUS_RB, regBits)
    
    time.sleep(0.0003)
    updateLBRR()
    time.sleep(0.0003)
    updateLBRW()
    time.sleep(0.0003)
    updateLBRA()
    time.sleep(0.0003)
    updateLBRD()
    
    return retVal
        

def cmdLBRW(argLst, isWr = True):

    retVal = True

    argVal = argLst[0]
    if (argVal == '1' or argVal == 'H' or argVal == 'HI' or argVal == 'HIGH') :
        regBits = Sdu_Segment.LB_RBUS_RB_DIAG_EN + Sdu_Segment.LB_RBUS_RB_WR
    else :
        regBits = Sdu_Segment.LB_RBUS_RB_DIAG_EN

    if isWr == False :
        return regBits
    
    Sdu_Reg.write(Sdu_Segment.LB_RBUS_RB, regBits)
    time.sleep(0.0003)

    updateLBRW()

    return retVal


def cmdLBRR(argLst, isWr = True):


    retVal = True

    argVal = argLst[0]
    if (argVal == '1' or argVal == 'H' or argVal == 'HI' or argVal == 'HIGH') :
        regBits = Sdu_Segment.LB_RBUS_RB_DIAG_EN + Sdu_Segment.LB_RBUS_RB_RD
    else :
        regBits = Sdu_Segment.LB_RBUS_RB_DIAG_EN

    if isWr == False :
        return regBits
        
    Sdu_Reg.write(Sdu_Segment.LB_RBUS_RB, regBits)
    time.sleep(0.0003)

    updateLBRR()

    return retVal


def cmdLBRA(argLst, isWr = True):

    retVal = True

    argVal = argLst[0] << 8
    regBits = Sdu_Segment.LB_RBUS_RB_DIAG_EN + argVal
    
    if isWr == False :
        return regBits
        
    Sdu_Reg.write(Sdu_Segment.LB_RBUS_RB, regBits)
    time.sleep(0.0003)

    updateLBRA()
    LBReg[2][2] = '0x%x' %regBits

    return retVal


def cmdLBRD(argLst, isWr = True):

    retVal = True

    argVal = argLst[0]
    regBits = Sdu_Segment.LB_RBUS_RB_DIAG_EN + argVal
    
    if isWr == False :
        return regBits
        
    Sdu_Reg.write(Sdu_Segment.LB_RBUS_RB, regBits)
    time.sleep(0.0003)

    updateLBRD()
    LBReg[3][2] = '0x%x' %regBits

    return retVal


def cmdLBCSRON(argLst):

    retVal = True

    regBits = Sdu_Reg.read(Sdu_Segment.LB_CSR)

    for argVal in argLst :
        we  = LBCSRwe[int(argVal)][0]
        rw  =  LBCSRwe[int(argVal)][1]
        frc =  LBCSRwe[int(argVal)][2]
        weRW = we | rw | frc
        regBits = regBits | weRW
    Sdu_Reg.write(Sdu_Segment.LB_CSR, regBits)

    time.sleep(0.05)

    updateLBCSR()

    return retVal


def cmdLBCSROFF(argLst) :


    retVal = True

    regBits = Sdu_Reg.read(Sdu_Segment.LB_CSR)

    for argVal in argLst :
        we  = LBCSRwe[int(argVal)][0]
        rw  =  LBCSRwe[int(argVal)][1]
        frc =  LBCSRwe[int(argVal)][2]
        weRW = we
        regBits = regBits | weRW
        regBits = regBits & ~rw
        regBits = regBits & ~frc
    Sdu_Reg.write(Sdu_Segment.LB_CSR, regBits)

    time.sleep(0.05)

    updateLBCSR()

    return retVal
  
def cmdTGL_LOCK(argLst):

    retVal = True
    ####  Power monitor look like an eeprom except address
    ####   codes 0x94-0x9B act as command to change access mode
    bus = "CpiB2"
    dev = 0xa0
  
    cmdI2c = instrSdu.getI2cBus(bus)  # Used to write commands.
    cmdI2c.selectGpio(dev)   # 

    eepI2c = instrSdu.getI2cBus(bus)
    eepI2c.selectEeprom(dev,0) # 1 byte address eeprom at 0xa0

    #cmdI2c.writeGpio(0x98) # Enable  Extended Access.
    cmdI2c.writeGpio(0x99) # Disable Extended Access.
    cmdI2c.writeGpio(0x9B) # Disable Eeprom Access.

  
    usrId  = eepI2c.readEeprom(0x5c, 1)
    cfgLck = eepI2c.readEeprom(0x5d, 1)
  
    eepI2c.writeEeprom(0x5d, [2]) # clear the latched bit to enable capture on next fault.
    cfgLck = eepI2c.readEeprom(0x5d, 1)

    #print ('Clear cfgLck[0] = %d ' %(cfgLck[0]))

    if (cfgLck[0] & 2):
        PwrMon[0][3] = "Locked"
    else:
        PwrMon[0][3] = "Not Locked"

    return retVal


"""
           Section of checking general command arguments
"""

def checkTGL_LOCK(argLst):

    return True, argLst


def checkSpaceLst(lineLst) :

    """
        checkSpaceLst - prepare input line for next processing.

        Functionality - 1.remove empty elements of input list
                        2.replace command argument delimiters by a colon (":")
                            '-' is replaced for 'OPEN" and 'CLOSE' commands only.
                            For other command '-' is not a delimiter. It can be a sign
                            of integer.
                        3.add a list string to intermidiate list:
                            a. list string does not contain a colon
                            b. a colon is a string first character:
                                i. if string contains only colon:
                                    add to previous string a colon and join with next
                                    and replace previous and next by empty string
                                    example, list is ['n', ':', 'm']
                                    result is ['', 'n:m', '']
                                ii. if string contains some characters:
                                    join string with previous string of the list
                                    and replace current by empty string
                                    example, list is ['n', ':m']
                                    result is ['n:m', '']
                            b. a colon is a string last character:
                                join string with next string of the list
                                and replace next by empty string
                                example, list is ['n:', 'm']
                                result is ['n:m','']
                            c. a colon is not first or last character
                        4.remove empty elements of intermediate list and return it
                          to calling function

        Input         - string list

        Return        - string list

        Called from   - getCommand

        Call function - none
    """

    # Funcionality step 1
    # remove empty elements of input list
    tmpLst = []
    size = len(lineLst)
    for str in lineLst :
        if str != '' :
            tmpLst.append(str)

    # Funcionality step 2
    # replace command argument delimiters by a colon (":")
    colonLst = []
    delimiters = ( '..', 'TO')
    colon = ':'
    dash = '-'

    checkCommands = list(alias.values())

    replaceDash = False
    for val in tmpLst :
        for dlm in delimiters :
            val = val.replace(dlm,colon)

        # dash replacement
        strOC = val.upper()
        if strOC == "OPEN" or strOC == "OP" or strOC == "CLOSE" or strOC == "CL":
            replaceDash = True
        else :
            for command in checkCommands :
                if strOC == command :
                    replaceDash = False
        if replaceDash :
            val = val.replace(dash,colon)

        colonLst.append(val)

    # Funcionality step 3
    # find colon in list strings
    size = len(colonLst)
    for i in  range(size) :
        str = colonLst[i]
        strLen = len(str)
        pos = str.find(colon)
        if strLen == 0 :
            # str = '' and no action is needed
            # also we avoid situation of str = ''
            # in this case pos = -1, strLen = 0
            # and pos = strLen - 1 :
            continue

        if pos == 0 :
            # colon is a first character
            if strLen > 1 :
                tmp = colonLst[i - 1] + str
                colonLst[i - 1] = tmp
                colonLst[i] = ''
            else :
                # it is a case of ['n',':','m']
                tmp = colonLst[i - 1] + colon + colonLst[i + 1]
                colonLst[i ] = tmp
                colonLst[i - 1] = ''
                colonLst[i + 1] = ''
        elif pos == strLen - 1 :
            # colon is a last character
            tmp = str + colonLst[i + 1]
            colonLst[i] = tmp
            colonLst[i + 1] = ''

    # Funcionality step 4
    # remove empty elements and return
    retLst = []
    size = len(colonLst)
    for str in colonLst :
        if str != '' :
            retLst.append(str)

    return retLst


def checkOPEN(argLst):

    """
        checkOPEN     - check "open" command

        Input         - argumnet list

        Return        - True/False:
                            all is OK / otherwise
                        checked  list of switch numbers

        Called from   - cmdOPEN

        Call function - replaceSwNameByNum, checkSwitch
    """

    retVal, retLst = replaceSwNameByNum(argLst)

    if retVal :
        retVal, switchLst = checkSwitch(retLst)
    else :
        switchLst = []

    return retVal, switchLst


def checkCLOSE(argLst):

    """
        checkClose     - check "close" command

        Input         - argumnet list

        Return        - True/False:
                            all is OK / otherwise
                        checked  list of switch numbers

        Called from   - cmdCLOSE

        Call function - replaceSwNameByNum, checkSwitch
    """

    retVal, retLst = replaceSwNameByNum(argLst, False)
    if retVal :
        retVal, switchLst = checkSwitch(retLst)
    else :
        switchLst = []

    return retVal, switchLst


def replaceSwNameByNum(argLst, openAll = True):

    """
        replaceSwNameByNum - replace "open" and "close" commands arguments.
                             "open" and "close" command can be entered different type:
                                1. open 1-3 MHF_GND
                                2. close K1-K3 7
                                3. open K1-3 MHF_GND
                                4. close MHF_GND - RHS_BHS
                                5. open all

        Functionality - 1. the argument is set as K-value (example,"K12):
                            check next characters:
                                a. if they are digits the "K" is deleted and remained string
                                   is used as switch number
                                b. check switch number in dictionary.
                                   If it is wrong number:
                                    output error message
                                    return False and empty list
                        2. the argument is a string:
                           find string in switches's dictionary:
                            if found replace by number
                            if not found:
                                otput error message
                                return False and empty list
                        3. the argument is number:
                            check switch number in dictionary.
                                   If it is wrong number:
                                    output error message
                                    return False and empty list
                        4. open all:
                            return True and a list of predifined numbers



        Input         - argumnet list
                        bool value. It replace "all" argument by all defined switches.
                            It is valid for "open" command only.

        Return        - True/False:
                            all replacements are done or all aguments are numeric
                            no such name in switches's dictionary
                        replaced list

        Called from   - checkOPEN, checkCLOSE

        Call function - none
    """

    # replace switch name by its number
    # SwitchDict class contains switch dictionary {number:name,...}

    # return True if no error
    retVal = True
    # return list where switch names are replaced by their numbers
    # if there are the errors returning list is empty
    retLst = []

    # we need an access to switches' dictionary for some checks
    allSwitches = SwitchDict()

    switchLst = []
    for val in argLst :
        pairs = val.split(':')
        str = ''
        for p in pairs :
            num = 0
            # check value for the digits
            # if there is an alphabetic character try to find
            # appropriate name in SwitchDict class and replace it by its number
            if not p.isdigit() :
            # open/close argument has an alphabet character
                fChar = p[0]
                kuKey = False
                if fChar == "K" or fChar == "U" :
                    kuKey = True

                if kuKey and p[1:].isdigit() :
                # for case open/close argument is K-value - K1 to K9
                    # check K-value dictionary:
                    # does dictionary contain this number?
                    name = allSwitches.getName(p)
                    if name :
                        # K-value is found
                        # value is a number and no replacement is needed
                        #num = p[1:]
                        num = p
                    else:
                        printError('K-value "%s" is not found' %p)
                        return False,[]
                else :
                    # if open has "all" argument
                    # open all switches. all other arguments are ignored
                    if p == 'ALL' :
                        if openAll == True:
                            allLst = []
                            #for number in allSwitches.switchNumName.keys() :
                            allNumbers = allSwitches.getAllSwNum()
                            for number in allNumbers :
                                #num = number[1:]
                                num = number
                                allLst.append(num)
                                #allLst.append(int(num))
                                #allLst.sort()
                            return True,allLst
                        else:
                            # it is "close" command
                            # "all" argument is forbidden
                            printError('"close" command can not accept "all" argument')
                            return False,[]
                    else:
                        num = allSwitches.getNum(p)

                    if num == 0 :
                        retVal = False
                        printError('Switch "%s" not found' %p)
                        return False,[]
                    else :
                        num = allSwitches.getNum(p)

            else:
            # open/close argument is a simple number
                # check K-value dictionary:
                # has it this number?
                key = "K" + p
                name = allSwitches.getName(key)
                if name :
                    # K-value is found
                    # value is a number and no replacement is needed
                    #num = p
                    num = key
                else:
                    printError('K-value "K%s" is not found' %p)
                    return False,[]

            str += "%s"%num + ':'
        # last character in "str" is ":". no store it
        retLst.append(str[:-1])

    return retVal, retLst

def checkSwitch(argLst):

    """
        checkSwitch - check switch range and replace it by a numbers

        Functionality - 1. check low/high value:
                            in pair 'n:m' n should be <= m
                        2. replace 'n:m' by n, n+1, n+2, ..., m-1, m


        Input         - argumnet list

        Return        - True/False:
                            all replacements are done
                            colon sequence error (example, "n::m"),low/high error
                        replaced list. It is empty list in case retVal = False

        Called from   - checkOPEN, checkClose

        Call function - none
    """

    # checkSwitch returns boolen value retVal
    # and a list of the switches
    retVal = True
    retLst = []


    # we need an access to switches' dictionary for some checks
    allSwitches = SwitchDict()

    # check argument list and replace an interval by its numbers
    # one or two values can be between ':' delimiter
    # low-high pair is assumed
    switchLst = []
    for val in argLst :

        pairs = val.split(':')
        if len(pairs) > 2 :
            printError('Switch sequence is wrong.')
            retVal = False
            break
        else :
            # if high-low pair is needed instead of low-high
            # change low -> high and high -> low in assignement:
            # high = int(pairs[0])
            # switchLst.append(high)
            # low = int(pairs[1])
            #low = int(pairs[0])
            low = int(pairs[0][1:])
            #switchLst.append(low)
            switchLst.append(pairs[0])
            if len(pairs) == 2 :
                if pairs[0][0] == "U" or pairs[1][0] == "U" :
                    printError('Switches wrong range "%s:%s".' %(pairs[0],pairs[1]))
                    retVal = False
                # high = int(pairs[1]) GEO K-value
                high = int(pairs[1][1:])
                if low > high :
                    printError('Switches wrong range "%s:%s". Low is greater than high' %(low,high))
                    retVal = False
                else:
                    for i in range(high - low):
                        num = low + i + 1
                        # some values in value range can be wrong
                        # check switches's dictionary for all range values
                        kValue = "K%s"%num
                        name = allSwitches.getName(kValue)
                        # include if OK
                        if name :
                            #switchLst.append(num)  GEO K-value
                            switchLst.append(kValue)
    # end of check and replacement

    # remove repeating switches
    # switch list is sorted and then only first element of
    # recurring elements is copied

    if retVal:
        switchLst.sort()
        size = len(switchLst)
        i = 0
        while i < size :
            retLst.append(switchLst[i])
            count =  switchLst.count(switchLst[i])
            if count > 1 :
                i += count
            else:
                i += 1
    # end of remove

    return retVal, retLst


def checkCLKREF50(argLst):

    return checkCLK(argLst)

def checkCLK1074(argLst):

    return checkCLK(argLst)

def checkCLK10(argLst):

    return checkCLK(argLst)



def checkCLK(argLst):


    if argListSizeNeN(argLst) :
        return False, argLst

    try:
        val = int(argLst[0],10)
        if val < 0 or val > 8192 :
            return False, arglst
        retLst = [val]
    except:
        return False, argLst

    return True, retLst


def checkCCHK(argLst):

    return True, argLst


def checkDCSYNC(argLst):


    if argListSizeNeN(argLst) :
        return False, argLst

    try:
        val = int(argLst[0],10)
        if val < 0 or val > 655350 :
            return False, argLst
        retLst = [val]
    except:
        return False, argLst

    return True,retLst


def checkLBON(argLst):

    retVal, retLst = checkLBONOFF(argLst)

    return retVal, retLst


def checkLBOFF(argLst):

    retVal, retLst = checkLBONOFF(argLst)

    return retVal, retLst


def checkLBONOFF(argLst):

    retVal = True

    retVal, retLst = expandSlot(argLst,0,7)

    return retVal, retLst


def checkLBA2EV(argLst):

    return expandSlot(argLst,0,7)


def checkLBB2EV(argLst):

    return expandSlot(argLst,0,7)


def checkLBALL(argLst):

    retVal = True

    size = len(argLst)
    if size != 4:
        # If some values are ommited
        # set them to the current values.
        # At least RD value should be set.
        rBus = reg32Dat(Sdu_Reg.read(Sdu_Segment.LB_RBUS_RB)) & 0x1ffff
        rBusWR   = (rBus & Sdu_Segment.LB_RBUS_RB_WR) >> Sdu_Segment.LB_RBUS_RB_WR_OFFSET
        rBusADDR = (rBus & Sdu_Segment.LB_RBUS_RB_ADDR) >> Sdu_Segment.LB_RBUS_RB_ADDR_OFFSET
        rBusDATA = (rBus & Sdu_Segment.LB_RBUS_RB_DATA) >> Sdu_Segment.LB_RBUS_RB_DATA_OFFSET
        
    rLst = [argLst[0]]
    retVal,retLst = checkLBRR(rLst)
    if retVal == False :
        return retVal, argLst
    argLst[0] = retLst[0]
    if size == 1 :
        # no WR,ADDR, and DATA
        # use current value for WR, ADDR, and DATA    
        argLst.append(rBusWR)
        argLst.append(rBusADDR)
        argLst.append(rBusDATA)
        return retVal, argLst
    ################################################
    
    rLst = [argLst[1]]
    retVal,retLst = checkLBRW(rLst)
    if retVal == False :
        return retVal, argLst
    argLst[1] = retLst[0]    
    if size == 2 :
        # no ADDR and DATA
        # use current value for ADDR, and DATA
        argLst.append(rBusADDR)
        argLst.append(rBusDATA)
        return retVal, argLst
    ################################################
    
    rLst = [argLst[2]]
    retVal,retLst = checkLBRA(rLst)
    if retVal == False :
        return retVal, argLst
    argLst[2] = retLst[0]    
    if size == 3 :
        # no DATA
        # use current value for DATA
        argLst.append(rBusDATA)
        return retVal, argLst
    ################################################
        
    rLst = [argLst[3]]
    retVal,retLst = checkLBRD(rLst)
    if retVal == False :
        return retVal, argLst
    argLst[3] = retLst[0]
        
    return True, argLst
    
    
def checkLBRW(argLst):

    retVal = True

    if argListSizeNeN(argLst) :
        return False, argLst

    argVal = argLst[0].upper()
    checkLst = ('1','H', 'HI', 'HIGH', '0', 'L', 'LO', 'LOW')
    for check in checkLst :
        if argVal == check :
            retLst = [argVal]
            return retVal, retLst

    return False, argLst


def checkLBRR(argLst):

    return checkLBRW(argLst)


def checkLBRA(argLst):

    return checkLBRARD(argLst)


def checkLBRD(argLst):

    return checkLBRARD(argLst)


def checkLBRARD(argLst):

    retVal = True

    if argListSizeNeN(argLst) :
        return False, argLst

    argVal = argLst[0].upper()
    """
    if argVal == 'OFF' :
        retLst = [argVal]
        return retVal, retLst
    """

    isDec = True
    if (argVal.find('0X') != -1) :
        argVal = argVal[2:]
        isDec = False

    retVal = isHexDecStr(argVal)
    if (retVal == False) :
        return False, argLst

    if isDec :
        val = int(argVal)
    else :
        val = int(argVal,16)
    retLst = [val]

    return retVal, retLst


def checkEV2LBA(argLst):

    return checkEV2AB(argLst)


def checkEV2LBB(argLst):

    return checkEV2AB(argLst)


def checkEV2AB(argLst):

    retVal = True
    size = len(argLst)

    if size == 1 :
        val = argLst[0].upper()
        if val == 'L' or val == 'H' or val == 'OFF' :
            retLst = [val]
        else :
            retVal, retLst = expandSlot(argLst,0,7)
            if len(retLst) != 1 :
                retVal = False
    else :
        #retVal, retLst = expandSlot(argLst,0,7)
        retVal = False
        retLst = argLst

    return retVal, retLst


def checkEV2LBAll(argLst):

    if argListSizeNeN(argLst) :
        return False, argLst

    argVal = argLst[0].upper()
    if argVal == '0' or argVal == 'A' or argVal == 'B' :
        retLst = [argVal]
        return True, retLst

    return False, argLst

def checkEV2LB1(argLst):

    return checkEV2LBAll(argLst)


def checkEV2LB2(argLst):

    return checkEV2LBAll(argLst)


def checkEV2LB3(argLst):

    return checkEV2LBAll(argLst)


def checkEV2LB4(argLst):

    return checkEV2LBAll(argLst)


def checkEV2LB5(argLst):

    return checkEV2LBAll(argLst)


def checkEV2LB6(argLst):

    return checkEV2LBAll(argLst)


def checkEV2LB7(argLst):

    return checkEV2LBAll(argLst)



def checkCBIT1(argLst):

    return expandSlot(argLst,0,127)


def checkCBIT0(argLst):

    return expandSlot(argLst,0,127)


def checkCBITENA(argLst):

    return expandSlot(argLst,0,127)


def checkCBITDIS(argLst):

    return expandSlot(argLst,0,127)


def checkLBCSRON(argLst):

    retVal, retLst = expandSlot(argLst,0,5)
    if retVal == False :
        printError('Argument error')
    return retVal, retLst


def checkLBCSROFF(argLst):

    retVal, retLst = expandSlot(argLst,0,5)

    return retVal, retLst


def expandSlot(argLst,lesVal,grtVal) :

    retVal = True
    retLst = []

    str = '.'.join(argLst)
    str = str.replace('.-.','-')
    str = str.replace('.-','-')
    str = str.replace('-.','-')

    slotLst = str.split('.')
    for slot in slotLst :
        triple = slot.split('-')
        size = len(triple)
        if size == 1 :
            retLst.append(triple[0])
        elif size == 2 :
            try:
                val0 = int(triple[0])
                val1 = int(triple[1])
            except:
                return False, []
            for i in range(val1 - val0 + 1) :
                retLst.append('%#s' %(val0 + i))
        else :
            # it is for 1-3-7-9 assign
            # simply add every element ot the list
            for i in range(size) :
                retLst.append(triple[i])

    slotDir = {}
    for lst in retLst :
        try:
            i = int(lst)
            if i < lesVal or i > grtVal :
                return False, argLst
            slotDir[lst] = i
        except:
            return False, argLst

    #retLst = sorted(slotDir.keys())
    retLst = sorted(slotDir.values())
    #print (sorted(slotDir.keys()), sorted(slotDir.values()))

    return retVal, retLst




def isHexDecStr(str):

    """
        isHexDecStr   - check string

        Input         - string

        Return        - True/False:
                            hexadecimal digits
                            not hexadecimal digits
    """

    if str == "" :
        return False

    for c in str :
        if c not in string.hexdigits :
            return False
    return True


def argListSizeNeN(argLst, size = 1) :

    if len(argLst) != size :
        return True
    else:
        return False

allSwitches = SwitchDict()



def stateInit() :
    """
        Switches' states initialization.
        All switches are assumed "closed" and no information are connected
        with them.

        Input      - none

        Return     - none

        Called from   - during loading and GUI "Refresh" button

        Call function - DC functions

    """


    stateCmd = (
                'CONF',     \
                'CLKREF50', \
                'CLK1074',  \
                'CLK10',    \
                'DCSYNC',   \
                'LBONOFF',  \
                'EV2LBA',   \
                'EV2LBB',   \
                'LBAB2EV',  \
                'CBIT01',   \
                'LBRW',     \
                'LBRR',     \
                'LBRA',     \
                'LBRD',     \
                'TEMP',     \
                'LBCSR',     \
                'PWRMON'    \
              )
    for cmd in stateCmd :
        str = 'update' + cmd + '()'
        eval(str)


def updateCONF() :

    readReg()

def readReg():

    for grpNum, groupReg in list(Registers.items()) :
        regVal = Sdu_Reg.read(RegisterAddr[grpNum])
        for kVal, bitLst in list(groupReg.items()) :
            bit = int(bitLst[1])
            val = 0
            if (regVal & bit != 0) :
                val = 1
            regName  = allSwitches.getName(kVal)[0]
            allSwState[regName] = [val,'']



def updateCLKREF50():
    ###### update CLKREF50 ######
    winVal, cnt = getCLKREF50()
    ClkChecks[0][2] = '%#f' %winVal
    ClkChecks[1][2] = '%#f' %cnt



def getCLKREF50():
    ###### get CLKREF50 ######
    Sdu_Reg.write(Sdu_Segment.CLK50_CSR, Sdu_Segment.CLK50_CSR_CNT_EN)
    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.CLK50_CSR))
    win = (regBits & 0x00003ffe) >> 1
    cnt = (regBits & 0x3fff8000) >> 15

    return win, cnt


def updateCLK1074():
    ###### read CLK1074 ######
    winVal,cnt = getCLK1074()
    ClkChecks[2][2] = '%#f' %winVal
    ClkChecks[3][2] = '%#f' %cnt


def getCLK1074():
    ###### read CLK1074 ######
    Sdu_Reg.write(Sdu_Segment.CLK1074_CSR, Sdu_Segment.CLK50_CSR_CNT_EN)
    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.CLK1074_CSR))
    win = (regBits & 0x00003ffe) >> 1
    cnt = (regBits & 0x3fff8000) >> 15

    return win, cnt


def updateCLK10():
    ###### read CLK10 ######
    winVal,cnt = getCLK10()
    ClkChecks[4][2] = '%#f' %winVal
    ClkChecks[5][2] = '%#f' %cnt


def getCLK10():
    ###### read CLK10 ######
    Sdu_Reg.write(Sdu_Segment.CLK10_CSR, Sdu_Segment.CLK50_CSR_CNT_EN)
    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.CLK10_CSR))
    win = (regBits & 0x00003ffe) >> 1
    cnt = (regBits & 0x3fff8000) >> 15

    return win, cnt



def updateDCSYNC():
    ###### read DCSYNC ######
    dcVal,frVal = getDCSYNC()
    ClkChecks[6][2] = '%#d' %(dcVal*10)
    ClkChecks[7][2] = '%#f' %frVal


def getDCSYNC() :
    ###### get DCSYNC ######
    dcVal = reg32Dat(Sdu_Reg.read(Sdu_Segment.CLK_DCSYNC)) & 0x0000ffff
    #frVal = (312.5/320.0) * float(dcVal)
    if dcVal != 0 :
        frVal = 100000.0 / float(dcVal)
    else :
        frVal = 0


    return dcVal,frVal


def updateLBONOFF():
    ###### update LBON ######
    val = reg32Dat(Sdu_Reg.read(Sdu_Segment.LBPS_CSR))
    updatePS5V(val)
    updatePS5VR(val)
    updatePSM5V(val)
    updatePS12V(val)
    updatePS15V(val)
    updatePSM15V(val)
    updatePS48V(val)
    updatePSGOOD(val)
    updatePS3V3()


def updatePS5V(val):
    ###### update LBPS_5V ######
    ps,en,st = getPS5V(val)
    LoadBrdPwr[3][2] = en + '/' + st
    LoadBrdPwr[3][3] = '%#f' %ps


def getPS5V(val):
    ###### get LBPS_5V  ######
    ps = reg32Dat(Sdu_Reg.read(Sdu_Segment.LBPS_5V)) & 0x0fff
    ps = float(ps)*0.0005*3.0

    en = val & Sdu_Segment.LBPS_CSR_PWR_EN_5V
    en = en >> 2
    if en == 1 :
        en = 'On'
    else:
        en = 'Off'

    st = val & Sdu_Segment.LBPS_CSR_PWR_STAT_5V
    st = st >> 17
    if st == 1 :
        st = 'On'
    else:
        st = 'Off'

    return ps,en,st


def updatePS5VR(val):
    ###### update LBPS_5VR ######
    ps,en,st = getPS5VR(val)
    LoadBrdPwr[4][2] = en + '/' + st
    LoadBrdPwr[4][3] = '%#f' %ps


def getPS5VR(val):
    ###### get LBPS_5VR  ######
    ps = reg32Dat(Sdu_Reg.read(Sdu_Segment.LBPS_5VR)) & 0x0fff
    ps = float(ps)*0.0005*3.0

    en = val & Sdu_Segment.LBPS_CSR_PWR_EN_5VR
    en = en >> 4
    if en == 1 :
        en = 'On'
    else:
        en = 'Off'

    st = val & Sdu_Segment.LBPS_CSR_PWR_STAT_5VR
    st = st >> 18
    if st == 1 :
        st = 'On'
    else:
        st = 'Off'

    return ps,en,st


def updatePSM5V(val):
    ###### update LBPS_M5V ######
    ps,en,st = getPSM5V(val)
    LoadBrdPwr[2][2] = en + '/' + st
    LoadBrdPwr[2][3] = '%#f' %ps


def getPSM5V(val):
    ###### get LBPS_M5V  ######
    ps = reg32Dat(Sdu_Reg.read(Sdu_Segment.LBPS_M5V)) & 0x0fff
    ps = (float(ps)*0.0005 - 1.65)*4.0

    en = val & Sdu_Segment.LBPS_CSR_PWR_EN_M5V
    en = en >> 6
    if en == 1 :
        en = 'On'
    else:
        en = 'Off'

    st = val & Sdu_Segment.LBPS_CSR_PWR_STAT_M5V
    st = st >> 19
    if st == 1 :
        st = 'On'
    else:
        st = 'Off'

    return ps,en,st


def updatePS12V(val):
    ###### update LBPS_5V ######
    ps,en,st = getPS12V(val)
    LoadBrdPwr[5][2] = en + '/' + st
    LoadBrdPwr[5][3] = '%#f' %ps


def getPS12V(val):
    ###### get LBPS_12V  ######
    ps = reg32Dat(Sdu_Reg.read(Sdu_Segment.LBPS_12V)) & 0x0fff
    ps = float(ps)*0.0005*10.09

    en = val & Sdu_Segment.LBPS_CSR_PWR_EN_12V
    en = en >> 8
    if en == 1 :
        en = 'On'
    else:
        en = 'Off'

    st = val & Sdu_Segment.LBPS_CSR_PWR_STAT_12V
    st = st >> 20
    if st == 1 :
        st = 'On'
    else:
        st = 'Off'

    return ps,en,st

def updatePS15V(val):
    ###### update LBPS_15V ######
    ps,en,st = getPS15V(val)
    LoadBrdPwr[6][2] = en + '/' + st
    LoadBrdPwr[6][3] = '%#f' %ps


def getPS15V(val):
    ###### get LBPS_15V  ######
    ps = reg32Dat(Sdu_Reg.read(Sdu_Segment.LBPS_15V)) & 0x0fff
    ps = float(ps)*0.0005*10.09

    en = val & Sdu_Segment.LBPS_CSR_PWR_EN_15V
    en = en >> 10
    if en == 1 :
        en = 'On'
    else:
        en = 'Off'

    st = val & Sdu_Segment.LBPS_CSR_PWR_STAT_15V
    st = st >> 21
    if st == 1 :
        st = 'On'
    else:
        st = 'Off'

    return ps,en,st


def updatePSM15V(val):
    ###### update LBPS_M15V ######
    ps,en,st = getPSM15V(val)
    LoadBrdPwr[1][2] = en + '/' + st
    LoadBrdPwr[1][3] = '%#f' %ps


def getPSM15V(val):
    ###### get LBPS_M15V  ######
    ps = reg32Dat(Sdu_Reg.read(Sdu_Segment.LBPS_M15V)) & 0x0fff
    ps = (float(ps)*0.0005 - 1.977)*9.85

    en = val & Sdu_Segment.LBPS_CSR_PWR_EN_M15V
    en = en >> 12
    if en == 1 :
        en = 'On'
    else:
        en = 'Off'

    st = val & Sdu_Segment.LBPS_CSR_PWR_STAT_M15V
    st = st >> 22
    if st == 1 :
        st = 'On'
    else:
        st = 'Off'

    return ps,en,st


def updatePS48V(val):
    ###### update LBPS_48V ######
    ps,en,st = getPS48V(val)
    LoadBrdPwr[7][2] = en + '/' + st
    LoadBrdPwr[7][3] = '%#f' %ps


def getPS48V(val):
    ###### get LBPS_48V  ######
    ps = reg32Dat(Sdu_Reg.read(Sdu_Segment.LBPS_48V)) & 0x0fff
    ps = float(ps)*0.0005 * 30.4

    en = val & Sdu_Segment.LBPS_CSR_PWR_EN_48V
    en = en >> 14
    if en == 1 :
        en = 'On'
    else:
        en = 'Off'

    st = val & Sdu_Segment.LBPS_CSR_PWR_STAT_48V
    st = st >> 23
    if st == 1 :
        st = 'On'
    else:
        st = 'Off'

    return ps,en,st

def updatePSGOOD(val):
    ###### update LBPS_5V ######
    ps,en,st = getPSGOOD(val)
    LoadBrdPwr[0][2] = en + '/' + st
    LoadBrdPwr[0][3] = ps


def getPSGOOD(val):
    ###### get LBPS_GOOD  ######
    ps = 'Off'
    en = 'Off'
    if val & Sdu_Segment.LBPS_CSR_PWR_ENA :
        en = 'On'        
    if val & Sdu_Segment.LBPS_CSR_PWR_GOOD :
        ps = 'OK'

    st = 'na'
    return ps,en,st

def updatePS3V3():
    ###### update LBPS_3V3 ######
    ps,en,st = getPS3V3()
    LoadBrdPwr[8][2] = en + '/' + st
    LoadBrdPwr[8][3] = '%#f' %ps


def getPS3V3():
    ###### get LBPS_3V3  ######
    ps = reg32Dat(Sdu_Reg.read(Sdu_Segment.LBPS_I2C)) & 0x0fff
    ps = (float(ps)*0.0005)*2.0

    return ps,'na','na'



def updateEV2LBA():
    ###### update EV2LBA ######
    en, st = getEV2LBA()
    if en == "On" :
        SysEvntToLB[0][2] = '%#d' %st
    else :
          SysEvntToLB[0][2] = en    


def getEV2LBA():
    ###### get EV2LBA  ######

    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.EVNTO_CSR))
    en = regBits & Sdu_Segment.EVNTO_CSR_OE0
    diagEn = regBits & Sdu_Segment.EVNTO_CSR_DIAG_EN
    diag0 = regBits & Sdu_Segment.EVNTO_CSR_DIAG0   
    if en == 0 :
        en = 'Off'
    else :
        if diagEn == 0 :
            en = 'On'
        else :
            if diag0 == 0 :
                en = 'L'
            else :
                en = 'H' 

    st = regBits & 0x7

    return en,st, 

def updateEV2LBB():
    ###### update EV2LBB ######
    en, st = getEV2LBB()
    if en == "On" :
        SysEvntToLB[1][2] = '%#d' %st
    else :
          SysEvntToLB[1][2] = en


def getEV2LBB():
    ###### get EV2LBB  ######
    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.EVNTO_CSR))
    en = regBits & Sdu_Segment.EVNTO_CSR_OE1
    diagEn = regBits & Sdu_Segment.EVNTO_CSR_DIAG_EN
    diag1 = regBits & Sdu_Segment.EVNTO_CSR_DIAG1   
 
    if en == 0 :
        en = 'Off'
    else :
        if diagEn == 0 :
            en = 'On'
        else :
            if diag1 == 0 :
                en = 'L'
            else :
                en = 'H'

    st = (regBits & 0x70) >> 4

    return en,st


def updateLBAB2EV():
    ###### update LBB2EV ######
    st,evnt = getLBAB2EV()
    lb = -1

    if (st & 0x2) :
        LBToSysEvnt[8][3] = '1'
        lb = 1
    else :
        LBToSysEvnt[8][3] = '0'

    if (st & 0x1) :
        LBToSysEvnt[8][2] = '1'
        lb = 0
    else :
        LBToSysEvnt[8][2] = '0'

    for i in range(8) :
        mask = 1 << 2*i
        if (evnt & mask) :
           LBToSysEvnt[i][2] = ''
           LBToSysEvnt[i][3] = 'X'
        else :
            LBToSysEvnt[i][2] = 'X'
            LBToSysEvnt[i][3] = ''



def getLBAB2EV():
    ###### get LBB2EV  ######
    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.EVNTI_CSR)) & 0x3ffff
    st = (regBits & 0x30000) >> 16
    evnt = regBits & 0x5555
    return st, evnt


def updateCBIT01():
    ###### update CBIT0 ######
    cbIn, cbOut = getCBIT0_15()
    CBits[0][2] = '0x%x' %cbOut
    CBits[0][3] = '0x%x' %cbIn

    cbIn, cbOut = getCBIT16_31()
    CBits[1][2] = '0x%x' %cbOut
    CBits[1][3] = '0x%x' %cbIn

    cbIn, cbOut = getCBIT32_47()
    CBits[2][2] = '0x%x' %cbOut
    CBits[2][3] = '0x%x' %cbIn

    cbIn, cbOut = getCBIT48_63()
    CBits[3][2] = '0x%x' %cbOut
    CBits[3][3] = '0x%x' %cbIn

    cbIn, cbOut = getCBIT64_79()
    CBits[4][2] = '0x%x' %cbOut
    CBits[4][3] = '0x%x' %cbIn

    cbIn, cbOut = getCBIT80_95()
    CBits[5][2] = '0x%x' %cbOut
    CBits[5][3] = '0x%x' %cbIn

    cbIn, cbOut = getCBIT96_111()
    CBits[6][2] = '0x%x' %cbOut
    CBits[6][3] = '0x%x' %cbIn

    cbIn, cbOut = getCBIT112_127()
    CBits[7][2] = '0x%x' %cbOut
    CBits[7][3] = '0x%x' %cbIn



def getCBIT0_15():
    ###### get CBIT0_15  ######
    cb = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT000_IN)) & 0x0000ffff
    wr = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT000_OUT)) #& 0xffff

    return cb, wr


def getCBIT16_31():
    ###### get CBIT15_31  ######
    cb = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT000_IN)) & 0xffff0000
    cb = cb >> 16
    wr = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT016_OUT)) & 0x0000ffff

    return cb, wr


def getCBIT32_47():
    ###### get CBIT32_47  ######
    cb = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT032_IN)) & 0x0000ffff
    wr = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT032_OUT)) & 0x0000ffff

    return cb, wr


def getCBIT48_63():
    ###### get CBIT15_31  ######
    cb = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT032_IN)) & 0xffff0000
    cb = cb >> 16
    wr = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT048_OUT)) & 0x0000ffff

    return cb, wr


def getCBIT64_79():
    ###### get CBIT64_79  ######
    cb = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT064_IN)) & 0x0000ffff
    wr = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT064_OUT)) & 0x0000ffff

    return cb, wr


def getCBIT80_95():
    ###### get CBIT80_95  ######
    cb = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT064_IN)) & 0xffff0000
    cb = cb >> 16
    wr = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT080_OUT)) & 0x0000ffff

    return cb, wr


def getCBIT96_111():
    ###### get CBIT96_111  ######
    cb = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT096_IN)) & 0x0000ffff
    wr = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT096_OUT)) & 0x0000ffff

    return cb, wr


def getCBIT112_127():
    ###### get CBIT112_127  ######
    cb = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT096_IN)) & 0xffff0000
    cb = cb >> 16
    wr = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT112_OUT)) & 0x0000ffff

    return cb, wr


def updateLBRW():
    ###### update LBRW ######
    wr = getLBRW()
    if wr != 0 :
        LBReg[1][2] = '1'
    else :
        LBReg[1][2] = '0'

def getLBRW():
    ###### get LBRW  ######
    wr = reg32Dat(Sdu_Reg.read(Sdu_Segment.LB_RBUS_RB)) & Sdu_Segment.LB_RBUS_RB_WR

    return wr


def updateLBRR():
    ###### update LBRR ######
    rr = getLBRR()
    if rr != 0 :
        LBReg[0][2] = '1'
    else :
        LBReg[0][2] = '0'


def getLBRR():
    ###### get LBRR  ######
    rr = reg32Dat(Sdu_Reg.read(Sdu_Segment.LB_RBUS_RB)) & Sdu_Segment.LB_RBUS_RB_RD

    return rr


def updateLBRA():
    ###### update LBRA ######
    ra = getLBRA()
    LBReg[2][3] = '0x%x' %ra


def getLBRA():
    ###### get LBRA  ######
    ra = reg32Dat(Sdu_Reg.read(Sdu_Segment.LB_RBUS_RB))
    ra = (ra & 0xff00) >> 8

    return ra



def updateLBRD():
    ###### update LBRD ######
    rd = getLBRD()
    LBReg[3][3] = '0x%x' %rd


def getLBRD():
    ###### get LBRD  ######
    rd = reg32Dat(Sdu_Reg.read(Sdu_Segment.LB_RBUS_RB))
    rd = rd & 0xff

    return rd

def updateTEMP():
    ###### update LBRD ######
    # getBoardTemperature(0) return sensor hot
    #t0 = Sdu_Instr0.getBoardTemperature(0)
    t0 = instrSdu.getBoardTemperature(0)
    TmpSens[0][2] = '%s C' %t0

    # getBoardTemperature(0) return sensor cold
    #t1 = Sdu_Instr0.getBoardTemperature(1)
    t1 = instrSdu.getBoardTemperature(1)
    TmpSens[1][2] = '%s C' %t1


    """
    # select port 1, User
    portSel = 0x10
    regBits = Sdu_Segment.I2C_CSR_PORT_WE + portSel
    Sdu_Reg.write(Sdu_Segment.I2C_CSR, regBits)

    # write Mode 1 = do read shift
    # shift byte0 and byte 1
    byteShift = 0x01000000
    regBits = Sdu_Segment.I2C_WR_MODE +
    Sdu_Reg.write(Sdu_Segment.I2C_WR, regBits)

    t0 = (reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_RD)) & 0xff00) >> 8
    t1 = (reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_RD)) & 0xff
    TmpSens[0][2] = '%f' %t0 + ' C'
    TmpSens[1][2] = '%f' %t1 + ' C'
    """


def updateLBCSR():
    ###### update LB_CSR ######
    val = reg32Dat(Sdu_Reg.read(Sdu_Segment.LB_CSR))
    updateDiagMode(val)
    updatePWR_EN(val)
    updateDUT_SITE(val)
    updateHVAAUTHZD(val)
    # when the LBPRESNT is forced on then we would wait some 
    # time (> 84ms) before reading the LBPRESNTstatus bit 
    # for display
    time.sleep(0.05)
    val = reg32Dat(Sdu_Reg.read(Sdu_Segment.LB_CSR))
    updateLBPRSNT(val)
    

def updateDiagMode(val):

    st, en = getDiagMode(val)
    LBCSR[0][2] = st
    LBCSR[0][3] = en

def getDiagMode(val):
    
    st = 'Off'
    en = 'Off'
    if (val & Sdu_Segment.LB_CSR_DIAG_MODE)  :
        st = 'On'
        en = 'On'
    
    return st, en


def updatePWR_EN(val):

    st, en = getPWR_EN(val)
    LBCSR[2][2] = st
    LBCSR[2][3] = en

def getPWR_EN(val):

    st = 'Off'
    en = 'Off'
    if (val & Sdu_Segment.LB_CSR_MPWR_EN) :
        st = 'On'
    if (val & Sdu_Segment.LB_CSR_PS_EN) :
        en = 'On'
    
    return st, en

def updateDUT_SITE(val) :

    st, en = getDUT_SITE(val)
    LBCSR[3][2] = st
    LBCSR[3][3] = en

def getDUT_SITE(val) :

    st = 'Off'
    en = 'Off'
    if (val & Sdu_Segment.LB_CSR_BP_LB_PRESENT_RB) :
        st = 'On'
    if (val & Sdu_Segment.LB_CSR_BP_LB_PRESENT_OVR) :
        en = 'On'
    
    return st, en

def updateHVAAUTHZD(val):

    st, en = getHVAAUTHZD(val)
    LBCSR[4][2] = st
    LBCSR[4][3] = en

def getHVAAUTHZD(val):

    st = 'Off'
    en = 'Off'
    if (val & Sdu_Segment.LB_CSR_HVAUTHZD_RB) :
        st = 'On'
    if (val & Sdu_Segment.LB_CSR_HVAUTHZD_FRC) :
        en = 'On'
    return st, en
    
def updateLBPRSNT(val):

    st, en = getLBPRSNT(val)
    LBCSR[5][2] = st
    LBCSR[5][3] = en

def getLBPRSNT(val):

    st = 'Off'
    en = 'Off'
    if (val & Sdu_Segment.LB_CSR_LB_PRESENT) :
        st = 'On'
    if (val & Sdu_Segment.LB_CSR_LB_PRESENT_FRC) :
        en = 'On'
    return st, en
    
    


def reg32Dat(dat) :

    retDat = dat

    if retDat < 0 :
      retDat = 0xffffffff + retDat + 1

    return retDat


#--------------------------------------------------------------------------------------

def dispMon(id, mon, err, adcMsb, adcLsb, adcCfg):
    estr=""
    if (mon[1] != 0):
        if (err > mon[1]): estr = "**POV"
        if (err < mon[2]): estr = "**PUV"

#voltage = ((voltMSB[chNum]<<2) +
#                          ((voltLSB[chNum]>>6)&0x3))*rangeSel[chNum];
    MAX16046_RANGE_SELECT_0 =         5.46e-3
    MAX16046_RANGE_SELECT_1 =        2.73e-3
    MAX16046_RANGE_SELECT_2 =         1.36e-3
    MAX16046_RANGE_SELECT_3 =         0.0

    idx = ((id-1)//4)+1; #1,2,3
    shiftBy= ((id-1) % 4) *2; #0,2,4,6
    vRange=0;

    if (idx<len(adcCfg)):
        vRange= (adcCfg[idx] >> shiftBy) & 0x3
    
    #print ('id = = %d, idx = %d  shiftBy= %d' %(id, idx, shiftBy))

    strOver=" noOver "
    strUnder=" noUnder "
    str=" noRng "
    strErr=" noRngErr "
    if (vRange == 0):
        strOver = "%2.2f  " %((mon[1]<<2)*MAX16046_RANGE_SELECT_0)
        strUnder = "%2.2f  " %((mon[2]<<2)*MAX16046_RANGE_SELECT_0)
        str = "%2.3f  " %(((adcMsb<<2)+((adcLsb>>6)&0x3))*MAX16046_RANGE_SELECT_0)
        strErr = "%2.2f  " %((err<<2)*MAX16046_RANGE_SELECT_0)
    if (vRange == 1):
        strOver = "%2.2f  " %((mon[1]<<2)*MAX16046_RANGE_SELECT_1)
        strUnder = "%2.2f  " %((mon[2]<<2)*MAX16046_RANGE_SELECT_1)
        str = "%2.3f  " %(((adcMsb<<2)+((adcLsb>>6)&0x3))*MAX16046_RANGE_SELECT_1)
        strErr = "%2.2f  " %((err<<2)*MAX16046_RANGE_SELECT_1)
    if (vRange == 2):
        strOver = "%2.2f  " %((mon[1]<<2)*MAX16046_RANGE_SELECT_2)
        strUnder = "%2.2f  " %((mon[2]<<2)*MAX16046_RANGE_SELECT_2)
        str = "%2.3f  " %(((adcMsb<<2)+((adcLsb>>6)&0x3))*MAX16046_RANGE_SELECT_2)
        strErr = "%2.2f  " %((err<<2)*MAX16046_RANGE_SELECT_2)
    if (vRange == 3):
        strOver = "%2.2f  " %((mon[1]<<2)*MAX16046_RANGE_SELECT_3)
        strUnder = "%2.2f  " %((mon[2]<<2)*MAX16046_RANGE_SELECT_3)
        str = "%2.3f  " %(((adcMsb<<2)+((adcLsb>>6)&0x3))*MAX16046_RANGE_SELECT_3)
        strErr = "%2.2f  " %((err<<2)*MAX16046_RANGE_SELECT_3)

    PwrMon[id][2] =  str + strOver + strUnder
    PwrMon[id][3] =  strErr  + estr
  
#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
def updatePWRMON():
    ####  Power monitor look like an eeprom except address
    ####   codes 0x94-0x9B act as command to change access mode
    bus = "CpiB2"
    dev = 0xa0
  
    cmdI2c = instrSdu.getI2cBus(bus)  # Used to write commands.
    cmdI2c.selectGpio(dev)   # 

    eepI2c = instrSdu.getI2cBus(bus)
    eepI2c.selectEeprom(dev,0) # 1 byte address eeprom at 0xa0

    cmdI2c.writeGpio(0x98) # Enable  Extended Access.
    cmdI2c.writeGpio(0x9B) # Disable Eeprom Access.

    cmdI2c.writeGpio(0x00) # Set Extended address 0, Adc 1-8
    adc_1 = eepI2c.readEeprom(0x95, 0x11) # Do block read of 16 bytes + count
    cmdI2c.writeGpio(0x10) # Set Extended address 0x10, Adc 9-12 + fail
    adc_9 = eepI2c.readEeprom(0x95, 0x0f) # Do block read of 14 bytes + count

    cmdI2c.writeGpio(0x99) # Disable Extended Access.
    cmdI2c.writeGpio(0x9A) # Enable  Eeprom Access.

    cmdI2c.writeGpio(0x00) # Set Eeprom address 0x00, errLatch data.
    errLatch = eepI2c.readEeprom(0x95, 0x10) # Do block read of 15 bytes + count

    cmdI2c.writeGpio(0x0f) # Set Eeprom address 0x0f, Adc range settings.
    adcCfg   = eepI2c.readEeprom(0x95, 0x11) # Do block read of 16 bytes + count

    cmdI2c.writeGpio(0x23) # Set Eeprom address 0x23, Mon1-5 cfg
    mon1Cfg  = eepI2c.readEeprom(0x95, 0x10) # Do block read of 15 bytes + count
    cmdI2c.writeGpio(0x32) # Set Eeprom address 0x32, Mon6-10 cfg
    mon6Cfg  = eepI2c.readEeprom(0x95, 0x10) # Do block read of 15 bytes + count
    cmdI2c.writeGpio(0x41) # Set Eeprom address 0x41, Mon11-12 cfg
    mon11Cfg  = eepI2c.readEeprom(0x95, 0x10) # Do block read of 15 bytes + count

    cmdI2c.writeGpio(0x9B) # Disable Eeprom Access.

    usrId  = eepI2c.readEeprom(0x5c, 1)
    cfgLck = eepI2c.readEeprom(0x5d, 1)
  
    if (cfgLck[0] & 2):
        PwrMon[0][3] = " Locked"
    else:
        PwrMon[0][3] = " Not Locked"
        
    dispMon(4,  mon1Cfg[10:], errLatch[7],  adc_1[7], adc_1[8], adcCfg)
    dispMon(5,  mon1Cfg[13:], errLatch[8],  adc_1[9], adc_1[10], adcCfg)
    dispMon(6,  mon6Cfg[1:],  errLatch[9],  adc_1[11], adc_1[12], adcCfg)
    dispMon(7,  mon6Cfg[4:],  errLatch[10], adc_1[13], adc_1[14], adcCfg)
    dispMon(8,  mon6Cfg[7:],  errLatch[11], adc_1[15], adc_1[16], adcCfg)
    dispMon(9,  mon6Cfg[10:], errLatch[12], adc_9[1], adc_9[2], adcCfg)
    dispMon(10,  mon6Cfg[13:], errLatch[13], adc_9[3],adc_9[4],  adcCfg)
    dispMon(11,  mon11Cfg[1:], errLatch[14], adc_9[5],adc_9[6],  adcCfg)

    PwrMon[12][2] = "Slot= %d " %(errLatch[1] &0xf)

#################################################

if __name__ == "__main__":
    """
        Main entry.
    """

    InstrSlot.setSlots('PHX_SDU', 'Seg1')
    findSlots()
    assignReg, assignInstr = InstrSlot.setInstrument('_Slot45.SDU', 'PHX_SDU', 'Seg1')
    globals()["Sdu_Reg"]  = assignReg
    globals()["instrSdu"] = assignInstr

    stateInit()


    getCommand()



