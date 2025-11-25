#!/usr/bin/python3


# Import modules.
import sys, getopt, traceback, os, string, time
from stat import *

PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../utils")
sys.path.append(UTIL_PATH)
sys.path.append("~/BR/")
import InstrSlot

sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')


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

g_phaseCompSamples = 1
g_tverSlotSelect = -1

#NOTE: 0x300000 = clear COL_ERR and NAK_ERR bits
#      0x D0000 = clear NSI_ERR, RD_ERR, and WR_ERR bits
#      0x   400 = 24nS SDA_DLY
#      0x    50 = select PORT = 1
#      0x     4 = select SPEED = 400KHz
I2CCSR_INIT = 0x3D0454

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
TCalResource = {
            # [alias, desc, value]
            0: ['[TSS]',  '[TSS] TCal Signal Slot Select   ',  '', ''],  \
            1: ['[SOR]',  '[SOR] Slot Ouput Routing        ',       '', ''],  \
            2: ['[PCI]',  '[PCI] Phase Comparator Input    ',   '', ''],  \
            3: ['[TRS]',  '[TRS] TCal Reference Select     ',    '', ''],  \
            4: ['[PCD]',  '[PCD] Phase Comparator DAC      ',     '', ''],  \
            5: ['[PCS]',  '[PCS] Phase Comparator Samples  ',  '', ''],  \
            6: ['',       '      Phase Comparator Status   ',  '', ''],  \
          }

ABusResource = {
            # [alias, desc, value_1, value_2, value_3]
            0: ['[ABUS1]',   'ABUS1 Relay (K15)          ',    '', ''], \
            1: ['[ABUS2]',   'ABUS2 Relay (K16)          ',    '', ''], \
            2: ['[ABUS3]',   'ABUS3 Relay (K17)          ',    '', ''], \
            3: ['[ABUS4]',   'ABUS4 Relay (K18)          ',    '', ''], \
            4: ['[ABLS]',    'ABLS ABUS Local Sense (K19)     ',  '', ''], \
            5: ['[ABDA]',    'ABDA ABUS DAC to ABUS3/4 (K14)  ',  '', ''], \
            6: ['[ABD]',     '[ABD]  ABUS DAC Value             ', '', '']
          }

I2CResource = {
            # [alias, desc, value]
            0: ['[I2CSS]',  'I2C Slot Select',  '', ''],  \
            1: ['[GPIOA]',  'GPIO Address',     '', ''],  \
            2: ['[GPIOD]',  'GPID Data',        '', ''],  \
          }

TVerResource = {
            # [alias, desc, value]
            0: ['[TVSS]',   '[TVSS] TVer Slot Select     ',  '', ''],  \
            1: ['[TVCS]',   '[TVCS] TVer Channel Select  ',  '', ''],  \
            2: ['[TVLB]',   '[TVLB] TVer LoopBack        ',     '', ''],  \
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

LBCSR = {
            #  [alias]        desc             value_1, value_2
            0: ['' , '0:  DIAG_MODE',         '',   ''],  \
            #1: ['' , '1:  XMODE'    ,         '',   ''],  \
            2: ['' , '2:  PWR_EN'   ,         '',   ''],  \
            3: ['' , '3:  BP_LB_PRESENT' ,    '',   ''],  \
            4: ['' , '4:  HVAUTHZD' ,         '',   ''],  \
            5: ['' , '5:  LB_PRESENT'  ,      '',   '']   \
          }

GPIO = {
            #  [alias]        desc                     value_1, value_2
            0: ['I2CSS' , 'I2C Slot Select',         '',   ''],  \
            1: ['GPIOA' , 'GPIO Address'   ,         '',   ''],  \
            2: ['GPIOD' , 'GPIO Data'      ,         '',   ''],  \
            3: ['SL0' ,   'SLot 0 Data' ,            '',   ''],  \
          }
GPIOSLOTS = {
            #  [alias]        desc       value_1, value_2
            0: ['SL0' ,   'Slot  0' ,    '',   ''],  \
            1: ['SL1' ,   'Slot  1' ,    '',   ''],  \
            2: ['SL2' ,   'Slot  2' ,    '',   ''],  \
            3: ['SL3' ,   'Slot  3' ,    '',   ''],  \
            4: ['SL4' ,   'Slot  4' ,    '',   ''],  \
            5: ['SL5' ,   'Slot  5' ,    '',   ''],  \
            6: ['SL6' ,   'Slot  6' ,    '',   ''],  \
            7: ['SL7' ,   'Slot  7' ,    '',   ''],  \
            8: ['SL8' ,   'Slot  8' ,    '',   ''],  \
            9: ['SL9' ,   'Slot  9' ,    '',   ''],  \
           10: ['SL10' ,  'Slot 10' ,    '',   ''],  \
           11: ['SL11' ,  'Slot 11' ,    '',   ''],  \
           12: ['SL12' ,  'Slot 12' ,    '',   ''],  \
           13: ['SL13' ,  'Slot 13' ,    '',   ''],  \
           14: ['SL14' ,  'Slot 14' ,    '',   ''],  \
           15: ['SL15' ,  'Slot 15' ,    '',   ''],  \
           16: ['SL16' ,  'Slot 16' ,    '',   ''],  \
           17: ['SL17' ,  'Slot 17' ,    '',   ''],  \
           18: ['SL18' ,  'Slot 18' ,    '',   ''],  \
           19: ['SL19' ,  'Slot 19' ,    '',   ''],  \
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


TCal1Group = {
            'K1' :['R_SL_0_6_E',0], \
            'K2' :['R_SL_1_7_O',1], \
            'K3' :['R_SL_8_14_E',2], \
            'K4' :['R_SL_9_15_O',3], \
            'K5' :['R_SL_16_19_1',4], \
          }

TCal2Group = {
            'K6' :['R_SL_0_7',0], \
            'K7' :['R_SL_8_15',1], \
            'K8' :['R_SL_16_19_2',2], \
          }


TCal3Group = {
            'K9'  :['R_SL_0_15',0], \
            'K10' :['R_SL_0_19_1',1], \
            'K11' :['R_SL_0_19_2',2], \
            }

TCal4Group = {
            'K12' :['R_PCOMP_IN',0], \
            'K13' :['R_PCOMP_OUT',1], \
            }

#NOTE: These lists must match the above groups in size or bad things happen
REG_NEW_1 = {
            'K1' :[0x10000, 0x1],   \
            'K2' :[0x40000, 0x4],   \
            'K3' :[0x100000, 0x10],   \
            'K4' :[0x400000, 0x40],   \
            'K5' :[0x1000000, 0x100],   \
            }
REG_NEW_2 = {
            'K6' :[0x4000000, 0x400],   \
            'K7' :[0x10000000, 0x1000],   \
            'K8' :[0x40000000, 0x4000],   \
            }
REG_NEW_3 = {
            'K9' :[0x10000, 0x1],   \
            'K10' :[0x40000, 0x4],   \
            'K11' :[0x100000, 0x10],   \
            }

REG_NEW_4 = {
            'K12' :[0x400000, 0x40],   \
            'K13' :[0x1000000, 0x100],   \
            }

ABUSGroup = {
            'ABUS1' :  0x1, \
            'ABUS2' :  0x2, \
            'ABUS3' :  0x4, \
            'ABUS4' :  0x8, \
            'ABLS'  :  0x10, \
          }


#####################################

# the list of SDU register
# general commands work with these register fields
Registers = {
            1:REG_NEW_1,   \
            2:REG_NEW_2,   \
            3:REG_NEW_3,   \
            4:REG_NEW_4,   \
            }


RegisterAddr = {
                1:Sdu_Segment.CBIT000_OUT, \
                2:Sdu_Segment.CBIT000_OUT, \
                3:Sdu_Segment.CBIT016_OUT, \
                4:Sdu_Segment.CBIT016_OUT, \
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
            1:(0,                                  \
               0,                                  \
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
            5:(Sdu_Segment.LB_CSR_LB_PRESENT_WE,   \
               Sdu_Segment.LB_CSR_LB_PRESENT_OE,   \
               Sdu_Segment.LB_CSR_LB_PRESENT_FRC)  \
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

SlotToCBITs = {
#                       K11, K10, K9, K8, K7, K6, K5, K4, K3, K2, K1
                       #          K9
    0:(0x00010000),  \
                       # none
    1:(0x00000000),  \
                       #          K9,                             K1
    2:(0x00010001),  \
                       #                                       K2 
    3:(0x00000004),  \
                       #          K9,         K6,                 K1 
    4:(0x00010401),  \
                       #                      K6,             K2 
    5:(0x00000404),  \
                       #          K9,         K6 
    6:(0x00010400),  \
                       #                      K6 
    7:(0x00000400),  \
                       #     K10, K9,     K7   
    8:(0x00051000),  \
                       #     K10,         K7   
    9:(0x00041000),  \
                       #     K10, K9,     K7,             K3 
    10:(0x00051010), \
                       #     K10,         K7,         K4 
    11:(0x00041040), \
                       #     K10, K9,                     K3 
    12:(0x00050010), \
                       #     K10                      K4 
    13:(0x00040040), \
                       #     K10, K9 
    14:(0x00050000), \
                       #     K10 
    15:(0x00040000), \
                       #K11,                      K5 
    16:(0x00100100), \
                       #K11, K10,     K8,         K5 
    17:(0x00144100), \
                       #K11 
    18:(0x00100000), \
                       #K11, K10,     K8 
    19:(0x00144000), \
    }

#These are the expected CBIT patterns to be checked
#against when determining what slot is selected by
#the TCal relay tree
CBIT_ToSlot = {
    0x00010000:(0),  \
    0x00000000:(1),  \
    0x00010001:(2),  \
    0x00000004:(3),  \
    0x00010401:(4),  \
    0x00000404:(5),  \
    0x00010400:(6),  \
    0x00000400:(7),  \
    0x00051000:(8),  \
    0x00041000:(9),  \
    0x00051010:(10), \
    0x00041040:(11), \
    0x00050010:(12), \
    0x00040040:(13), \
    0x00050000:(14), \
    0x00040000:(15), \
    0x00100100:(16), \
    0x00144100:(17), \
    0x00100000:(18), \
    0x00144000:(19), \
    }

# Group types
# groupType = {groupTypeNumber:groupName}
# New group can be added.
# Define new group as a dictionary (see exist group definitions)
# and add it to groupType.
# Then add new group name to the allSwitchByGroup dictionary.
# The state group section must be changed too.
groupType = {
            1:'TCal1',      \
            2:'TCal2',      \
            3:'TCal3',      \
            4:'TCal4',      \
            }

# Collection of the all switches
# For a new switch simply add it to appropriate group.
# New group should be desribed in groupType
allSwitchByGroup = {1:TCal1Group, 2:TCal2Group, 3:TCal3Group, 4:TCal4Group}

# allSwState dictionary contains information about switches's states
# format of allSwState {SwitchName:[0/1(open/close),'text']}
allSwState        = {}

# allStateByGroup dictionary contains information about switches's states
# format of allStateByGroup {groupTypeNumber:groupState}
# groupState = {SwitchName:[open/close, string]}}
allSwStateByGroup = {}

# If new group of the switches is added the stateInit function
# must be modified too.

TCal1State = {} # {SwitchName:[0/1(open/close),'text']}
TCal2State = {} # {SwitchName:[0/1(open/close),'text']}
TCal3State = {} # {SwitchName:[0/1(open/close),'text']}
TCal4State = {} # {SwitchName:[0/1(open/close),'text']}


# command aliases
# {'alias':'command',...}
alias = {
#         'CB1'   :'CBIT1',     \
#         'CB0'   :'CBIT0',     \
         'CL'    :'CLOSE',     \
#         'CON'   :'LBCSRON',   \
#         'COFF'  :'LBCSROFF',  \
#         'OF'    :'LBOFF',     \
#         'ON'    :'LBON',      \
         'OP'    :'OPEN',      \
         'TSS'    :'TCALSLOTSEL', \
         'SOR'    :'TCALSLOTROUTE', \
         'PCI'    :'PHASECOMPINPUT', \
         'TRS'    :'TCALREFSEL', \
         'PCD'    :'PHASECOMPDAC', \
         'PCS'    :'PHASECOMPSAMP', \
         'ABR'    :'ABUSRLYS', \
         'ABD'    :'ABUSDAC', \
         'FBI'    :'FBINFO', \
         'TVSS'   :'TVERSLOTSEL', \
         'TVCS'   :'TVERCHANSEL' \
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
#            print("command found %s\n" %strCmd)
            if cmd == strCmd :
                cmdLst.append(numCmd)
        numCmd += 1


    if len(cmdLst) == 0 :
        printError('Invalid command line: %s' %line)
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
            printError('Wrong command line args: %s' %line)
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
                #regBits = weBit & ~swBit
                regBits = weBit
                print("cmdOpen writing 0x%x" %regBits)
                print("cmdOpen writing to regNum %d" %regNum)

                Sdu_Reg.write(RegisterAddr[regNum], regBits)

    #Update relay display
    readReg()

    #Unique for MainStreet - since relays are driven by CBITS, update CBITS when relays are changed
    updateCBIT01()

    #Unique for MainStreet - Need to update these status as they are changed by relay settings.
    updateTcalSlotSel()
    updateTcalSlotRoute()
    updatePhaseCompInput()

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
                print("cmdClose writing 0x%x" %regBits)
                print("cmdClose writing to regNum %d" %regNum)

                Sdu_Reg.write(RegisterAddr[regNum], regBits)

    #Update relay display
    readReg()
    
    #Unique for MainStreet - since relays are driven by CBITS, update CBITS when relays are changed
    updateCBIT01()

    #Unique for MainStreet - Need to update these status as they are changed by relay settings.
    updateTcalSlotSel()
    updateTcalSlotRoute()
    updatePhaseCompInput()

    return retVal

#Set TCal Relay MUX
def cmdTCALSLOTSEL(argLst):

    retVal = True

    argVal = argLst[0]
    regBits0 =  SlotToCBITs[argVal] & 0xFFFF
    regBits16 = (SlotToCBITs[argVal] & 0x3F0000) >> 16
    regBits0 += (Sdu_Segment.CBIT000_OUT_DATA_WE)
    regBits16 += 0x3F0000  #(Sdu_Segment.CBIT016_OUT_DATA_WE)
#    print ("cmdTCALSS! - regBits0 = 0x%x\n" %regBits0)
#    print ("cmdTCALSS! - regBits16 = 0x%x\n" %regBits16)
    Sdu_Reg.write(Sdu_Segment.CBIT000_OUT, regBits0)
    Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, regBits16)

    updateTcalSlotSel()

    return retVal

#Set TCal Slot Tree Ouput Routing
#either to Phase Comparator or IMA OUT
def cmdTCALSLOTROUTE(argLst):

    retVal = True
    wrVal = 0

    argVal = argLst[0]
    if argVal == 'PC':
        print("cmdSOR select Phase Comp")
        wrVal = 0x0000 #K13 Open   - Put in CBIT016_OUT
    if argVal == 'IMA':
        wrVal = 0x0100 #K13 Closed - Put in CBIT016_OUT
        print("cmdSOR select IMA_OUT")

    weVal = 0x01000000

    regBits =  weVal | wrVal
    print("cmdSOR regBits = 0x%x" %regBits)
    Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, regBits)

    updateTcalSlotRoute()

    return retVal

#Set TCal Phase Comparator input
#Either SlotTree or IMA IN
def cmdPHASECOMPINPUT(argLst):
    retVal = True

    argVal = argLst[0]
    if argVal == 'ST':
        print("cmdPHASECOMPINPUT select Slot Tree")
        wrVal = 0x0000 #K12 Open   - Put in CBIT016_OUT
    if argVal == 'IMA':
        print("cmdPHASECOMPINPUT select IMA_IN")
        wrVal = 0x0040 #K12 Closed - Put in CBIT016_OUT

    weVal = 0x00400000

    regBits =  weVal | wrVal
    Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, regBits)

    updatePhaseCompInput()

    return retVal

#Select TCal reference slot
def cmdTCALREFSEL(argLst):
    retVal = True

    argVal = argLst[0]
    print("cmdTCALREFSEL %d" %argVal)

    Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT)

    #NOTE: 0x30000000 = RD_RST, START
    #      0x D000000 = STOP, MODE = WR_SHIFT, SHFT_CNT = byte 1 and byte 0 shifted
    #      0x    6000 = enable finger board power
    #      0x      48 = ref I2C DAC address 
    regBits = 0x3D006048 | ((argVal & 0x1F) << 8)
    #print ("cmdTCALREFSEL regBits = 0x%x" %regBits)
    Sdu_Reg.write(Sdu_Segment.I2C_WR, regBits)

    updateTcalRefSel()

    return retVal

#set specified DAC
def setDAC(dacName, dacVal):
    dacNameOK = False

    #Dummy write to shift out bits
    if (dacName == 'PCD'):
        addrByte = 0x11
        dacNameOK = True

    if (dacName == 'ABD'):
        addrByte = 0x10
        dacNameOK = True

    if (dacNameOK == True):
        #print ('setDAC - DAC name = %s' %dacName)
        #Clear R/W error, OE, Port 1, Speed 6.25MHz
        Sdu_Reg.write(Sdu_Segment.SPI_CSR, 0x30DD5)
    
        #Set CS inactive - must be done before/after write to DAC
        Sdu_Reg.write(Sdu_Segment.SPI_WR, 0x0)

        dacFlt = float(dacVal)
        #print"dacFlt = %f" %dacFlt

        regBits = int(abs(dacFlt / 0.000305176))

        if (float(dacVal) < 0):
            regBits = 0xFFFF - int(regBits)

        #print"setDAC regBits = 0x%x" %regBits

        byte2 = (regBits & 0xFF) << 16  #Shift lower byte
        byte1 = (regBits & 0xFF00)
        byte0 = addrByte

        dacBits = 0xF000000 | byte2 | byte1 | byte0
        #print"setDAC dacBits = 0x%x" %dacBits

        Sdu_Reg.write(Sdu_Segment.SPI_WR, dacBits)

        Sdu_Reg.write(Sdu_Segment.SPI_WR, 0x0)  #Set CS inactive

#Setting of phase comparator DAC
def cmdPHASECOMPDAC(argLst):
    retVal = True

    argVal = argLst[0]
    #print"cmdPHASECOMPDAC set V = %f" %argVal

    setDAC('PCD', argVal)
    updateDAC('PCD')

    return retVal

#Set number of phase comparator samples
def cmdPHASECOMPSAMP(argLst):
    retVal = True
    global g_phaseCompSamples

    argVal = argLst[0]
    print("cmdPHASECOMPSAMP %d" %argVal)

    g_phaseCompSamples = argVal

    updatePhaseCompSamp()

    return retVal

def cmdABUSRLYS(argLst):
    retVal =  True

    argVal = argLst[0]
    print("cmdABUSRLYS %s" %argVal)
    rlyBits = 0

    for argVal in argLst:
        if argVal in ABUSGroup:
                rlyBits |= ABUSGroup[argVal]
        else:
            if argVal == 'ALLO':
                rlyBits = 0x0
                Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, 0x04000000)
            if argVal == 'ALLC':
                rlyBits = 0xF
                Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, 0x04000400)
            if argVal == 'ABLS':  #DAC local sense
                rlyBits = 0x10
            if argVal == 'ABLSO':  #Disconnect DAC local sense
                rlyBits = 0x00
            if argVal == 'ABDA':  #Connect ABUS DAC to ABUS
                Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, 0x04000400)
            if argVal == 'ABDAO':  #Disconnect ABUS DAC to ABUS
                Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, 0x04000000)

    #print"cmdABUSRlys rlyBits = 0x%x" %rlyBits

    Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT)

    #5 bits for writing - need to either cache pevious value
    #or read-modify-write
    #AB1   K15  0x1
    #AB2   K16  0x2
    #AB3   K17  0x4
    #AB4   K18  0x8
    #DACLS K19  0x10
    regBits = 0x3D00004A | ((~rlyBits & 0x1F) << 8)  #NOTE: Invert before writing
    Sdu_Reg.write(Sdu_Segment.I2C_WR, regBits)

    updateABusRlys()

    return retVal

#Setting of ABUS DAC
def cmdABUSDAC(argLst):
    retVal = True

    argVal = argLst[0]
    #print"cmdABUSDAC set V = %f" %argVal

    setDAC('ABD', argVal)
    updateDAC('ABD')

    return retVal

def cmdFBINFO(argLst):
    retVal = TRUE

    updateFBInfo()

    return retVal

#Select TVer Slot
def cmdTVERSLOTSEL(argLst):

    retVal = True

    argVal = argLst[0]

    Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT) # Clear errors, select user I2C bus
    clearI2cSelectMux()

    selectBase = 0x3D000000 #RD_RST, START, STOP, WR_SHFT, 2-byte shift

    global g_tverSlotSelect
    tverSlotSel = g_tverSlotSelect

    byte0 = 0xE0 | (int(tverSlotSel / 8) * 2)
    byte1 = ((1 << (tverSlotSel % 8)) << 8)

    selectBits = selectBase | byte1 | byte0
    resetBits = selectBase | byte0

    Sdu_Reg.write(Sdu_Segment.I2C_WR, selectBits) #Set up I2C MUX

    updateTVerSlotSel()

    return retVal

#Select TVer Channel
def cmdTVERCHANSEL(argLst):

    retVal = True

    #if (g_TVerSlot == -1):
    #    returnfalse

    argVal = argLst[0]

    slot = int(argVal)
    fbSlotName = 'FingerSlot%s' %slot

    try:
        lbrdRsrc = TesterBus.Resource("PHX_MAINSTREET")
    except:
        print("CANNOT FIND PHX_MAINSTREET!!!!!")
        return

    lbrd = lbrdRsrc.getFirstRsrcItem().getInstrument()

    try:
        fbMod = lbrd.getModule(fbSlotName)
    except:
        print("OOPS!, slot %d has no finger board!" %slot)
    else:
        modName = fbMod.getInstrId().getPartName()

    #EXPERIMENTAL for TVer FB
    if (modName == "PHX_FINGER_TIMEVER"):
        Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT) # Clear errors, select user I2C bus
        Sdu_Reg.write(Sdu_Segment.I2C_WR, selectBits) #Set up I2C MUX
        Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D00FF30) #Start with all GPIO bits high
        Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D00BF30) #Toggle RST bit low
        Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D00FF30) #Put RST bit back high
        Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D00F730) #Put CS low to start 56 bit transfer

        #__FIX_ME__  Need to build channel selection string here
        #NOTE: At the end of the shifting the first bit is at 55
        bitCnt = 0
        for bitCnt in range(56):
            #if (bitCnt == 55): #CBIT 00, K107
            if (bitCnt == 52): #CBIT 03, K108
                Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D00E730) #CLK low, DATA high to close relay
                Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D00F730) #CLK high to clock data out
                print("Setting bit %d low" %bitCnt)
            else:
                Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D00C730) #CLK low, DATA low to open relay
                Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D00D730) #CLK high to clock data out
                print("Setting bit %d high" %bitCnt)

                bitCnt = bitCnt + 1

                Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D00FF30) #Set CS/ back to high to latch 56 bit data 

    updateTVerChanSel()

    return retVal

#======================================================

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
            print('%x cbBits = %x' %(cb, cbBits[cb][1]))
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


"""
           Section of checking general command arguments
"""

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


def checkTCALSLOTSEL(argLst):

    val = int(argLst[0],10)
    if val < 0 or val > 100 :
        return False, arglst
    retLst = [val]

    return True, retLst

def checkTCALSLOTROUTE(argLst):

    return True, argLst


def checkPHASECOMPINPUT(argLst):

    return True, argLst


def checkTCALREFSEL(argLst):

    val = int(argLst[0],10)
    if val < 0 or val > 100 :
        return False, arglst
    retLst = [val]

    return True, retLst

def checkPHASECOMPDAC(argLst):

    val = float(argLst[0])
    if val < -2.0 or val > +3.0 :
        return False, arglst
    retLst = [val]

    return True, retLst

def checkPHASECOMPSAMP(argLst):

    val = int(argLst[0],10)
    if val > 100000 :
        return False, arglst
    retLst = [val]

    return True, retLst

def checkABUSRLYS(argLst):

    for argVal in argLst:
        if (argVal == 'ALLO'):
            return True, argLst
        if (argVal == 'ALLC'):
            return True, argLst
        if (argVal == 'OPEN'):
            return True, argLst
        if (argVal == 'CLOSE'):
            return True, argLst
        if (argVal == 'ABLS'):
            return True, argLst
        if (argVal == 'ABLSO'):
            return True, argLst
        if (argVal == 'ABDA'):
            return True, argLst
        if (argVal == 'ABDAO'):
            return True, argLst

        if (argVal in ABUSGroup):
            return True, argLst

    return False, arglst

def checkABUSDAC(argLst):

    val = float(argLst[0])
    if val < -2.0 or val > +3.0 :
        return False, arglst
    retLst = [val]

    return True, retLst

def checkFBINFO(argLst):


    return True, argLst


def checkTVERSLOTSEL(argLst):

    val = int(argLst[0],10)
    if val < 0 or val > 100 :
        return False, arglst
    retLst = [val]

    return True, retLst

def checkTVERCHANSEL(argLst):

    val = int(argLst[0],10)
    if val < 0 or val > 96 :
        return False, arglst
    retLst = [val]

    return True, retLst

#==============================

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
                'TcalSlotSel', \
                'TcalSlotRoute', \
                'PhaseCompInput', \
                'TcalRefSel', \
                'PhaseCompDAC',  \
                'PhaseCompSamp',  \
                'ABusRlys',  \
                'ABusDAC',  \
                'FBInfo',  \
                'TVerSlotSel', \
                'TVerChanSel', \
                'CBIT01',   \
                'TEMP',     \
                'LBONOFF',  \
                'LBCSR'     \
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


def updateTcalSlotSel(): 
    ###### update TSS ######
    tcalSlotSel = getTCalSlotSel()
    #if tcalSlotSel == -1:
    #If we found a bogus slot setting, select slot 0
    #regBits0 =  SlotToCBITs[0] & 0xFFFF
    #regBits16 = (SlotToCBITs[0l] & 0x3F0000) >> 16
    # regBits0 += (Sdu_Segment.CBIT000_OUT_DATA_WE)
    # regBits16 += 0x3F0000 
    # Sdu_Reg.write(Sdu_Segment.CBIT000_OUT, regBits0)
    # Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, regBits16)
    # tcalSlotSel = 0
        
    #print ("updateTcalSlotSel! - selected slot = %d\n" %tcalSlotSel)
    updateCBIT01() #update CBIT display
    TCalResource[0][2] = '%d' %tcalSlotSel

def getTCalSlotSel():
    ###### get TSS ######
    regBits0  = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT000_OUT)) & 0x5555
    regBits16 = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT016_OUT)) & 0x15
    regBits = regBits0 | (regBits16 << 16)
    #print ('geteTCalSlotSel! - regBits = 0x%x\n' %regBits)
    if regBits in CBIT_ToSlot:
        tcalSlotSel = CBIT_ToSlot[regBits]
    else:
        tcalSlotSel = -1

    readReg()  #Update relay status

    return tcalSlotSel

#K13
def updateTcalSlotRoute(): 
    ###### update SOR ######
    tcalSlotRoute = getTCalSlotRoute()
    TCalResource[1][2] = '%s' %tcalSlotRoute

    readReg()  #Update relay status

def getTCalSlotRoute():
    ###### get SOR ######
    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT016_OUT)) & 0x100
    if regBits == 0x0:
        tcalSlotRoute = 'PHASE_COMP'
    else:
        tcalSlotRoute = 'IMA_OUT'

    return tcalSlotRoute

#K13
def updatePhaseCompInput(): 
    ###### update PCI ######
    phaseCompIn = getPhaseCompIn()
    TCalResource[2][2] = '%s' %phaseCompIn

    readReg()  #Update relay status

def getPhaseCompIn():
    ###### get PCI ######
    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT016_OUT)) & 0x40
    if regBits == 0x0:
        phaseCompIn = 'SLOT_TREE'
    else:
        phaseCompIn = 'IMA_IN'

    return phaseCompIn

#TCal Reference Select set via I2C
def updateTcalRefSel(): 
    ###### update TRS ######
    tcalRefSel = getTcalRefSel()
    TCalResource[3][2] = '%d' %tcalRefSel

def getTcalRefSel():
    ###### get TRS ######
    Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT)
    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x14000049) #START, WR_SHFT, 1 byte shifted, read addr 0x48
    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x28000000) #RD_RST, STOP, RD_SHIFT, 1 byte shifted

    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_RD))

    tcalRefSel = regBits & 0x1F

    return tcalRefSel

def updateDAC(dacName): 
    ###### update DAC ######
    if (dacName == 'PCD'):
        dacVal = getDAC(dacName)
        TCalResource[4][2] = '%f' %dacVal

    if (dacName == 'ABD'):
        dacVal = getDAC(dacName)
        ABusResource[6][2] = '%f' %dacVal

def getDAC(dacName):
    ###### get DAC ######
    dacVal = 0.0
    dacNameOK = False

    #Dummy write to shift out bits
    if (dacName == 'PCD'):
        dacWr = 0xF000091
        dacNameOK = True

    if (dacName == 'ABD'):
        dacWr = 0xF000090
        dacNameOK = True

    if (dacNameOK == True):
        #print ('getDAC - DAC name = %s' %dacName)
        #print ('getDAC - dacWr = 0x%x' %dacWr)
        Sdu_Reg.write(Sdu_Segment.SPI_WR, 0x0)  #Set CS inactive

        Sdu_Reg.write(Sdu_Segment.SPI_WR, dacWr)

        Sdu_Reg.write(Sdu_Segment.SPI_WR, 0x0)  #Set CS inactive

        #This block is needed due to the way that the DAC shifts out the data
        Sdu_Reg.write(Sdu_Segment.SPI_WR, 0x0)  #Set CS inactive
        Sdu_Reg.write(Sdu_Segment.SPI_WR, 0xF000000)
        Sdu_Reg.write(Sdu_Segment.SPI_WR, 0x0)  #Set CS inactive

        regBits = Sdu_Reg.read(Sdu_Segment.SPI_RD)
        #print ('getDAC regBits = 0x%x' %regBits)

        Sdu_Reg.write(Sdu_Segment.SPI_WR, 0x0)  #Set CS inactive

        dacBits = ((regBits & 0xFF0000) >> 16) | (regBits & 0xFF00)
        #print ('getDAC dacBits = 0x%x' %dacBits)

        negVal = False
        if ((int(dacBits) & 0x8000) != 0):
            negVal = True
            dacBits = 0xFFFF - dacBits
            #print ('getDAC adjusted dacBits = 0x%x' %dacBits)

        dacVal = float(dacBits) * 0.000305176

        if (negVal == True):
            dacVal = dacVal * -1.0

    return dacVal

def updatePhaseCompDAC():
    ###### update PCD ######
    updateDAC('PCD')

def updatePhaseCompSamp(): 
    ###### update PCS ######
    phaseCompSamp = getPhaseCompSamp()
    TCalResource[5][2] = '%d' %phaseCompSamp

def getPhaseCompSamp():
    ###### get PCS ######
    global g_phaseCompSamples
    phaseCompSamp = g_phaseCompSamples

    return phaseCompSamp

def updateABusRlys():
    ##### update ABUS relays #####
    abusRlys = getABusRlys()
    #print ('updateABusRlys abusRlys = 0x%x' %abusRlys)

    #NOTE: 1 = OPEN
    if (int(abusRlys)& 0x1) == 0:
        ABusResource[0][2] = 'Closed'
    else:
        ABusResource[0][2] = 'Open'

    if (int(abusRlys)& 0x2) == 0:
        ABusResource[1][2] = 'Closed'
    else:
        ABusResource[1][2] = 'Open'

    if (int(abusRlys)& 0x4) == 0:
        ABusResource[2][2] = 'Closed'
    else:
        ABusResource[2][2] = 'Open'

    if (int(abusRlys)& 0x8) == 0:
        ABusResource[3][2] = 'Closed'
    else:
        ABusResource[3][2] = 'Open'

    if (int(abusRlys)& 0x10) == 0:
        ABusResource[4][2] = 'Closed'
    else:
        ABusResource[4][2] = 'Open'

    #Look for CBIT26 for K14
    regBits  = reg32Dat(Sdu_Reg.read(Sdu_Segment.CBIT016_OUT)) & 0x0400

    if (regBits != 0):
        ABusResource[5][2] = 'Closed'
    else:
        ABusResource[5][2] = 'Open'

def clearI2cSelectMux():
    Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT)
    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D0000E0) #Clear I2C MUX block 0
    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D0000E2) #Clear I2C MUX block 1
    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3D0000E4) #Clear I2C MUX block 2


def getABusRlys():
    ##### get ABUS relays #####

    Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT)
    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x1400004B) # START, WR_SHFT, 1 byte shifted, read addr 0x4A
    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x28000000) # RD_RST, STOP, 1 byte shifted

    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_RD))

    abusRlys = regBits & 0x1F

    return abusRlys

def updateABusDAC():
    ###### update ABD ######
    updateDAC('ABD')

def updateFBInfo():
    ##### Gather finger board info and update display #####
    try:
        lbrdRsrc = TesterBus.Resource("PHX_MAINSTREET")
    except:
        print("CANNOT FIND PHX_MAINSTREET!!!!!")
        return
    TesterBus.tbus.setS("HWContext.Resource","LoadBoardHandler")
    TesterBus.tbus.setS("CAP.Config.Reset","FullReset")
    if (lbrdRsrc.isEmpty()): # Trigger reload of loadboard if MainStreet not present. 
        try:
            lbrdRsrc = TesterBus.Resource("PHX_MAINSTREET")
        except:
            print("CANNOT FIND PHX_MAINSTREET!!!!!")
            return

    lbrd = lbrdRsrc.getFirstRsrcItem().getInstrument()

    for slot in range(20):
        Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT) # Clear errors, select user I2C bus
        clearI2cSelectMux()

        selectBase = 0x3D000000 #RD_RST, START, STOP, WR_SHFT, 2-byte shift

        byte0 = 0xE0 | (int(slot / 8) * 2)
        byte1 = ((1 << (slot % 8)) << 8)

        selectBits = selectBase | byte1 | byte0
        resetBits = selectBase | byte0
        #print ('updateFBInfo - regBits = 0x%x' %selectBits)

        Sdu_Reg.write(Sdu_Segment.I2C_WR, selectBits) #Set up I2C MUX

        Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x3C000030) #Access GPIO

        errorBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_CSR)) & 0x3F0000
        #Check for NACK errors

        if (errorBits == 0):
            #print ('Slot %d finger board found'  %slot)
            fbSlotName = 'FingerSlot%s' %slot
            #print (fbSlotName)
            try:
                fbMod = lbrd.getModule(fbSlotName)
            except:
                print("OOPS!, slot %d has no finger board!" %slot)
            else:
                modName = fbMod.getInstrId().getPartName()
                #print (modName)
            
                GPIOSLOTS[slot][2] = modName

                #see if TVer paddle board is installed
                if (modName == "PHX_FINGER_TIMEVER"):
                    Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT)
                    Sdu_Reg.write(Sdu_Segment.I2C_WR, selectBits) #Set up I2C MUX
                    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x14000031) # START, WR_SHFT, 1 byte shifted, read addr 0x30
                    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x28000000) # RD_RST, STOP, 1 byte shifted
                    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_RD))

                    errorBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_CSR)) & 0x3F0000
                    #Check for NACK errors

                    if (errorBits == 0):
                        tverBoardInstalled = regBits & 0x80
                        #print ("Found regBits of 0x%X for TVER finger board" %regBits)

                        #if bit 7 is pulled high then a TVer paddle board is installed
                        if (tverBoardInstalled == 1):
                            GPIOSLOTS[slot][3] = "TVer Board"

                #see what kind (if any) of chicklet is installed
                if (modName == "PHX_FINGER_CHICKLET"):
                    Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT)
                    Sdu_Reg.write(Sdu_Segment.I2C_WR, selectBits) #Set up I2C MUX
                    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x14000031) # START, WR_SHFT, 1 byte shifted, read addr 0x30
                    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x28000000) # RD_RST, STOP, 1 byte shifted
                    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_RD))

                    errorBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_CSR)) & 0x3F0000
                    #Check for NACK errors

                    if (errorBits == 0):
                        chickletdInstalled = regBits & 0x80
                        print("Found regBits of 0x%X for CHICKLET finger board" %regBits)
                        #if (tverBoardInstalled == 1):
                        #    GPIOSLOTS[slot][3] = "TVer Board"


        #Reset MUX
        Sdu_Reg.write(Sdu_Segment.I2C_WR, resetBits)

#NOTE: This has been replaced in the function updateFBInfo
def getFBInfo():
    ##### get Finger Board info #####
#    Sdu_Reg.write(Sdu_Segment.I2C_CSR, I2CCSR_INIT) # Clear errors, select user I2C bus

    #Read out I2C EEPROM on finger board
#    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x370000B1) #RD_RST, START, RD_SHFT, 3-byte shift, GPIO addr read
#    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x23000000) #RD_RST, RD_SHFT, 3-byte shift,
#    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_RD))
    #print ('getFBInfo - read 1 regBits = 0x%x' %regBits)

#    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x23000000) #RD_RST,  RD_SHFT, 3-byte shift
#    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_RD))
    #print ('getFBInfo - read 2 regBits = 0x%x' %regBits)

#    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x23000000)
#    regBits = reg32Dat(Sdu_Reg.read(Sdu_Segment.I2C_RD))
    #print ('getFBInfo - read 3 regBits = 0x%x' %regBits)

#    Sdu_Reg.write(Sdu_Segment.I2C_WR, 0x28000000) #RD_RST, STOP

    return 0

def updateTVerSlotSel(): 
    ###### update TVSS ######
    tverSlotSel = getTVerSlotSel()
    #if tcalSlotSel == -1:
    #If we found a bogus slot setting, select slot 0
    #regBits0 =  SlotToCBITs[0] & 0xFFFF
    #regBits16 = (SlotToCBITs[0l] & 0x3F0000) >> 16
    # regBits0 += (Sdu_Segment.CBIT000_OUT_DATA_WE)
    # regBits16 += 0x3F0000 
    # Sdu_Reg.write(Sdu_Segment.CBIT000_OUT, regBits0)
    # Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, regBits16)
        
    #print ("updateTVerSlotSel! - selected slot = %d\n" %tverSlotSel)
    TVerResource[0][2] = '%d' %tverSlotSel

def getTVerSlotSel():
    ###### get TVSS ######
    tverSlotSel = -1

    return tverSlotSel

def updateTVerChanSel(): 
    ###### update TVSS ######
    tverChanSel = getTVerChanSel()
    #if tcalSlotSel == -1:
    #If we found a bogus slot setting, select slot 0
    #regBits0 =  SlotToCBITs[0] & 0xFFFF
    #regBits16 = (SlotToCBITs[0l] & 0x3F0000) >> 16
    # regBits0 += (Sdu_Segment.CBIT000_OUT_DATA_WE)
    # regBits16 += 0x3F0000 
    # Sdu_Reg.write(Sdu_Segment.CBIT000_OUT, regBits0)
    # Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, regBits16)
        
    #print ("updateTVerChanSel! - selected slot = %d\n" %tverChanSel)
    TVerResource[1][2] = '%d' %tverChanSel

def getTVerChanSel():
    ###### get TVSS ######
    tverChanSel = -1

    return tverChanSel

#=======================================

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

    #Clear all CBITS 0 - 15
    Sdu_Reg.write(Sdu_Segment.CBIT000_OUT, 0xFFFF0000)

    #Clear all CBITS 16 - 21
    Sdu_Reg.write(Sdu_Segment.CBIT016_OUT, 0xFFFF0000)


    getCommand()



