#!/user/tools/Linux/bin/python


# Import modules.
import sys, getopt, traceback, os, string, time
from stat import *

PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.realpath(PROGPATH + "/../../utils")
sys.path.append(UTIL_PATH)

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
__processTHCTL = True

#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"
__logFile = "BringUpLog.txt"


try :
    import InstrGeneric
except :
    traceback.print_exc(file=open(__traceFile,"w"))
    print ('CAP server is offline. Program terminated.')
    sys.exit(1)

import InstrGeneric
import THCTL  # import the THCTL registers, ** assure path is in PYTHONPATH
from InstrGeneric import TesterBus # Make testerBus local for access.
from TesterBus import CAP # Make Cap local for access.

phex = TesterBus.CAP.phex

# Private names.
__version = "1.0b"
__date = "$Date:$"
__line = 0

__isError = False
__isWarning = False

Thctl_Reg    = None
Thctl_Segment = THCTL.SEG2.THC
instrThctl = None
                          
#################################################################
##### find THCTL slots

def findSlots() :

    retLst = []
    for lst in InstrSlot.slotIdName.values() :
        retLst.append(lst[0] + "." + lst[1])
    
    return retLst

#################################################################
    



# next couples contain:
# 1. xxxGroup dictionary. Format is:
#       {K-value:[switch name, number output order]}
#       start number is '0'. It can be any number. If it is not "0"
#       you should do the change in GUI __GetSwitchInfo__ too. The block of re-ordering
#       "switchNameLst" list.
#       Some switches have not K-value and fictive values are assigned.
#       The fictive K-value first character is 'F'.
# 2. Register filed dictionary - {'switch key':[write enable bit  ,write bit for a switch]}

#####################################

CalDMMGroup = {
                  'K1' :['R_BHG_DHG',0],  \
                  'K46':['O_BHS_DHS',1],  \
                  'K41':['O_BHS_DHF',2],  \
                  'K4' :['R_BHF_DHI',3],  \
                  'K42':['O_BHF_DHF',4],  \
                  'K3' :['R_BHF_DHF',5],  \
                  'K43':['O_BLF_DLF',6],  \
                  'K44':['O_BLS_DLF',8],  \
                  'K2' :['R_BLF_DLF',7],  \
                  'K45':['O_BLS_DLS',9]   \
              }

TH_DC_DMM      = {
                  'K44':[Thctl_Segment.TH_DC_DMM_O_BLS_DLF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_O_BLS_DLF_OFFSET],   \
                  'K41':[Thctl_Segment.TH_DC_DMM_O_BHS_DHF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_O_BHS_DHF_OFFSET],   \
                  'K1' :[Thctl_Segment.TH_DC_DMM_R_BHG_DHG_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_R_BHG_DHG_OFFSET],   \
                  'K4' :[Thctl_Segment.TH_DC_DMM_R_BHF_DHI_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_R_BHF_DHI_OFFSET],   \
                  'K43':[Thctl_Segment.TH_DC_DMM_O_BLF_DLF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_O_BLF_DLF_OFFSET],   \
                  'K42':[Thctl_Segment.TH_DC_DMM_O_BHF_DHF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_O_BHF_DHF_OFFSET],   \
                  'K2' :[Thctl_Segment.TH_DC_DMM_R_BLF_DLF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_R_BLF_DLF_OFFSET],   \
                  'K3' :[Thctl_Segment.TH_DC_DMM_R_BHF_DHF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_R_BHF_DHF_OFFSET],   \
                  'K45':[Thctl_Segment.TH_DC_DMM_O_BLS_DLS_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_O_BLS_DLS_OFFSET],   \
                  'K46':[Thctl_Segment.TH_DC_DMM_O_BHS_DHS_WE_OFFSET, \
                         Thctl_Segment.TH_DC_DMM_O_BHS_DHS_OFFSET]    \
                  }

#####################################

CalBackplGroup = {
                  'K22':['R_BHS_BHF',0],  \
                  'K25':['R_BHF_200K',1], \
                  'K24':['R_BHF_20K',2],  \
                  'K19':['O_BHF_BLF',3],  \
                  'K23':['R_BHF_BLF',4],  \
                  'K26':['R_BLS_BLF',5],  \
                  'K28':['R_BLS_GND',6],  \
                  'K27':['R_BLF_GND',7],  \
                  'K29':['R_BHG_GND',8]   \
                 }

TH_DC_GLBL     = {
                  'K25':[Thctl_Segment.TH_DC_GLBL_R_BHF_200K_WE_OFFSET,  \
                         Thctl_Segment.TH_DC_GLBL_R_BHF_200K_OFFSET],    \
                  'K24':[Thctl_Segment.TH_DC_GLBL_R_BHF_20K_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_GLBL_R_BHF_20K_OFFSET],     \
                  'K26':[Thctl_Segment.TH_DC_GLBL_R_BLS_BLF_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_GLBL_R_BLS_BLF_OFFSET],     \
                  'K22':[Thctl_Segment.TH_DC_GLBL_R_BHS_BHF_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_GLBL_R_BHS_BHF_OFFSET],     \
                  'K19':[Thctl_Segment.TH_DC_GLBL_O_BHF_BLF_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_GLBL_O_BHF_BLF_OFFSET],     \
                  'K23':[Thctl_Segment.TH_DC_GLBL_R_BHF_BLF_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_GLBL_R_BHF_BLF_OFFSET],     \
                  'K29':[Thctl_Segment.TH_DC_GLBL_R_BHG_GND_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_GLBL_R_BHG_GND_OFFSET],     \
                  'K28':[Thctl_Segment.TH_DC_GLBL_R_BLS_GND_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_GLBL_R_BLS_GND_OFFSET],     \
                  'K27':[Thctl_Segment.TH_DC_GLBL_R_BLF_GND_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_GLBL_R_BLF_GND_OFFSET]      \
                  }

#####################################

AnalogCalGroup = {
                  'K37':['R_BHS_BAB4',0],  \
                  'K36':['R_BHF_BAB3',1],  \
                  'K35':['R_BHS_BAB2',2],  \
                  'K38':['R_BLS_BAB2',3],  \
                  'K34':['R_BHF_BAB1',4],  \
                  'K39':['R_BLF_BAB1',5]   \
                 }

AnalogIMAGroup = {
                  'K30':['R_BAB1_DAB1',0], \
                  'K31':['R_BAB2_DAB2',1], \
                  'K32':['R_BAB3_DAB3',2], \
                  'K33':['R_BAB4_DAB4',3]  \
                 }

TH_DC_ABUS     = {
                  'K33':[Thctl_Segment.TH_DC_ABUS_R_BAB4_DAB4_WE_OFFSET, \
                         Thctl_Segment.TH_DC_ABUS_R_BAB4_DAB4_OFFSET],   \
                  'K32':[Thctl_Segment.TH_DC_ABUS_R_BAB3_DAB3_WE_OFFSET, \
                         Thctl_Segment.TH_DC_ABUS_R_BAB3_DAB3_OFFSET],   \
                  'K31':[Thctl_Segment.TH_DC_ABUS_R_BAB2_DAB2_WE_OFFSET, \
                         Thctl_Segment.TH_DC_ABUS_R_BAB2_DAB2_OFFSET],   \
                  'K30':[Thctl_Segment.TH_DC_ABUS_R_BAB1_DAB1_WE_OFFSET, \
                         Thctl_Segment.TH_DC_ABUS_R_BAB1_DAB1_OFFSET],   \
                  'K37':[Thctl_Segment.TH_DC_ABUS_R_BHS_BAB4_WE_OFFSET,  \
                         Thctl_Segment.TH_DC_ABUS_R_BHS_BAB4_OFFSET],    \
                  'K36':[Thctl_Segment.TH_DC_ABUS_R_BHF_BAB3_WE_OFFSET,  \
                         Thctl_Segment.TH_DC_ABUS_R_BHF_BAB3_OFFSET],    \
                  'K38':[Thctl_Segment.TH_DC_ABUS_R_BLS_BAB2_WE_OFFSET,  \
                         Thctl_Segment.TH_DC_ABUS_R_BLS_BAB2_OFFSET],    \
                  'K35':[Thctl_Segment.TH_DC_ABUS_R_BHS_BAB2_WE_OFFSET,  \
                         Thctl_Segment.TH_DC_ABUS_R_BHS_BAB2_OFFSET],    \
                  'K34':[Thctl_Segment.TH_DC_ABUS_R_BHF_BAB1_WE_OFFSET,  \
                         Thctl_Segment.TH_DC_ABUS_R_BHF_BAB1_OFFSET],    \
                  'K39':[Thctl_Segment.TH_DC_ABUS_R_BLF_BAB1_WE_OFFSET,  \
                         Thctl_Segment.TH_DC_ABUS_R_BLF_BAB1_OFFSET]     \
                 }

#####################################

ResistorGroup = {
                 'K21':['R_RLF_BLF',0],  \
                 'K20':['R_RHF_BHF',1],  \
                 'K50':['O_RHG_BHG',2],  \
                 'K18':['O_RHS_BHS',3],  \
                 'K51':['O_RLS_BLS',4],  \
                 'F1':['S_RES_VMTR',5]   \
                }

TH_DC_REFR    = {
                 'K50':[Thctl_Segment.TH_DC_REFR_O_RHG_BHG_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_REFR_O_RHG_BHG_OFFSET],    \
                 'K21':[Thctl_Segment.TH_DC_REFR_R_RLF_BLF_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_REFR_R_RLF_BLF_OFFSET],    \
                 'K20':[Thctl_Segment.TH_DC_REFR_R_RHF_BHF_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_REFR_R_RHF_BHF_OFFSET],    \
                 'K51':[Thctl_Segment.TH_DC_REFR_O_RLS_BLS_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_REFR_O_RLS_BLS_OFFSET],    \
                 'K18':[Thctl_Segment.TH_DC_REFR_O_RHS_BHS_WE_OFFSET,   \
                         Thctl_Segment.TH_DC_REFR_O_RHS_BHS_OFFSET],    \
                 'F1':[Thctl_Segment.TH_DC_REFR_S_RES_VMTR_WE_OFFSET,   \
                       Thctl_Segment.TH_DC_REFR_S_RES_VMTR_OFFSET]      \
                }

#####################################

VoltmeterGroup = {
                  'K47':['O_MLF_BLF',0], \
                  'K5' :['O_MHF_BHF',1], \
                  'K7' :['O_MHF_BHG',2], \
                  'K8' :['O_MLF_GND',3], \
                  'K6' :['O_MHF_GND',4]  \
                 }

TH_DC_VMTR     = {
                  'K7' :[Thctl_Segment.TH_DC_VMTR_O_MHF_BHG_WE_OFFSET, \
                         Thctl_Segment.TH_DC_VMTR_O_MHF_BHG_OFFSET],   \
                  'K8' :[Thctl_Segment.TH_DC_VMTR_O_MLF_GND_WE_OFFSET, \
                         Thctl_Segment.TH_DC_VMTR_O_MLF_GND_OFFSET],   \
                  'K6' :[Thctl_Segment.TH_DC_VMTR_O_MHF_GND_WE_OFFSET, \
                         Thctl_Segment.TH_DC_VMTR_O_MHF_GND_OFFSET],   \
                  'K47':[Thctl_Segment.TH_DC_VMTR_O_MLF_BLF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_VMTR_O_MLF_BLF_OFFSET],   \
                  'K5' :[Thctl_Segment.TH_DC_VMTR_O_MHF_BHF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_VMTR_O_MHF_BHF_OFFSET]    \
                 }

#####################################

VoltageGroup = {
                'K9' :['O_VHS_BHS',0],  \
                'K11':['R_VHF_BHF',1],  \
                'K48':['O_VLS_BLS',2],  \
                'K14':['R_VLF_BLF',3],  \
                'K12':['O_VLS_VLF',4],  \
                'K10':['O_VHS_VHF',5],  \
                'K15':['R_VLF_GND',6]   \
               }


TH_DC_VSRC     = {
                  'K15':[Thctl_Segment.TH_DC_VSRC_R_VLF_GND_WE_OFFSET, \
                         Thctl_Segment.TH_DC_VSRC_R_VLF_GND_OFFSET],   \
                  'K12':[Thctl_Segment.TH_DC_VSRC_O_VLS_VLF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_VSRC_O_VLS_VLF_OFFSET],   \
                  'K14':[Thctl_Segment.TH_DC_VSRC_R_VLF_BLF_WE_OFFSET, \
                         Thctl_Segment.TH_DC_VSRC_R_VLF_BLF_OFFSET],   \
                  'K48':[Thctl_Segment.TH_DC_VSRC_O_VLS_BLS_WE_OFFSET, \
                         Thctl_Segment.TH_DC_VSRC_O_VLS_BLS_OFFSET]    \
                 }

#####################################

CurrentGroup = {
                'K16':['O_IHG_BHG',0], \
                'K17':['R_IHF_BHF',1], \
                'F2':['S_VHS_I',2],    \
                'F3':['S_VHF_I',3],    \
                'U24':['S_IHF_GND',4], \
                'U23':['OAFDBK',5]     \
               }

TH_DC_ISRC   = {
                'K16':[Thctl_Segment.TH_DC_ISRC_O_IHG_BHG_WE_OFFSET, \
                       Thctl_Segment.TH_DC_ISRC_O_IHG_BHG_OFFSET]    \
               }

#####################################

#NOTE: These are special cases as there are
#more than one action bit per WE

TH_DC_S1CSR  = {
                'K17':[Thctl_Segment.TH_DC_S1CSR_DATFRC_WE_OFFSET, 2], \
                'U24':[Thctl_Segment.TH_DC_S1CSR_DATFRC_WE_OFFSET, 1], \
                'F2' :[Thctl_Segment.TH_DC_S1CSR_DATFRC_WE_OFFSET, 3], \
                'F3' :[Thctl_Segment.TH_DC_S1CSR_DATFRC_WE_OFFSET, 4], \
                'U23':[Thctl_Segment.TH_DC_S1CSR_DATFRC_WE_OFFSET, 0]  \
               }


TH_DC_S4CSR  = {
                'K9' :[Thctl_Segment.TH_DC_S4CSR_DATFRC_WE_OFFSET, 1], \
                'K10':[Thctl_Segment.TH_DC_S4CSR_DATFRC_WE_OFFSET, 0], \
                'K11':[Thctl_Segment.TH_DC_S4CSR_DATFRC_WE_OFFSET, 2]  \
               }

#####################################


# the list of THCTL register
# general commands work with these register fields
Registers = {1:TH_DC_DMM,   \
             2:TH_DC_GLBL,  \
             3:TH_DC_ABUS,  \
             4:TH_DC_VSRC,  \
             5:TH_DC_ISRC,  \
             6:TH_DC_REFR,  \
             7:TH_DC_VMTR,  \
             8:TH_DC_S1CSR, \
             9:TH_DC_S4CSR  \
            }


if __processTHCTL :
    RegisterAddr = {1:Thctl_Segment.TH_DC_DMM,   \
                    2:Thctl_Segment.TH_DC_GLBL,  \
                    3:Thctl_Segment.TH_DC_ABUS,  \
                    4:Thctl_Segment.TH_DC_VSRC,  \
                    5:Thctl_Segment.TH_DC_ISRC,  \
                    6:Thctl_Segment.TH_DC_REFR,  \
                    7:Thctl_Segment.TH_DC_VMTR,  \
                    8:Thctl_Segment.TH_DC_S1CSR, \
                    9:Thctl_Segment.TH_DC_S4CSR  \
                    }


# Group types
# groupType = {groupTypeNumber:groupName}
# New group can be added.
# Define new group as a dictionary (see exist group definitions)
# and add it to groupType.
# Then add new group name to the allSwitchByGroup dictionary.
# The state group section must be changed too.
"""
groupType = {1:'Cal Bus/DMM', 2:'Cal Bus/Backplane', 3:'Analog Bus/Cal bus', \
                4:'Analog Bus/IMA', 5:'Resistor References', 6:'Voltmeter',  \
                7:'Voltage Source', 8:'Current Source'                       \
            }
"""
groupType = {1:'Cal Bus/DMM', 2:'Cal Bus/Backplane', 3:'Analog Bus/Cal bus', \
                4:'Analog Bus/IMA', 5:'Current Source', 6:' '*14,  \
                7:' '*15, 8:' '*16                       \
            }


# Collection of the all switches
# For a new switch simply add it to appropriate group.
# New group should be desribed in groupType
allSwitchByGroup = {1:CalDMMGroup, 2:CalBackplGroup, 3:AnalogCalGroup, 4:AnalogIMAGroup, \
                    5:ResistorGroup, 6:VoltmeterGroup, 7:VoltageGroup, 8:CurrentGroup    \
                   }

# allSwState dictionary contains information about switches's states
# format of allSwState {SwitchName:[0/1(open/close),'text']}
allSwState        = {}

# allStateByGroup dictionary contains information about switches's states
# format of allStateByGroup {groupTypeNumber:groupState}
# groupState = {SwitchName:[open/close, string]}}
allSwStateByGroup = {}

# If new group of the switches is added the stateInit function
# must be modified too.

CalDMMState     = {} # {SwitchName:[0/1(open/close),'text']}
CalBackplState  = {} # {SwitchName:[0/1(open/close),'text']}
AnalogIMAState  = {} # {SwitchName:[0/1(open/close),'text']}
AnalogCalState  = {} # {SwitchName:[0/1(open/close),'text']}
ResistorState   = {} # {SwitchName:[0/1(open/close),'text']}
VoltmeterState  = {} # {SwitchName:[0/1(open/close),'text']}
VoltageState    = {} # {SwitchName:[0/1(open/close),'text']}
CurrentState    = {} # {SwitchName:[0/1(open/close),'text']}


# descriptions for GUI output
VIdesc = {
    #   Field name     Meas
    #                  unit  alias
    1:  ['Resistor',    '',  '[RV] '],  \
    2:  ['Measure',     '',  '[MS] '],  \
    3:  ['DAC Value',   '',  '[DAC]'],  \
    4:  ['Polarity V',  '',  '     '],  \
    5:  ['Source V',    '',  '[VS] '],  \
    6:  ['Range V',     '',  '[VR] '],  \
    7:  ['Polarity I',  '',  '     '],  \
    8:  ['Source I',    'mA','[IS] '],  \
    9:  ['Range I',     '',  '[IR] ']   \
    }


# command dictionary, exclude "open" and "close"
# VIcommand value is a key in VIvalue
VIcommand = {'RVALUE':1,    'MEASURE':2, 'DAC':3,    \
             'VPOLARITY':4, 'VSOURCE':5, 'VRANGE':6, \
             'IPOLARITY':7, 'ISOURCE':8, 'IRANGE':9  \
            }

# VIcommand responce values
# VIvalue key is a value in VIcommand
VIvalue = {1:'0',2:'0',3:'0', 4:'pos', 5:'0',   \
           6:'-6/+16', 7:'0', 8:'0', 9:'10uA'   \
          }

# command aliases
alias = {'OP' :'OPEN',       \
         'CL' :'CLOSE',      \
         'RV' :'RVALUE',     \
         'MS' :'MEASURE',    \
         'VS' :'VSOURCE',    \
         'VR' :'VRANGE',     \
         'DAC':'DAC',        \
         #'VP' :'VPOLARITY', \
         #'IP' :'IPOLARITY', \
         'IS' :'ISOURCE',    \
         'IR' :'IRANGE'      \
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
        for key,val in allSwitchByGroup.items() :
            self.switchNumName[key] = val


    # get switch name by number
    def getName(self,num):
        for groupId,groupDict in self.switchNumName.items() :
            for swId, swName in groupDict.items() :
                if swId == num :
                    return swName
        return None

    # get switch number by name
    def getNum(self,name):
        for groupName in allSwitchByGroup.values() :
            for swId, lst in groupName.items() :
                swName = lst[0]
                if swName == name :
                    return swId
        return 0

    # get all switch numbers
    def getAllSwNum(self):
        retNum = []
        for groupDict in self.switchNumName.values() :
            retNum += groupDict.keys()
        return retNum

    # get all switch names
    def getAllSwName(self):
        retName = []
        for groupDict in self.switchNumName.values() :
            retName += groupDict.values()
        return retName

    # get switches by group id (group number)
    def getGroupById(self, num):
        if num in self.switchNumName :
            return self.switchNumName[num]
        else :
            return {}

    # get switches by group name
    def getGroupByName(self, name):
        for key,val in groupType.items() :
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
        line = raw_input('Input command:').lstrip(' ').rstrip(' ')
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
                for cmd, val in alias.items() :
                    if arg == cmd :
                        newLst.append(val)
                        isFound = True
                        break
                if isFound == False :
                    newLst.append(arg)

            retVal = cmdGeneral(newLst, line)
            if not retVal:
                for err in errorLst:
                    print (err)
                globals()["errorLst"] = []

            for warning in warningLst:
                    print (warning)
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
        print ('Command aliases:')
        aLst = sorted(alias.keys())
        for a in aLst :
            print ('\tAlias -', a, '\tCommand - ', alias[a])



def cmdGeneral(lineLst, line):
    """
        cmdGeneral   - General command processor. It analyzes command list.
                       1.For every command in the list check command arguments.
                         If check command finds the inconsistency in the arguments
                         break processing, output error message and return to the calling
                         function.
                        2. For every command in the list run command processor.

        General
        command list - 'OPEN', 'CLOSE', 'RVALUE', 'MEASURE',
                       'VSOURCE', 'DAC', 'VRANGE',
                       'ISOURCE', 'IRANGE'
                       'READ', 'WRITE'

        Input        - 'line' is the input line and is used wor error message only
                       'lineLst' is a list of words extracted from 'line'

        Return       - True: if input line contains no syntax error in command definition
                       and command's arguments are correct
                       False: otherwise

       Called from   - getCommand

       Call function - all general

    """

    genCommands = ('OPEN', 'CLOSE', 'RVALUE', 'MEASURE', 'VSOURCE', 'DAC', \
                   #'VPOLARITY', 'IPOLARITY', \
                   'VRANGE', 'ISOURCE', 'IRANGE')
    # IDAC is deleted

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

        if cmd != 'OPEN' and cmd != 'CLOSE' and cmd != 'WRITE' :
            if len(argLst) != 1 :
                printError('Command "%s" should have one argument.' %cmd)
                if len(argLst) > 1 :
                    printError('Unrecognized "%s" parameter or command.' %argLst[1])
                #printError('Command line is ignored.')
                return False
            str += '(argLst[0])'
        else :
            if len(argLst) == 0 :
                printError('Command "%s" should have at least one argument.' %cmd)
                #printError('Command line is ignored.')
                return False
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

    """
        cmdOPEN       - "open" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral, cmdVSOURCE, cmdISOURCE

        Call function - checkOPEN
    """

    retVal = True

    allSwitches = SwitchDict()

    for argNum in argLst :
        bits = []
        for regNum,reg in Registers.items():
            if argNum not in reg:
                continue
                
            bits = reg[argNum]
            weBit = bits[0]
            swBit = bits[1]
            regBits = 0x0
            regBits = 0x1 << weBit
            if reg == TH_DC_S4CSR :
                #Read current relays set
                # read [26:24] bits
                tmpVal = Thctl_Reg.read(RegisterAddr[regNum]) & 0x07000000
                # write [3:0] bits
                tmpVal = tmpVal >> 24
                #if requested relay is set, subtract it out
                rlyBit = 0x1 << swBit
                if (tmpVal & rlyBit) != 0 :
                    tmpVal -=  rlyBit
                #add in WE bit
                tmpVal +=  0x1 << weBit
                Thctl_Reg.write(RegisterAddr[regNum], tmpVal)
            elif reg == TH_DC_S1CSR :
                if argNum != "U23" :
                    #Read current relays set
                    # read [28:24] bits
                    tmpVal = Thctl_Reg.read(RegisterAddr[regNum]) & 0x1f000000
                    # write [5:0] bits
                    tmpVal = tmpVal >> 24
                    # set weBit
                    tmpVal += regBits
                    # set swBit to '0'
                    rlyBit = 0x1 << swBit
                    tmpVal = tmpVal & ~rlyBit
                    Thctl_Reg.write(RegisterAddr[regNum], tmpVal)
                else :
                    if openU23() == False :
                        return False
                
            else :
                Thctl_Reg.write(RegisterAddr[regNum], regBits)
                print (phex(RegisterAddr[regNum]), " == ", phex(regBits))

            val = Thctl_Reg.read(RegisterAddr[regNum])

            #name = allSwitches.getName(argNum)[0]
            #allSwState[name] = [0, '']

    readReg()
    return retVal


def openU23() :

    ret = stateSEQ0(1)
    if ret == False :
        printError('SEQ0 is busy. Impossible to open U23')
        return False
        
    ret = stateSEQ1(1)
    if ret == False :
        printError('SEQ1 is busy. Impossible to open U23')
        return False
    
    ret = stateSEQ2(1)
    if ret == False :
        printError('SEQ2 is busy. Impossible to open U23')
        return False
        
    ret = stateSEQ3(1)
    if ret == False :
        printError('SEQ3 is busy. Impossible to open U23')
        return False
        
    ret = stateSEQ4(1)
    if ret == False :
        printError('SEQ4 is busy. Impossible to open U23')
        return False
    
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_DC_S1CSR)) & 0x1e000000
    val = (val >> 24)  |  Thctl_Segment.TH_DC_S1CSR_DATFRC_WE
    Thctl_Reg.write(Thctl_Segment.TH_DC_S1CSR, val)
    
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_DC_S2CSR)) & 0x1e000000
    val = (val >> 24)  |  Thctl_Segment.TH_DC_S2CSR_DATFRC_WE
    Thctl_Reg.write(Thctl_Segment.TH_DC_S2CSR, val)
    
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_DC_S3CSR)) & 0x1e000000
    val = (val >> 24)  |  Thctl_Segment.TH_DC_S3CSR_DATFRC_WE
    Thctl_Reg.write(Thctl_Segment.TH_DC_S3CSR, val)
    
    
    return True

def cmdCLOSE(argLst):

    """
        cmdCLOSE      - "close" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral, cmdVSOURCE, cmdISOURCE

        Call function - checkClose
    """

    retVal = True

    allSwitches = SwitchDict()

    for argNum in argLst :
        bits = []
        for regNum,reg in Registers.items():
            if argNum not in reg:
                continue
                
            bits = reg[argNum]
            weBit = bits[0]
            swBit = bits[1]
            regBits = 0x0
            regBits = 0x1 << weBit
            regBits += (0x1 << swBit)
            if reg == TH_DC_S4CSR :
                #Read current relays set and add new one.
                # read [26:24] bits
                tmpVal = Thctl_Reg.read(RegisterAddr[regNum]) & 0x07000000
                # write [3:0] bits
                tmpVal = tmpVal >> 24
                tmpVal |= regBits
                Thctl_Reg.write(RegisterAddr[regNum], tmpVal)
            elif reg == TH_DC_S1CSR :
                #Read current relays set
                # read [28:24] bits
                tmpVal = Thctl_Reg.read(RegisterAddr[regNum]) & 0x1f000000
                # write [5:0] bits
                tmpVal = tmpVal >> 24
                # unset swBit
                regBits -= (0x1 << swBit)
                # set weBit
                tmpVal += regBits
                # set swBit to '1'
                rlyBit = 0x1 << swBit
                tmpVal = tmpVal | rlyBit
                Thctl_Reg.write(RegisterAddr[regNum], tmpVal)
            else :
                Thctl_Reg.write(RegisterAddr[regNum], regBits)
                print (phex(RegisterAddr[regNum]), " == ", phex(regBits))

            val = Thctl_Reg.read(RegisterAddr[regNum])

            #name = allSwitches.getName(argNum)[0]
            #allSwState[name] = [1, '']

    readReg()
    return retVal


def cmdRVALUE(argVal):

    """
        cmdRVALUE     - "rvalue" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    retVal = True

    rValue    = {'10':0x1000, '100':0x0c00, '1k':0x0800, '10k':0x0400, '80k':0x0000, \
                                            '1K':0x0800, '10K':0x0400, '80K':0x0000}
    currRange = 0x0
    for key,val in rValue.items():
        if key == argVal :
            currRange = val

    valOld = Thctl_Reg.read(Thctl_Segment.TH_DC_REFR)
    valOld = reg32Dat(valOld)  & 0xe3ff # clear [12:10]
    regBits = valOld + currRange + Thctl_Segment.TH_DC_REFR_M_REFR_WE
    Thctl_Reg.write(Thctl_Segment.TH_DC_REFR, regBits)

    updateRVALUE()

    return retVal


def cmdMEASURE(argVal):

    """
        cmdMEASURE    - "measure" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - stateADC
    """

    retVal = True

    # no need to open any switches

    retVal = stateADC(0)
    if retVal == False:
        printError('ADC is busy')
        return retVal

    regBits = 0x20000 # start convert cycle then read data cycle
    Thctl_Reg.write(Thctl_Segment.TH_DC_ADC, regBits)

    retVal = stateADC(0)
    if retVal == False:
        printError('ADC is busy')
        return retVal

    updateMEASURE()

    return retVal


def cmdVSOURCE(argVal, pCall = True ):

    """
        cmdVSOURCE    - "vsource" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - cmdOPEN, stateDAC
    """

    retVal = True

    # the following switchess should be opened:
    # "O_VHS_VHF"    - K10

    # open necessary swithes:
    openSwitches = ['K10']
    retVal = cmdOPEN(openSwitches)
    if retVal == False :
        printError('Can not open relays')
        return False

    retVal = stateDAC(0)
    if retVal == True :
        vSource = float(argVal)
        if vSource > 0 :
            cmdVPOLARITY('pos',False)
        else :
            cmdVPOLARITY('neg',False)

        code = getCodefromVS(abs(vSource))
        regBits = (int(code) << 16) & 0xffff0000
        Thctl_Reg.write(Thctl_Segment.TH_DC_DAC,regBits)
    else :
        printError('DAC is busy')
        return retVal

    retVal = stateDAC(0)
    if retVal == True :
        updateVSOURCE()
        updateDAC()
        updateISOURCE()
    else :
        printError('DAC is busy')
        return retVal

    return retVal


def cmdDAC(argVal):

    """
        cmdVDAC       - "vdac" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - ivDAC
    """

    retVal = True

    retVal = ivDAC(argVal)
    if retVal :
        updateDAC()
        updateVSOURCE()
        updateISOURCE()

    return retVal


def ivDAC(argVal) :

    """
        ivDAC       - "dac" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdVDAC

        Call function - none
    """

    retVal = stateDAC(0)
    if retVal == False:
        printError('DAC is busy')
        return retVal

    regBits = argVal << 16
    Thctl_Reg.write(Thctl_Segment.TH_DC_DAC, regBits)
    return True


def cmdVPOLARITY(argVal, isVsource = True, isIpol = True ):

    """
        cmdVPOLARITY  - "polarity" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - ivPolarity
    """

    retVal = True

    if argVal == 'neg' :
        regBits = 0xc000 # VPOLARITY_WE and negative
    else:
        regBits = 0x8000 # VPOLARITY_WE and positive
    Thctl_Reg.write(Thctl_Segment.TH_DC_VSRC, regBits)

    updateVPOLARITY()
    if isVsource :
        updateVSOURCE(False)

    if isIpol :
        if argVal == 'neg' :
            iPol = 'pos'
        else :
            iPol = 'neg'
        cmdIPOLARITY(iPol, True, False)

    return retVal


def cmdVRANGE(argVal):

    """
        cmdVRANGE     - "vrange" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    retVal = True


    if argVal == '6' or argVal == '-16' :
        vrBits = 0x6000
    else :
        vrBits = 0x4000

    # THCtl_Central_Resource_Proposal.pdf version 1.2 30-Sep-2010
    # page 17 - Voltage Range

    savedDac = Thctl_Reg.read(Thctl_Segment.TH_DC_DAC)
    code = getCodefromVS(0)
    regBits = (int(code) << 16) & 0xffff0000
    Thctl_Reg.write(Thctl_Segment.TH_DC_DAC,regBits)
    time.sleep(0.001)
    retVal = stateSEQ0(0)
    if retVal == False :
        printError('Error. SEQ0 is busy ')
        return retVal

    Thctl_Reg.write(Thctl_Segment.TH_DC_S0CSR, vrBits)
    time.sleep(0.001)

    #reprograming Voltage Source to saved value.
    Thctl_Reg.write(Thctl_Segment.TH_DC_DAC, savedDac)
    time.sleep(0.001)

    updateVRANGE()

    # Whenever we update the vrange we need to double check that 
    # the VS Range is still within the range.
    # If the vs is out of range then we need to display 
    # a warning and continue updating the HW.

    #valueID_VR = VIcommand['VRANGE']
    #valueID_VS = VIcommand['VSOURCE']
    #if VIvalue[valueID_VR] == '-16/+6' :
    #    minV = -16.0
    #    maxV = 6.0
    #else:
    #    minV = -6.0
    #    maxV = 16.0

    #vsVal = float(VIvalue[valueID_VS])
    #if vsVal <= maxV and vsVal >= minV :
    #    retVal = True
    #else:
    #    retVal = True
    #    printWarning('Out of "VS" range')

    retVal = True
    return retVal


def cmdISOURCE(argVal):

    """
        cmdISOURCE     - "ISOURCE" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function -
    """

    retVal = True

    # the following relays should be closed:
    # "O_VHS_VHF"    - K10

    # close necessary swithes:
    closeSwitches = ['K10']
    retVal = cmdCLOSE(closeSwitches)
    if retVal == False :
        printError('Can not open relays')
        return False

    retVal = stateDAC(0)
    if retVal == True :

        iRange = getIRANGE()
        rVal = convertIr2Ohm(iRange)

        if rVal == 0 :
            # illegal
            printError('Illegal value in TH_DC_S3CSR')
            return False

        iSource = float(argVal)
        if iSource > 0 :
            cmdIPOLARITY('pos', False)
        else :
            cmdIPOLARITY('neg', False)

        retVal = stateSEQ2(0)
        if retVal == False :
            printError('Error. SEQ2 is busy')
            return retVal

        # argVal is in mA
        code = getCodefromIS(abs(iSource),rVal)
        regBits = (int(code) << 16) & 0xffff0000
        Thctl_Reg.write(Thctl_Segment.TH_DC_DAC,regBits)

    else :
        printError('DAC is busy')
        return retVal

    retVal = stateDAC(0)
    if retVal == True :
        updateISOURCE()
        updateDAC()
        updateVSOURCE()
        # Whenever we update the IS we need to double check that 
        # the VS Range is still correct with VRange
        # If the vs is out of range then we just need to display 
        # a warning and continue updating the HW.
        """
        valueID_VR = VIcommand['VRANGE']
        valueID_VS = VIcommand['VSOURCE']
        if VIvalue[valueID_VR] == '-16/+6' :
            minV = -16.0
            maxV = 6.0
        else:
            minV = -6.0
            maxV = 16.0

        vsVal = float(VIvalue[valueID_VS])
        if vsVal <= maxV and vsVal >= minV :
            retVal = True
        else:
            retVal = True
            printWarning('Out of "VS" range.')
        """
    else :
        printError('DAC is busy')
        return retVal

    return retVal


def cmdIPOLARITY(argVal, isIsource = True, isVpol = True ):

    """
        cmdIPOLARITY  - "ipolarity" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - ivPolarity, cmdVPOLARITY
    """

    retVal = True

    irID = VIcommand['IRANGE']
    irValue = VIvalue[irID]

    iRVal    = {'10uA':0.00001, '100uA':0.0001, '1mA':0.001, \
                 '10mA':0.01, '100mA':0.1}
    rangePercent = 0.001 * iRVal[irValue]

    iRange = getIRANGE()
    rVal = convertIr2Ohm(iRange)
    if rVal == 0 :
        printError('IRange error.')
        return False

    oldDAC = getDAC()

    ########## start polarity update
    code = getCodefromIS(rangePercent,rVal)
    regBits = (int(code) << 16) & 0xffff0000
    Thctl_Reg.write(Thctl_Segment.TH_DC_DAC,regBits)
    time.sleep(0.001)

    if argVal == 'neg' :
        regBits = 0xc000 # CFGREQ_WE and negative
    else:
        regBits = 0x8000 # CFGREQ_WE and positive
    Thctl_Reg.write(Thctl_Segment.TH_DC_S2CSR, regBits)

    retVal = stateSEQ0(0)
    if retVal == False:
        printError('Error. SEQ0 is busy')
        return retVal

    updateIPOLARITY()

    regBits = (int(oldDAC) << 16) & 0xffff0000
    Thctl_Reg.write(Thctl_Segment.TH_DC_DAC,regBits)
    time.sleep(0.001)
    ########## finish polarity update

    if isIsource :
        updateISOURCE(False)

    if isVpol :
        if argVal == 'neg' :
            vPol = 'pos'
        else :
            vPol = 'neg'
        cmdVPOLARITY(vPol, True, False)

    return retVal


def cmdIRANGE(argVal):

    """
        cmdIRANGE     - "irange" command processor.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    retVal = True

    iR       = {'10uA':0x8000, '100uA':0x9000, '1mA':0xa000, \
                 '10mA':0xb000, '100mA':0xc000}
    iRVal    = {'10uA':0.00001, '100uA':0.0001, '1mA':0.001, \
                 '10mA':0.01, '100mA':0.1}
    rangeVal = iR[argVal]
    rangePercent = 0.001 * iRVal[argVal]

    rVal = convertmA2RV(argVal)
    if rVal == 0 :
        printError('Resistence error')
        return retVal

    code = getCodefromIS(rangePercent,rVal)
    regBits = (int(code) << 16) & 0xffff0000
    Thctl_Reg.write(Thctl_Segment.TH_DC_DAC,regBits)
    time.sleep(0.001)

    Thctl_Reg.write(Thctl_Segment.TH_DC_S3CSR, rangeVal)
    retVal = stateSEQ3(0)
    if retVal == False :
        printError('Error. SEQ3 is busy')
        return retVal

    updateIRANGE()

    return retVal


"""
           Section of checking DAC, ADC and sequencer states
"""

def stateCALBUS_RST(msQuantity):

    """
        stateCALBUS_RST - check CALBUS_RST bit in TH_MISC register of
                          "THC_Page1" module

        Input           - number of milliseconds

        Return          - True(idle)/False(busy)

        Called from     -

        Call function   - none
    """

    if msQuantity != 0 :
        mSec = 1e-6 * msQuantity
    else:
        mSec = 4e-3

    val = Thctl_Reg.read(Thctl_Segment.TH_CSR)
    val = reg32Dat(val)
    if val & 0x1 :  # CALBUS_RST currently busy
        time.sleep(mSec)
        val = Thctl_Reg.read(Thctl_Segment.TH_CSR)
        val = reg32dat(val)
        if val & 0x1 :  # CALBUS_RST currently busy
            return False

    return True

def stateDAC(msQuantity):

    """
        stateDAC    - check BSY_DAC bit in TH_DC_CSR register of
                      "THC_Page4" module

        Input       - number of milliseconds

        Return      - True(idle)/False(busy)

        Called from - cmdVSOURCE, cmdISOURCE, ivDAC

        Call function   - none
    """

    if msQuantity != 0 :
        mSec = 1e-6 * msQuantity
    else:
        mSec = 5e-4

    csr = Thctl_Reg.read(Thctl_Segment.TH_CSR)
    csr = reg32Dat(csr)
    if csr & 0x04 :  # DAC currently busy
        time.sleep(mSec)
        csr = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
        csr = reg32Dat(csr)
        if csr & 0x04 :
            return False

    # one check is enough
    #dccsr = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
    #if dccsr & 0x80000000 :  # DAC currently busy
    #    time.sleep(mSec)
    #    dccsr = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
    #    if dccsr & 0x80000000 :
    #        return False

    return True


def stateADC(msQuantity):

    """
        stateADC    - check BSY_ADC bit in TH_DC_CSR register of
                      "THC_Page4" module

        Input       - number of milliseconds

        Return      - True(idle)/False(busy)

        Called from - cmdMEASURE

        Call function   - none
    """

    if msQuantity != 0 :
        mSec = 1e-6 * msQuantity
    else:
        mSec = 5e-4

    csr = Thctl_Reg.read(Thctl_Segment.TH_CSR)
    csr = reg32Dat(csr)
    if csr & 0x02 :  # DAC currently busy
        time.sleep(mSec)
        csr = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
        csr = reg32Dat(csr)
        if csr & 0x02 :
            return False

    # one check is enough
    #dccsr = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
    #if dccsr & 0x40000000 :  # ADC currently busy
    #    time.sleep(mSec)
    #    dccsr = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
    #    if dccsr & 0x40000000 :
    #        return False

    return True


def stateSEQ0(msQuantity):

    """
        stateSEQ0   - check BSY_SEQ0 bit in TH_DC_CSR register of
                      "THC_Page4" module

        Input       - number of milliseconds

        Return      - True(idle)/False(busy)

        Called from -

        Call function   - none
    """

    if msQuantity != 0 :
        mSec = 1e-6 * msQuantity
    else:
        mSec = 5e-3

    val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
    val = reg32Dat(val)
    if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ0 :  # SEQ0 currently busy
        time.sleep(mSec)
        val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
        val = reg32Dat(val)
        if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ0 :
            return False

    return True


def stateSEQ1(msQuantity):

    """
        stateSEQ1   - check BSY__SEQ0 bit in TH_DC_CSR register of
                      "THC_Page4" module

        Input       - number of milliseconds

        Return      - True(idle)/False(busy)

        Called from -

        Call function   - none
    """

    if msQuantity != 0 :
        mSec = 1e-6 * msQuantity
    else:
        mSec = 5e-3 # delay value for Config 1 to 2 Transition

    val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
    val = reg32Dat(val)
    if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ3 :  # SEQ1 currently busy
        time.sleep(mSec)
        val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
        val = reg32Dat(val)
        if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ1 :
            return False

    return True


def stateSEQ2(msQuantity):

    """
        stateSEQ2   - check BSY__SEQ2 bit in TH_DC_CSR register of
                      "THC_Page4" module

        Input       - number of milliseconds

        Return      - True(idle)/False(busy)

        Called from -

        Call function   - none
    """

    if msQuantity != 0 :
        mSec = 1e-6 * msQuantity
    else:
        mSec = 5e-3 # delay value for Config 1 to 2 Transition

    val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
    val = reg32Dat(val)
    if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ2 :  # SEQ2 currently busy
        time.sleep(mSec)
        val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
        val = reg32Dat(val)
        if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ2 :
            return False

    return True


def stateSEQ3(msQuantity):

    """
        stateSEQ3   - check BSY__SEQ3 bit in TH_DC_CSR register of
                      "THC_Page4" module

        Input       - number of milliseconds

        Return      - True(idle)/False(busy)

        Called from -

        Call function   - none
    """

    if msQuantity != 0 :
        mSec = 1e-6 * msQuantity
    else:
        mSec = 5e-3

    val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
    val = reg32Dat(val)
    if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ3 :  # SEQ3 currently busy
        time.sleep(mSec)
        val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
        val = reg32Dat(val)
        if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ3 :
            return False

    return True


def stateSEQ4(msQuantity):

    """
        stateSEQ4   - check BSY__SEQ4 bit in TH_DC_CSR register of
                      "THC_Page4" module

        Input       - number of milliseconds

        Return      - True(idle)/False(busy)

        Called from -

        Call function   - none
    """

    if msQuantity != 0 :
        mSec = 1e-6 * msQuantity
    else:
        mSec = 5e-3

    val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
    val = reg32Dat(val)
    if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ4 :  # SEQ4 currently busy
        time.sleep(mSec)
        val = Thctl_Reg.read(Thctl_Segment.TH_DC_CSR)
        val = reg32Dat(val)
        if val & Thctl_Segment.TH_DC_CSR_BSY_SEQ4 :
            return False

    return True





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

    # it is all command exclude 'OPEN' and 'CLOSE'
    checkCommands = VIcommand.keys()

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

    if ( "U23" in argLst) :
        printError('"close U23" command is forbidden')
        return False,[]
    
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
                        #num = allSwitches.getNum(p)[1:]    GEO K-value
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


def checkRVALUE(argVal):

    """
        cmdRvalue     - check "rvalue" command argument. Argument must be one of
                        ('10', '100', '1k', '10k', '80k', '1K', '10K', '80K')

        Input         - argument value

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    rValue    = ('10', '100', '1k', '10k', '80k', '1K', '10K', '80K')
    isFound = False
    for val in rValue :
        if argVal == val :
            isFound  = True
            argVal = argVal.replace('K','k')
            break

    if not isFound:
        str = "'10', '100', '1k', '10k', '80k'"
        printError('Rvalue legal entries: "%s"' %str)

    return isFound, argVal

def checkMEASURE(argVal):

    """
        checkMEASURE    -  check "measure" command arguments.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    retVal = True
    if argVal != 'V' and argVal != 'v' :
        retVal = False

    return retVal, argVal


def checkVSOURCE(argVal):

    """
        checkVSOURCE    - check  "vsource" command argument.

        Input           - argument list

        Return          - True/False

        Called from     - cmdGeneral

        Call function   - none
    """

    retVal = True
    #retVal, retLst = checkVRANGE(argVal)

    valueID = VIcommand['VRANGE']
    minV = -16.0
    maxV = 16.0
    if VIvalue[valueID] == '-16/+6' :
    #if VIvalue[valueID] == '-6/+16 V' :
        minV = -16.0
        maxV = 6.0
    else:
        minV = -6.0
        maxV = 16.0

    try:
        val = float(argVal)
    except:
        retVal = False
        return retVal, argVal
    
    if val <= 16 and val >= -16 :
        retVal = True
    else:
        retVal = False
        printError('Assigned value is out of range')

    return retVal, argVal


def checkDAC(argVal):

    """
        cmdVDAC       - check  vdac argument.

        Input         - argument value

        Return        - True/False

        Called from   - cmdGeneral

        Call function - cmdDACVAL
    """

    retVal,retLst = checkDACVAL(argVal)

    return retVal,retLst

def checkIDAC(argVal):

    """
        checkIDAC     - check  idac argument.

        Input         - argument value

        Return        - True/False

        Called from   - cmdGeneral

        Call function - cmdDACVAL
    """

    retVal, retLst = checkDACVAL(argVal)

    return retVal,retLst


def checkDACVAL(argVal):

    """
        cmdDACVAL     - check  vdac/idac argument.
                        Dac is 16 bit, legal values are 0 to 63535 (decimal)
                        or 0x0000 to 0xffff (hex)

        Input         - argument value

        Return        - True/False

        Called from   - cmdVDAC

        Call function - none
    """

    retVal = True
    val = 0
    isError = False
    if argVal.find("0X") != -1 or argVal.find("0x") != -1 :
        val  = argVal.replace("0X", "")
        val  = val.replace("0x", "")
        if isHexDecStr(val) :
            try:
                val = int(val,16)
                if val < 0 or val > 0xffff :
                    isError = True
            except:
                isError = True
        else :
            isError = True

        if isError :
            printError('DAC legal values are 0x0-0xffff')
            retVal = False
    else:
        try:
            val = int(argVal)
            if val < 0 or val > 65535:  # 63535 -> F82F
                isError = True
        except:
            isError = True

        if isError :
            printError('DAC legal values are 0-65535')
            retVal = False

    if retVal:
        return retVal, val
    else:
        return retVal, argVal

def checkVPOLARITY(argVal):

    """
        cmdPOLARITY  - check  polarity.
                        it must be "pos" or "neg"

        Input         - argument value

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    retVal = True
    if argVal != 'POS' and argVal != 'NEG' :
        printError('Polarity legal entries: "pos" or "neg"')
        retVal = False

    argVal = argVal.lower()
    return retVal, argVal


def checkIPOLARITY(argVal):

    """
        cmdIPOLARITY  - check  polarity.
                        it must be "pos" or "neg"

        Input         - argument value

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    retVal = True
    if argVal != 'POS' and argVal != 'NEG' :
        printError('Polarity legal entries: "pos" or "neg"')
        retVal = False

    argVal = argVal.lower()
    return retVal, argVal


def checkVRANGE(argVal):

    """
        cmdVRange     - check  "vrange" command argument.
                        it must be one of ('-6', '16', '+16', '-16', '6', '+6')

        Input         - argument value

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    vRange    = ('-6', '16', '-16', '6', '+16', '+6')
    isFound = False
    for val in vRange :
        if argVal == val :
            isFound  = True
            break

    if not isFound:
        str = "'-16/+6',  '-6/+16'"
        printError('Vrange legal entries: "%s"' %str)

    return isFound, argVal

def checkISOURCE(argVal):

    """
        cmdVRANGE     - check "vrange" command argument.

        Input         - argument list

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    retVal = True

    iRange    = {'10uA':0.01, '100uA':0.10, '1mA':1, '10mA':10, '100mA':100}
    valueID = VIcommand['IRANGE']
    range = float(iRange[VIvalue[valueID]])

    try :
        val = float(argVal)
    except:
        retVal = False
        return retVal, argVal

    if val > 100 :
        retVal = False
        printError('Assigned value is out of range')
    
    return retVal, argVal


def checkIRANGE(argVal):

    """
        cmdIrange     - check  "irange" command argument.
                        it must be one of "'10uA', '100uA', '1mA', '10mA', '100mA'"

        Input         - argument value

        Return        - True/False

        Called from   - cmdGeneral

        Call function - none
    """

    iRange    = ('10UA', '100UA', '1MA', '10MA', '100MA')

    isFound = False
    for val in iRange :
        if argVal == val :
            isFound  = True
            break

    if not isFound:
        str = "'10uA', '100uA', '1mA', '10mA', '100mA'"
        printError('Irange legal entries: "%s"' %str)

    argVal = argVal.replace('U','u')
    argVal = argVal.replace('M','m')
    return isFound, argVal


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


allSwitches = SwitchDict()


def readReg():
    
    for grpNum, groupReg in Registers.items() :
        regVal = Thctl_Reg.read(RegisterAddr[grpNum])      
        for kVal, bitLst in groupReg.items() :
            regName  = allSwitches.getName(kVal)[0]
            bit = int(bitLst[1])
            # for this register only use the upper bits(28:24) to show status.
            if (RegisterAddr[grpNum] == Thctl_Segment.TH_DC_S1CSR or \
                RegisterAddr[grpNum] == Thctl_Segment.TH_DC_S4CSR) :
                val = (regVal >> (bit+24)) & 0x01
            else :
                val = (regVal >> bit) & 0x01
                
            allSwState[regName] = [val,'']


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
                'CONF',       \
                'RVALUE',    \
                'MEASURE',   \
                'VSOURCE',   \
                'DAC',       \
                'VPOLARITY', \
                'VRANGE',    \
                'ISOURCE',   \
                'IPOLARITY', \
                'IRANGE',    \
               )
    for cmd in stateCmd :
        str = 'update' + cmd + '()'
        eval(str)


def updateCONF() :

    #Properly configure ADC
    Thctl_Reg.write(Thctl_Segment.TH_DC_ADC, 0x3F980000)
    readReg()


def updateRVALUE():
    ###### update RVALUE ######
    valueID = VIcommand['RVALUE']
    rVal = rv2Ohm()
    if rVal == '0' :
        VIvalue[valueID] = 'Unknown value'
    else :
        VIvalue[valueID] = rVal


def rv2Ohm():
    ###### conver RVALUE code to Ohm ######
    val = getRVALUE()
    if val == 0 :
        rVal = '80k'
    elif val == 1 :
        rVal = '10k'
    elif val == 2 :
        rVal = '1k'
    elif val == 3 :
        rVal = '100'
    elif val == 4 :
        rVal = '10'
    else :
        rVal = '0' # error

    return rVal

def getRVALUE():
    ###### get RVALUE ######
    val = Thctl_Reg.read(Thctl_Segment.TH_DC_REFR)
    val = reg32Dat(val)
    val = (val & 0x1c00) >> 10

    return val


def updateMEASURE():
    ###### read MEASURE ######
    valueID = VIcommand['MEASURE']
    msVal = getMEASURE()
    VIvalue[valueID] = '%#f' %msVal


def getMEASURE():
    ###### read MEASURE ######
    adc = getADC()

    # a formula is from:
    # THCtl_Central_Resource_Proposal.pdf version 1.2 30-Sep-2010
    # page 30
    msVal = 10.0 * ( (2.0*float(adc)/65536.0 - 1) * 1.0226 )

    return msVal

def getADC() :
    ###### get ADC register ######

    adc = Thctl_Reg.read(Thctl_Segment.TH_DC_ADC)
    adc = reg32Dat(adc) & 0xffff # measured value

    return adc


def updateVSOURCE(isPrint = True):
    ###### update VSOURCE ######
    valueID = VIcommand['VSOURCE']
    vs = getVSOURCE()

    vpolID = VIcommand['VPOLARITY']
    if VIvalue[vpolID] == 'neg' :
        vs = -vs

    VIvalue[valueID] = '%#f' %vs

    vRange = getVRANGE()

    vMin = -100.0
    vMax = 100.0

    if vRange == '-6/+16' :
      vMin = -6.0
      vMax = 16.0
    elif vRange == '-16/+6' :
      vMin = -16.0
      vMax = 6.0

    if vs < vMin or vs > vMax :
      if isPrint:
        printWarning('Source V out of range')


def getVSOURCE():
    ###### get VSOURCE ######
    regBits = Thctl_Reg.read(Thctl_Segment.TH_DC_DAC)
    regBits = (reg32Dat(regBits) >> 16 ) & 0x0000ffff
    dacVal = getVSfromCode(regBits)

    return dacVal

def getVSfromCode(code) :

    # a formula is from:
    # THCtl_Central_Resource_Proposal.pdf version 1.2 30-Sep-2010
    # page 18
    # new update of THCtl_Central_Resource_Proposal.pdf
    #vsVal = 4.096 * ( float(4*code)/65536.0 - 0.00993526)
    vsVal = 4.096 * ( float(4*code)/65536.0 - 0.003996)

    return vsVal


def getCodefromVS(vsVal) :

    # inverse function of getVSfromCode(code)
    # new update of THCtl_Central_Resource_Proposal.pdf
    #code = int(((vsVal/4.096 + 0.00993526)*65536) / 4 )
    code = int(((vsVal/4.096 + 0.003996)*65536) / 4 )

    return code


def updateDAC():
    ###### update DAC ######
    valueID = VIcommand['DAC']
    dac = getDAC()
    VIvalue[valueID] = '%s' %dac


def getDAC():
    ###### get DAC ######
    dac = Thctl_Reg.read(Thctl_Segment.TH_DC_DAC)
    dac = (reg32Dat(dac) >> 16 ) & 0x0000ffff

    return dac


def updateVPOLARITY():
    ###### update VPOLARITY ######
    valueID = VIcommand['VPOLARITY']
    plVal = getVPOLARITY()

    VIvalue[valueID] = plVal


def getVPOLARITY():
    ###### get VPOLARITY ######
    val = Thctl_Reg.read(Thctl_Segment.TH_DC_VSRC)
    val = reg32Dat(val) & 0x4000
    if val == 0 :
         plVal = 'pos'
    else :
         plVal = 'neg'

    return plVal


def updateVRANGE():
    ###### update VRANGE ######
    valueID = VIcommand['VRANGE']
    vrVal = getVRANGE()
    VIvalue[valueID] = vrVal

    return vrVal

def getVRANGE():
    ###### get VRANGE ######
    val = Thctl_Reg.read(Thctl_Segment.TH_DC_S0CSR)
    val = reg32Dat(val) & 0x6000
    regBits = val >> 12
    vrVal = ''
    if regBits == 0x02 :
        vrVal = '-16/+6'
    elif regBits == 0x01 :
        vrVal = '-6/+6'
    elif regBits == 0x00 :
        vrVal = '-6/+16'
    else :
        vrVal = 'illegal'

    return vrVal


def updateISOURCE(isPrint = True):
    ###### update ISOURCE ######
    isID = VIcommand['ISOURCE']
    ipolID = VIcommand['IPOLARITY']
    dacVal = getISOURCE()
    if dacVal == False :
        VIvalue[isID] = 'Unknown value'
        return

    iPol = getIPOLARITY()

    if iPol == 'neg' :
        dacVal = -dacVal

    VIvalue[isID] = '%#f' %dacVal

    iRange = getIRANGE()
    mA = convertIr2mA(iRange)
    iCur = abs(dacVal)
    isWarning = False
    if mA == '10uA'     and iCur > 0.01 :
      isWarning = True
    elif mA == '100uA'  and iCur > 0.1 :
      isWarning = True
    elif mA == '1mA'    and iCur > 1.0 :
      isWarning = True
    elif  mA == '10mA'  and iCur > 10.0 :
      isWarning = True
    elif  mA == '100mA' and iCur > 100.0 :
      isWarning = True

    if isWarning and isPrint:
      printWarning('I source out of range')


def getISOURCE():
    ###### get ISOURCE ######
    iRange = getIRANGE()
    rVal = convertIr2Ohm(iRange)
    if rVal == 0 :
        printError('Irange illegal value')
        return False

    regBits = getDAC()

    iS = getISfromCode(regBits, rVal)

    return iS


def updateIPOLARITY() :

    ###### update IPOLARITY #####
    valueID = VIcommand['IPOLARITY']
    VIvalue[valueID] = getIPOLARITY()

def getIPOLARITY() :

    ###### get IPOLARITY #####
    val= Thctl_Reg.read(Thctl_Segment.TH_DC_S2CSR)
    val = (reg32Dat(val) & 0x00007800) >> 12
    if val == 0 :
         iPol = 'pos'
    elif  val == 4 :
         iPol = 'neg'
    else :
         iPol = 'illegal'

    return iPol


def updateIRANGE():
    ###### update IRANGE #####
    valueID = VIcommand['IRANGE']
    iRange = getIRANGE()
    val = convertIr2mA(iRange)
    VIvalue[valueID] = val
    if val == 'illegal' :
        # illegal
        printError('Isource illegal value')

def getIRANGE():
    ###### update IRANGE #####
    iRange = Thctl_Reg.read(Thctl_Segment.TH_DC_S3CSR)
    iRange = (reg32Dat(iRange) & 0x007000) >> 12

    return iRange


def convertIr2mA(iRange):
    ###### convert IRANGE to mA #####

    # do not use TH_DC_REFR for getting resistance value
    # TH_DC_S3CSR shoul be used and a formula of
    # THCtl_Central_Resource_Proposal.pdf version 1.2 15-July-2010
    # page 24/25 table 12
    if iRange == 0 :
        # 10uA
        val = '10uA'
    elif iRange == 1 :
        # 100uA
        val = '100uA'
    elif iRange == 2 :
        # 1mA
        val = '1mA'
    elif iRange == 3 :
        # 10mA
        val = '10mA'
    elif iRange == 4 :
        # 100mA
        val = '100mA'
    else :
        val = 'illegal'

    return val


def convertmA2RV(mA):
    ###### convert IRANGE to mA #####

    # THCtl_Central_Resource_Proposal.pdf version 1.2 15-July-2010
    # page 24/25 table 12
    if mA == '10uA' :
        # 800 kOhm
        rVal = 800000
    elif mA == '100uA' :
        # 100 kOhm
        rVal = 100000
    elif mA == '1mA' :
        # 10k Ohm
        rVal = 10000
    elif  mA == '10mA' :
        # 1k Ohm
        rVal = 1000
    elif  mA == '100mA' :
        # 100 Ohm
        rVal = 100
    else :
        rVal = 0 # 'illegal'

    return rVal



def convertIr2Ohm(iRange):
    ###### convert IRANGE to Ohm #####

    # do not use TH_DC_REFR for getting resistance value
    # TH_DC_S3CSR shoul be used and a formula of
    # THCtl_Central_Resource_Proposal.pdf version 1.2 15-July-2010
    # page 24/25 table 12
    if iRange == 0 :
        # 10uA
        # 800k ohm
        rVal = 800000
    elif iRange == 1 :
        # 100uA
        # 100k ohm
        rVal = 100000
    elif iRange == 2 :
        # 1mA
        # 10k ohm
        rVal = 10000
    elif iRange == 3 :
        # 10mA
        # 1k ohm
        rVal = 1000
    elif iRange == 4 :
        # 100mA
        # 100 ohm
        rVal = 100
    else :
        rVal = 0 # error


    return rVal

def reg32Dat(dat) :

    retDat = dat

    if retDat < 0 :
      retDat = 0xffffffffL + retDat + 1

    return retDat


def getISfromCode(code, rVal) :

    # a formula is from:
    # THCtl_Central_Resource_Proposal.pdf version 1.2 30-Sep-2010
    # page 25
    # new update of THCtl_Central_Resource_Proposal.pdf
    #isVal = ((4.096 * ( float(4*code)/65536.0 - 0.00993526)) /rVal) *1000 #mA
    isVal = ((4.096 * ( float(4*code)/65536.0 - 0.003996)) /rVal) *1000 #mA

    return isVal

def getCodefromIS(isVal, rVal) :

    # a formula is from:
    # THCtl_Central_Resource_Proposal.pdf version 1.2 30-Sep-2010
    # page 25
    isVal= isVal/1000 # Change to Amp
    vS = isVal * rVal
    # new update of THCtl_Central_Resource_Proposal.pdf
    #vS = vS/4.096 + 0.00993526
    vS = vS/4.096 + 0.003996
    vS = vS * 65536
    vS = vS/4
    code = int(vS)

    return code


""""
def cmdIDAC(argVal):

    retVal = True

    valueID = VIcommand['IDAC']

    # the following relays should be closed:
    # "O_VHS_VHF"    - K10

    # close necessary swithes:
    closeSwitches = ['K10']
    retVal = cmdCLOSE(closeSwitches)
    if retVal == False :
        printError('Can not open relays')
        return False


    retVal = ivDAC(argVal)
    if retVal :
        dac = Thctl_Reg.read(Thctl_Segment.TH_DC_DAC)
        dac = reg32Dat(dac) >> 16
        VIvalue[valueID] = '%#d' %dac

    return retVal
"""


"""
def readIDAC():
    ###### read IDAC ######

    IDAC command is deleted
    valueID = VIcommand['IDAC']
    dac = Thctl_Reg.read(Thctl_Segment.TH_DC_DAC)
    dac = reg32Dat(dac) >> 16
    VIvalue[valueID] = '%#d' %dac
"""

#################################################

if __name__ == "__main__":
    """
        Main entry.
    """

    InstrSlot.setSlots('PHX_THCTL', 'Seg2')
    findSlots()
    #assignReg, assignInstr = InstrSlot.setInstrument('_Slot62.PHX_THCTL', 'PHX_THCTL', 'Seg2') 
    assignReg, assignInstr = InstrSlot.setInstrument('_Slot30.PHX_THCTL', 'PHX_THCTL', 'Seg2') 
    globals()["Thctl_Reg"]  = assignReg
    globals()["instrThctl"] = assignInstr
    
    stateInit()

    getCommand()



