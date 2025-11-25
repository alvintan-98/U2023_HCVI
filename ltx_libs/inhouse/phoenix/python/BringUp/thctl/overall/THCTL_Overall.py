#!/usr/bin/python3


# Import modules.


import sys, getopt, traceback, os, string, time

from stat import *

PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../../utils")
sys.path.append(UTIL_PATH)
import InstrSlot

sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

processTHCTL = True
fromTHCTL    = True

#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"
try :
    import InstrGeneric
except :
    processTHCTL = False
    fromTHCTL = False
    traceback.print_exc(file=open(__traceFile,"w"))
    print('CAP server is offline. THCTL_Overall works in presentation mode.')


if processTHCTL :
    #import InstrGeneric
    import THCTL  # import the THCTL registers, ** assure path is in PYTHONPATH
    import SDU
    from InstrGeneric import TesterBus # Make testerBus local for access.
    from TesterBus import CAP # Make Cap local for access.


# Private names.
__version = "1.0b"
__date = "$Date:$"
__line = 0


__traceFile = "PythonStackCallLog.txt"
#__traceFile = "/dev/null"
__logFile = "BringUpLog.txt"


__isError = False
__isWarning = False

### maybe it will be needed for 'Temp_sense_DC' 
#slotNumNameId = {slotNum:[slotName,slotId],...} 
#           {slot number : slot name and slot ID,...}
#slotNumNameId = {}

Thctl_Reg    = None
Thctl_Reg0    = None
Thctl_Segment = THCTL.SEG2.THC
Thctl_Segment0 = THCTL.SEG0.CPIN
instrThctl = None
                          
#################################################################
##### find THCTL slots


def findSlots() :

    retLst = []
    for lst in list(InstrSlot.slotIdName.values()) :
        retLst.append(lst[0] + "." + lst[1])
    
    return retLst

    
####################    
# dictinary of all commands
VIcommand = {'START'      :1,  'STOP'       :2,  'ARM'        :3,  'PRESCALE':4,     \
             'START_DIAG' :5,  'STOP_DIAG'  :6,  'ARM_DIAG'   :7,                    \
             'CLK_REF50'  :8,  'CLK_1074'   :9,  'CLKRST'  :10,                      \
             'DCSYNCPER'  :11, 'DCSYNCFREQ' :12, 'PWVAL':13,                    \
             'LOW_LIMIT'  :14,  'SOAK'      :16, 'REQUEST_RPM' :17,    \
             'TEMP_LO_LIM':18, 'TEMP_HI_LIM':19, 'TEMP_KILL'  :20,                    \
             'DCSYNCPER_N':21, 'DCSYNCFREQ_N':22                    \
            }

# command aliases
alias = {'STR' :'START',       \
         'STP' :'STOP',        \
         'ARM' :'ARM',         \
         'PRE' : 'PRESCALE',   \
         'STRD':'START_DIAG',  \
         'STPD':'STOP_DIAG',   \
         'ARMD':'ARM_DIAG',    \
         'CLK5':'CLK_REF50',   \
         'CLK1':'CLK_1074',    \
         'CLKR':'CLKRST',      \
         'DCP' :'DCSYNCPER',   \
         'DCF' :'DCSYNCFREQ',  \
         'PWV' :'PWVAL',       \
         'LL'  :'LOW_LIMIT',   \
         'SK'  :'SOAK',
     'RRPM':'REQUEST_RPM',         
         'TL'  :'TEMP_LO_LIM', \
         'TH'  :'TEMP_HI_LIM', \
         'TK'  :'TEMP_KILL',    \
         'DCPN' :'DCSYNCPER_N',   \
         'DCFN' :'DCSYNCFREQ_N'  \
        }


# GUI interface dictionaries
# TMUState, CLKState, FANState, TMPState - for GUI mapping
# ***State = { 'Name group on panel' :(Number in the group, 'Value')}

TMUState = {'Start select'   :(1,'0','[STR]'), 'Stop select'  :(2,'0','[STP]'),    \
            'Arm select'     :(3,'0','[ARM]'), 'Start_Diag In':(4,'0','[STRD]'),   \
            'Stop_Diag In'   :(5,'0','[STPD]'), 'Arm_Diag In'  :(6,'0','[ARMD]'),  \
            'Start mux out'  :(7,'0',' '), 'Stop mux out' :(8,'0',' '),            \
            'Arm mux out'    :(9,'0',' '), 'Prescale'     :(10,'0','[PRE]'),       \
            'TMU Mod Present':(11,'No',' ')                                        \
           }          

CLKState  = {'CLK_REF50'    :(1,'0','[CLK5]'), 'CLK_1074'   :(2,'0','[CLK1]'),    \
             'DCSync period':(3,'0','[DCP]'), 'DCSync freq':(4,'0','[DCF]'),       \
             'DCSync_N period':(5,'0','[DCPN]'), 'DCSync_N freq':(6,'0','[DCFN]')       \
            }

FANState  = {'PWVAL'      :(1,'0','[PWV]'), 'PWM_Period' :(2,'0',' '),                                \
             'Low_Limit'  :(3,'0','[LL]'), 'Soak'       :(5,'0','[SK]'), 'Request RPM' : (6, '5', '[RRPM] '),  'RPM'       :(7,'0', ' '),\
             'RPM_Internal':(8,'0', ' '), 'Temp_lo_lim':(9,'0','[TL]'), 'Temp_hi_lim':(10,'0','[TH]'), 'Temp_kill' :(11,'0','[TK]') \
            }

TMPState  = {'Temp_sense_0':(1,'0',' '), 'Temp_sense_1' :(2,'0',' '), 'Temp_sense_2':(3,'0',' '), \
             'Temp_sense_3':(4,'0',' '), 'Temp_sense_4' :(5,'0',' '), 'Temp_sense_5':(6,'0',' '), \
             'Temp_sense_6':(7,'0',' '), 'Temp_sense_7' :(8,'0',' '), 'Temp_sense_8':(9,'0',' '), \
             'Temp_sense_9':(10,'0',' '),'Temp_sense_DC':(11,'0',' '), ' ':(12,' ',' ') ,'I2C Debug: ':(13,' ',' ') ,'============':(14,' ',' '),'I2C_fail_cnt':(15,'0',' ') \
            }

#################### Function sources

def stateInit() :
    """
        stateInit - read all necessary values and fills out 
                    TMUState, CLKState, FANState, TMPState
                     
        Input      - none
        
        Return     - none
        
        Called from   - during loading and GUI "Refresh" button  
        
        Call function - TMUState, CLKState, FANState, TMPState
        
    """

        
    stateCmd = (
                'START',        \
                'STOP',         \
                'ARM',          \
                'START_DIAG',   \
                'STOP_DIAG',    \
                'ARM_DIAG',     \
                'StartMux',     \
                'StopMux',      \
                'ArmMux',       \
                'PRESCALE',     \
                'TMUMod',       \
                'CLK_REF50',    \
                'CLK_1074',     \
                'DCSYNCPER',    \
                'DCSYNCFREQ',   \
                'PWVAL',        \
                'PWM_Period',   \
                'LOW_LIMIT',    \
                        
                'SOAK',         \
                'REQUEST_RPM',   
                'RPM',          \
                'TEMP_LO_LIM',  \
                'TEMP_HI_LIM',  \
                'TEMP_KILL',    \
                'Temp_sense_0', \
                'Temp_sense_1', \
                'Temp_sense_2', \
                'Temp_sense_3', \
                'Temp_sense_4', \
                'Temp_sense_5', \
                'Temp_sense_6', \
                'Temp_sense_7', \
                'Temp_sense_8', \
                'Temp_sense_9', \
                'Temp_sense_DC', \
        'I2C_fail_cnt'
               )

    for cmd in stateCmd :
        str = 'state' + cmd + '()'
        eval(str)
    

####################    TMUState
def stateSTART() :
    
    
    mxctl = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_MXCTL)) & 0x7f
    #'Start select'   :(1,'0','[STR]'),
    val = mxctl & 0x7f
    if val == 20 :
        tpl = (1, 'Slave', '[STR]')
    elif val == 21 :
        tpl = (1, 'Diag', '[STR]')
    else :
        tpl = (1, '%s' %val, '[STR]')
    
    TMUState['Start select'] = tpl
    
    
def stateSTOP() :

    mxctl = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_MXCTL)) & 0x7f00
    #'Stop select'  :(2,'0','[STP]')
    val = (mxctl >> 8) & 0x7f
    if val == 20 :
        tpl = (2, 'Slave','[STP]')
    elif val == 21 :
        tpl = (2, 'Diag','[STP]')
    else :
        tpl = (2, '%s' %val, '[STP]')
    TMUState['Stop select'] = tpl
    
def stateARM() :
    
    mxctl = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_MXCTL)) & 0x7f0000
    #'Arm select'     :(3,'0') 
    val = (mxctl >> 16) & 0x7f
    if val == 20 :
        tpl = (3, 'Slave','[ARM]')
    elif val == 21 :
        tpl = (3, 'Diag','[ARM]')
    else :
        tpl = (3, '%s' %val,'[ARM]')
    TMUState['Arm select'] = tpl
    
    
def stateSTART_DIAG() :    
    
    csr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_CSR) )
    #'Start_Diag In':(4,'0')
    val = csr & 0x00080000
    if val != 0 :
        tpl = (4, '1','[STRD]' )
    else :
        tpl = (4, '0','[STRD]' )
    TMUState['Start_Diag In'] = tpl
    

def stateSTOP_DIAG() :
    
    csr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_CSR) )
    #'Stop_Diag In'   :(5,'0')
    val = csr & 0x00400000
    if val != 0 :
        tpl = (5, '1','[STPD]' )
    else :
        tpl = (5, '0','[STPD]' )
    TMUState['Stop_Diag In'] = tpl
    
    
def stateARM_DIAG() :    
    
    csr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_CSR) )
    #'Arm_Diag In'  :(6,'0')
    val = csr & 0x02000000
    if val != 0 :
        tpl = (6, '1','[ARMD]' )
    else :
        tpl = (6, '0','[ARMD]' )
    TMUState['Arm_Diag In'] = tpl
    
    
def stateStartMux() :    
    
    csr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_CSR) )
    #'Start mux out'  :(7,'0')
    val = csr & 0x80000
    if val != 0 :
        tpl = (7, '1',' ')
    else :
        tpl = (7, '0',' ')
    TMUState['Start mux out'] = tpl


def stateStopMux() :
    
    csr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_CSR) )
    #'Stop mux out' :(8,'0')
    val = csr & 0x400000
    if val != 0 :
        tpl = (8, '1',' ')
    else :
        tpl = (8, '0',' ')
    TMUState['Stop mux out'] = tpl
    

def stateArmMux() :
    
    csr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_CSR) )
    #'Arm mux out'    :(9,'0')
    val = csr & 0x2000000
    if val != 0 :
        tpl = (9, '1',' ')
    else :
        tpl = (9, '0',' ')
    TMUState['Arm mux out'] = tpl
    
    
def statePRESCALE() :    
    
    #'Prescale'     :(10,'0')
    pscl = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_PSCL)) & 0x1f
    bits = {0x4:'1', 0x0:'2', 0x1:'4', 0x02:'8', 0x03:'16', 0x10:'Bypass'}
    if pscl not in list(bits.keys()) :
        pscl = 0x10 # Bypass
    val = bits[pscl]
    tpl = (10, val, '[PRE]')
    TMUState['Prescale'] = tpl
    
    
def stateTMUMod() :    
    
    csr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_TMU_CSR) )
    #'TMU Mod Present':(11,'No')
    tmuRider = csr & 0x01
    if tmuRider == 1:
        tpl = (11, 'Yes',' ')
    else :
            tpl = (11, 'No',' ')
    TMUState['TMU Mod Present'] = tpl



####################    CLKState
def stateCLK_REF50() :

    #'CLK_REF50'    :(1,'0')

    regBits = 0xa00     # select main DDS (AD9912)
    Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
    regBits = 0xb94     # load FTW from main DDS into DDSDAT0 and DDSDAT1
    Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
    time.sleep(0.0015)
    
    dat0 = reg32Dat(Thctl_Reg.read(Thctl_Segment.DDSDAT0))
    dat1 = reg32Dat(Thctl_Reg.read(Thctl_Segment.DDSDAT1))
        
    res64 = (dat1 << 32) + dat0
    val = res64 / pow(2,19)
    
    tpl = (1,'%s Hz' %val,'[CLK5]')
    CLKState['CLK_REF50'] = tpl


def stateCLK_1074() :
    
    #'CLK_1074'   :(2,'0')
    
    regBits = 0x800     # select reference DDS (AD9956)
    Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
    
    regBits = 0x986     # load FTW from ref DDS into DDSDAT0 and DDSDAT1
    Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
    time.sleep(0.0015)
    
    dat0 = reg32Dat(Thctl_Reg.read(Thctl_Segment.DDSDAT0))
    dat1 = reg32Dat(Thctl_Reg.read(Thctl_Segment.DDSDAT1))
        
    res64 = (dat1 << 32) + dat0
    
    if (res64 == 0) :
        tpl = (2,'0 Hz','[CLK1]')
    else :
        val = (10000000 * pow(2,50)) / res64
        tpl = (2,'%s Hz' %val,'[CLK1]')
    
    CLKState['CLK_1074'] = tpl
        
def stateDCSYNCPER() :

    #'DCSync period':(3,'0')
    valn = 0
    if instrThctl.getName() == "PHX_THCTL3":
        Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg0"))
        offs = (1 << Thctl_Segment0.DCSYNC_CLK2_SEL_OFFSET) | Thctl_Segment0.DCSYNC_CLK2_SEL_WE
        Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,offs)
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment0.DCSYNC_CLK2)) & 0xffff
        offs = (2 << Thctl_Segment0.DCSYNC_CLK2_SEL_OFFSET) | Thctl_Segment0.DCSYNC_CLK2_SEL_WE
        Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,offs)
        valn = reg32Dat(Thctl_Reg.read(Thctl_Segment0.DCSYNC_CLK2)) & 0xffff
        Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg2"))
    else:
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CLKDCSYNC)) & 0xffff
    tpl = (3, '%s ns' %(val *10),'[DCP]')
    tpln = (5, '%s ns' %(valn *10),'[DCPN]')
    CLKState['DCSync period'] = tpl
    CLKState['DCSync_N period'] = tpln
    
    
def stateDCSYNCFREQ() :
    
    #'DCSync freg':(4,'0')
    valn = 0
    if instrThctl.getName() == "PHX_THCTL3":
        Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg0"))
        offs = (1 << Thctl_Segment0.DCSYNC_CLK2_SEL_OFFSET) | Thctl_Segment0.DCSYNC_CLK2_SEL_WE
        Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,offs)
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment0.DCSYNC_CLK2)) & 0xffff
        offs = (2 << Thctl_Segment0.DCSYNC_CLK2_SEL_OFFSET) | Thctl_Segment0.DCSYNC_CLK2_SEL_WE
        Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,offs)
        valn = reg32Dat(Thctl_Reg.read(Thctl_Segment0.DCSYNC_CLK2)) & 0xffff
        Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg2"))
    else:
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CLKDCSYNC)) & 0xffff
    if valn != 0 :
        valn = float(100000.0 / valn)
    else :
        valn = 0        
    if val != 0 :
        val = float(100000.0 / val)
    else :
        val = 0        
    tpl = (4, '%s kHz' %val,'[DCF]')
    tpln = (6, '%s kHz' %valn,'[DCFN]')
    CLKState['DCSync freq'] = tpl
    CLKState['DCSync_N freq'] = tpln


####################    FANState
def statePWVAL() :

    #'PWVAL' :(1,'0')
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR)) & 0xffff
    val = val * 4
    tpl = (1, '%s uS' %val,'[PWV]')
    FANState['PWVAL'] = tpl
    
def statePWM_Period() :

    #'PWM_PERIOD' :(2,'0')
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_PER)) & 0xffff
    val = val * 4
    tpl = (2, '%s uS' %val,' ')
    FANState['PWM_Period'] = tpl

    
def stateLOW_LIMIT() :
    
    #'Low_Limit'  :(3,'0')
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_LIMLO))  & 0xffff
    val = val * 4
    tpl = (3, '%s uS' %val,'[LL]')
    FANState['Low_Limit'] = tpl
    

    
def stateSOAK() :
    
    #'Soak'       :(5,'0')
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_SOAK))  & 0xffff
    tpl = (5, '%s S' %val,'[SK]')
    FANState['Soak'] = tpl
    
    
def stateREQUEST_RPM() :
    #'RRPM'      :(6,'0')
    #time.sleep(2)
    val = ((Thctl_Reg.read(Thctl_Segment.TH_FAN_TACHV))  & 0x70000) >> 16
    #aval = Thctl_Reg.read(Thctl_Segment.TH_FAN_TACHV)
    #print ('aval is ', aval)
    tpl = (6, '%s' %val, '[RRPM] ')
    FANState['Request_RPM'] = tpl


def stateRPM() :    
    #'RPM'      :(7,'0')
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_TACHV))  & 0xffff
    tpl = (7, '%s' %(val*10), ' ')
    FANState['RPM'] = tpl
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_TACHVI))  & 0xffff
    tpl = (8, '%s' %(val*10), ' ')
    FANState['RPM_Internal'] = tpl
    

def stateTEMP_LO_LIM() :
    #'Temp_lo_lim':(9,'0')
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIR_LIMLO))  / 8.0 
    val = '%.3f' % val
    tpl = (9, '%s C' %val,'[TL]')
    FANState['Temp_lo_lim'] = tpl
    
def stateTEMP_HI_LIM() :

    #'Temp_hi_lim':(10,'0')
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIR_LIMHI))  / 8.0
    val = '%.3f' % val    
    tpl = (10, '%s C' %val,'[TH]')
    FANState['Temp_hi_lim'] = tpl


def stateTEMP_KILL() :    
    
    #'Temp_kill':(11,'0') 
    val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIR_KILL))  / 8.0
    val = '%.3f' % val
    tpl = (11, '%s C' %val,'[TK]')
    FANState['Temp_kill'] = tpl


####################    TMPState    
def stateTemp_sense_0() :
    #'Temp_sense_0':(1,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR)) 
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
    if csr & 0x200000 : #termal sencor I2C error
        tpl = (0, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (0, 'too high flag',' ' )
    elif fancsr & 0x200000 : # temperature measured over killit value
        tpl = (0, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP0))  /8.0
        val = '%.3f' % val
        tpl = (0, '%s C' %val,' ')
        
    TMPState['Temp_sense_0'] = tpl


def stateTemp_sense_1() :    
    #'Temp_sense_1' :(2,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR))
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
    if csr & 0x200000 : #termal sencor I2C error
        tpl = (2, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (2, 'too high flag',' ' )
    elif fancsr & 0x400000 : # temperature measured over killit value
        tpl = (2, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP1))  /8.0
        val = '%.3f' % val
        tpl = (2, '%s C' %val,' ')
    
    TMPState['Temp_sense_1'] = tpl
    
def stateTemp_sense_2() :    

    #'Temp_sense_2':(3,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR)) 
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR)) 
    if csr & 0x200000 : #termal sencor I2C error
        tpl = (3, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (3, 'too high flag',' ' )
    elif fancsr & 0x800000 : # temperature measured over killit value
        tpl = (3, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP2))  / 8.0
        val = '%.3f' % val
        tpl = (3, '%s C' %val,' ')
    
    TMPState['Temp_sense_2'] = tpl
    
def stateTemp_sense_3() :

    #'Temp_sense_3':(4,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR))
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
    if csr & 0x200000 : #termal sencor I2C error
        tpl = (4, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (4, 'too high flag',' ' )
    elif fancsr & 0x1000000 : # temperature measured over killit value
        tpl = (4, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP3))   /8.0
        val = '%.3f' % val
        tpl = (4, '%s C' %val,' ')
    
    TMPState['Temp_sense_3'] = tpl
    

def stateTemp_sense_4() :

    #'Temp_sense_4' :(5,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR))
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
    if csr & 0x200000 : #termal sencor I2C error
        tpl = (5, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (5, 'too high flag',' ' )
    elif fancsr & 0x2000000 : # temperature measured over killit value
        tpl = (5, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP4))  /8.0
        val = '%.3f' % val
        tpl = (5, '%s C' %val,' ')
    
    TMPState['Temp_sense_4'] = tpl


def stateTemp_sense_5() :
    
    #'Temp_sense_5':(6,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR)) 
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
    if csr & 0x200000 : #termal sencor I2C error
        tpl = (6, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (6, 'too high flag',' ' )
    elif fancsr & 0x4000000 : # temperature measured over killit value
        tpl = (6, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP5))  /8.0
        val = '%.3f' % val
        tpl = (6, '%s C' %val,' ')
    
    TMPState['Temp_sense_5'] = tpl
    

def stateTemp_sense_6() :
    
    #'Temp_sense_6':(7,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR))
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
    if csr & 0x200000 : #termal sencor I2C error
        tpl = (7, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (7, 'too high flag',' ' )
    elif fancsr & 0x8000000 : # temperature measured over killit value
        tpl = (7, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP6))  /8.0
        val = '%.3f' % val
        tpl = (7, '%s C' %val,' ')
    
    TMPState['Temp_sense_6'] = tpl
    
    
def stateTemp_sense_7() :    
    
    #'Temp_sense_7' :(8,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR)) 
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
    if csr & 0x200000 : #termal sencor I2C error
        tpl = (8, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (8, 'too high flag',' ' )
    elif fancsr & 0x10000000 : # temperature measured over killit value
        tpl = (8, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP7))  /8.0
        val = '%.3f' % val
        tpl = (8, '%s C' %val,' ')
    
    TMPState['Temp_sense_7'] = tpl
    
    
def stateTemp_sense_8() :    

    #'Temp_sense_8':(9,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR))
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
    if csr & 0x200000 : #termal sencor I2C error
        tpl = (9, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (9, 'too high flag',' ' )
    elif fancsr & 0x20000000 : # temperature measured over killit value
        tpl = (9, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP8))  / 8.0
        val = '%.3f' % val
        tpl = (9, '%s C' %val,' ')
    
    TMPState['Temp_sense_8'] = tpl
    

def stateTemp_sense_9() :

    #'Temp_sense_9':(10,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR))
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
    if csr & 0x400000 : #termal sencor I2C error
        tpl = (10, 'I2C error',' ' )
    elif csr & 0x10000 : #termal sencor too high flag set
        tpl = (10, 'too high flag',' ' )
    elif fancsr & 0x40000000 : # temperature measured over killit value
        tpl = (10, 'over killit',' ' )
    else :        
        val = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_AIRTMP9))  /8.0
        val = '%.3f' % val
        tpl = (10, '%s C' %val,' ')
    
    TMPState['Temp_sense_9'] = tpl
    
def stateTemp_sense_DC() :


    #'Temp_sense_DC':(11,'0')
    csr    = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_CSR))
    fancsr = reg32Dat(Thctl_Reg.read(Thctl_Segment.TH_FAN_CSR))
        
    if csr & 0x10000 : #termal sencor too high flag set
        tpl = (11, 'too high flag' )
    elif fancsr & 0x80000 : # termal sensor I2C statemachine error
        tpl = (11, 'I2C error',' ' )
    else :
        #val = Sdu_Instr0.getBoardTemperature()
        val = instrThctl.getBoardTemperature() 
        val = '%.3f' % val
        tpl = (11, '%s C' %val,' ')
        
        """
        slot = Thctl_Reg.read(Thctl_Segment.TH_TMU_MXCTL) & 0xef
        if slot in slotNumNameId :
            slotName = slotNumNameId[slot][0]
            slotRsrc = TesterBus.Resource(slotName)
            instrX = slotRsrc.getInstrument()
            val = instrX.getBoardTemperature()
        else :
            val = instrThctl.getBoardTemperature()
        tpl = (11, '%s C' %val,' ')
        """

    
    TMPState['Temp_sense_DC'] = tpl



def stateI2C_fail_cnt() :

    val = Thctl_Reg.read(Thctl_Segment.TH_I2CFAILCNT)  
    tpl = (15, '%s ' %val,' ')

    TMPState['I2C_fail_cnt'] = tpl


          
errorLst = []

def printError(reason):
    """
        printError - output error message
                     
        Input      - string meassge
        
        Return     - none
        
    """

    errorLst.append('ERROR: ' + reason)


#################### input line parsing section
"""
           Section of input line parsing, alias substituion, etc...
"""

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
        
        Standard command list - '?', 'help', 'ref', 'block', 'a(lias)'
    """
    
    line = ''
    while line != 'end' and line != 'e' :
        line = input('Input command:').lstrip(' ').rstrip(' ')
        if line == 'end' or line =='e' :
            continue
            
        # replace comma by space. both comma and space can delimit the commands
        line = line.replace(',', ' ')
        
        # create a list of the strings
        line = line.upper()
        lineLst = line.split(' ')
        lineCmd = lineLst[0]
        isGeneral = True
        
        # check - is a first string a standard command?
        standardCmdLst = ( 'A')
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
        

def cmdStandard(cmd):
    """
        cmdStandard - Standard command processor.
        
        Input       - the value of standard command list
        
        Return      - none
        
        Called from   - getCommand        
    """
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
        command list - 
                               
        Input        - 'line' is the input line and is used wor error message only
                       'lineLst' is a list of words extracted from 'line'
        
        Return       - True: if input line contains no syntax error in command definition
                       and command's arguments are correct
                       False: otherwise
                      
       Called from   - getCommand
        
       Call function - all general

    """

    genCommands = list(VIcommand.keys()) 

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
        
        if len(argLst) == 0 :
            if cmd != "CLKRST" :
                printError('Command "%s" should have one argument.' %cmd)
                return False
            else :
                argLst.append("")
        elif len(argLst) > 1 :
                printError('Unrecognized "%s" parameter or command.' %argLst[1]) 
                return False 
        str += '(argLst[0])'

        retVal, argLst = eval(str)
        if retVal == False :
            printError('Command line is ignored.')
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
       
       
####################
"""
           Section of general command execution
"""       
        
def cmdSTART(argVal):
        
    """
        cmdSTART       - "open" command processor.
        
        Input         - argument list
        
        Return        - True/False
        
        Called from   - cmdGeneral
        
        Call function - checkSTART
    """
    
    retVal = True
    
    
    if processTHCTL :
        regBits = 0x80 | argVal
        Thctl_Reg.write(Thctl_Segment.TH_TMU_MXCTL, regBits)
        if argVal == 20 :
            tpl = (1, 'Slave')
        elif argVal == 21 :
            tpl = (1, 'Diag')
        else :
            tpl = (1, '%s' %argVal)
        TMUState['Start select'] = tpl
    
    if fromTHCTL :
        stateSTART()
        
    return retVal


def cmdSTOP(argVal):

    """
        cmdSTOP      - "close" command processor.
        
        Input         - argument list
        
        Return        - True/False
        
        Called from   - cmdGeneral
        
        Call function - checkCLOSE
    """
    
    retVal = True
    
    
    if processTHCTL :
        val = argVal << 8
        regBits = 0x8000 | (argVal << 8)
        Thctl_Reg.write(Thctl_Segment.TH_TMU_MXCTL, regBits)
        if argVal == 20 :
            tpl = (2, 'Slave')
        elif argVal == 21 :
            tpl = (2, 'Diag')
        else :
            tpl = (2, '%s' %argVal)
        TMUState['Stop select'] = tpl
    
    if fromTHCTL :
        stateSTOP()
    
    return retVal


def cmdARM(argVal):

    """
        cmdARM     - "ARM" command processor.
        
        Input         - argument list
        
        Return        - True/False
        
        Called from   - cmdGeneral
        
        Call function - checkARM
    """
    
    retVal = True
    
    if processTHCTL :
        regBits = 0x800000 | ( argVal << 16)
        Thctl_Reg.write(Thctl_Segment.TH_TMU_MXCTL, regBits)
        if argVal == 20 :
            tpl = (3, 'Slave')
        elif argVal == 21 :
            tpl = (3, 'Diag')
        else :
            tpl = (3, '%s' %argVal)
        TMUState['Arm select'] = tpl
        
    if fromTHCTL :
        stateARM()
    
    return retVal


def cmdPRESCALE(argVal):

    """
        cmdPRESCALE    - "measure" command processor.
        
        Input         - argument list
        
        Return        - True/False
        
        Called from   - cmdGeneral
        
        Call function - none
    """

    retVal = True
        
    if processTHCTL :
        bits = {1:0x4, 2:0x0, 4:0x1, 8:0x02, 16:0x03}
        regBits = bits[argVal]
        Thctl_Reg.write(Thctl_Segment.TH_TMU_PSCL, regBits)
        tpl = (10, '%s' %argVal)
        TMUState['Prescale'] = tpl
    
    if fromTHCTL :
        statePRESCALE()
        
    return retVal


def cmdSTART_DIAG(argVal):

    retVal = True
    
    if processTHCTL :
        if argVal == 1 :
            regBits = 0x180000
        else :
            regBits = 0x100000
        Thctl_Reg.write(Thctl_Segment.TH_TMU_CSR, regBits)
        tpl = (4, '%s' %argVal)
        TMUState['Start_Diag In'] = tpl   
    
    if fromTHCTL :
        stateSTART_DIAG()
    
    return retVal


def cmdSTOP_DIAG(argVal):

    retVal = True
    
    if processTHCTL :
        if argVal == 1 :
            regBits = 0xc00000
        else :
            regBits = 0x800000
        Thctl_Reg.write(Thctl_Segment.TH_TMU_CSR, regBits)
        tpl = (5, '%s' %argVal)
        TMUState['Stop_Diag In'] = tpl   
    
    if fromTHCTL :
        stateSTOP_DIAG()
        
    return retVal
    
    
def cmdARM_DIAG(argVal):

    retVal = True
    
    if processTHCTL :
        if argVal == 1 :
            regBits = 0x6000000
        else :
            regBits = 0x4000000
        Thctl_Reg.write(Thctl_Segment.TH_TMU_CSR, regBits)
        tpl = (6, '%s' %argVal)
        TMUState['Arm_Diag In'] = tpl       
    
    if fromTHCTL :
        stateARM_DIAG()
    
    return retVal
    
    
def cmdCLK_REF50(argVal):

    retVal = True
        
    if processTHCTL :
        regBits = 0xa00      # select main DDS (AD9912)
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        
        dat1 = 0
        dat0 = argVal * pow(2,19)
        fullReg = 0xffffffff
        if dat0 > fullReg :
            dat1 = dat0 >> 32
            dat0 = dat0 & fullReg

        Thctl_Reg.write(Thctl_Segment.DDSDAT0,dat0)
        Thctl_Reg.write(Thctl_Segment.DDSDAT1,dat1)
        
        regBits = 0xb14     # load FTW into  main DDS
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        time.sleep(0.0015) # sleep 1.5mS
        
        tpl = (1,'%s Hz' %argVal)
        CLKState['CLK_REF50'] = tpl
        
    if fromTHCTL :
        stateCLK_REF50()
        
    return retVal
    
    
def cmdCLK_1074(argVal):

    retVal = True
    
    if processTHCTL :
        regBits = 0x800     # select reference DDS (AD9956)
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        
        res64 = int((10000000 * pow(2,50)) / argVal)
        
        dat1 = 0
        dat0 = res64
        fullReg = 0xffffffff
        if res64 > fullReg :
            dat1 = res64 >> 32
            dat0 = res64 & fullReg
            
        Thctl_Reg.write(Thctl_Segment.DDSDAT0,dat0)
        Thctl_Reg.write(Thctl_Segment.DDSDAT1,dat1)
        
        regBits = 0x906     # load FTW into reference DDS
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        time.sleep(0.0015) # sleep 1.5mS
        
        tpl = (2,'%s Hz' %argVal)
        CLKState['CLK_1074']  = tpl
        
    if fromTHCTL :
        stateCLK_1074()
    
    return retVal
    
    
def cmdCLKRST(argVal):

    retVal = True
    
    if processTHCTL :
        regBits = 0x10  # pusle  the reset linethe DDS module
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        time.sleep(0.0015)
        
        ########## AD9956 ##########
        regBits = 0x800 # select reference DDS (AD9956)
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        
        dat0 = 0x4010
        dat1 = 0x0
        Thctl_Reg.write(Thctl_Segment.DDSDAT0,dat0)
        Thctl_Reg.write(Thctl_Segment.DDSDAT1,dat1)
        regBits = 0x900     # write ref DDS reg 00 to 0x4010
                            # sets up additional control parameters
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        time.sleep(0.0015)
        
        dat0 = 0x790017
        dat1 = 0x0
        Thctl_Reg.write(Thctl_Segment.DDSDAT0,dat0)
        Thctl_Reg.write(Thctl_Segment.DDSDAT1,dat1)
        regBits = 0x901     # write ref DDS reg 01 t0 0x790017
                            # sets up additional control parameters
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        time.sleep(0.0015)
        
        # 0x98968000000 is 10743741824
        dat0 = 0x68000000
        dat1 = 0x989
        #dat0 = 0xf3 
        #dat1 = 0xff36abf4
        Thctl_Reg.write(Thctl_Segment.DDSDAT0,dat0)
        Thctl_Reg.write(Thctl_Segment.DDSDAT1,dat1)
        regBits = 0x906     # write ref DDS FTW to 0x98968000000
                            # sets reference loop to 2^30 hertz
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        time.sleep(0.0015)
        
        # update panel for CLK_1074
        stateCLK_1074()
        
        ########## AD9912 ##########
        regBits = 0xa00 # select main DDS (AD9912)
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        
        dat0 = 0x000009020099
        dat1 = 0x0
        Thctl_Reg.write(Thctl_Segment.DDSDAT0,dat0)
        Thctl_Reg.write(Thctl_Segment.DDSDAT1,dat1)
        regBits = 0xb10     # write main DDS serial communication register to 0x9020099
                            # sets up proper serial communication
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        time.sleep(0.0015)
        
        dat0 = 0x90
        dat1 = 0x0
        Thctl_Reg.write(Thctl_Segment.DDSDAT0,dat0)
        Thctl_Reg.write(Thctl_Segment.DDSDAT1,dat1)
        regBits = 0xb11     # load 0x90 into main DDS power down register
                            # disables unused DDS logic
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        time.sleep(0.0015)
        
        # 0x17d784000000 is 50MHz
        dat0 = 0x84000000
        dat1 = 0x17d7
        Thctl_Reg.write(Thctl_Segment.DDSDAT0,dat0)
        Thctl_Reg.write(Thctl_Segment.DDSDAT1,dat1)
        regBits = 0xb14     # load frequency tuning word (FTW) into main DDS
                            # 0x17d784000000 is 50MHz
                            # DDSDAT0 is LSB 32 buts
                            # DDSDAT1 is MSB 32 bits
                            # 64 bit value = Freq in Hz * 2^19
        Thctl_Reg.write(Thctl_Segment.DDSINST,regBits)
        time.sleep(0.0015)
        
        # update panel for CLK_REF50
        stateCLK_REF50()
    
    if not fromTHCTL :
        CLKState['CLK_REF50'] = (1,'50 000 000 Hz')
        CLKState['CLK_1074']  = (2,'1 0743 741 824 Hz')
        
    return retVal
    
    
def cmdDCSYNCPER(argVal):

    retVal = True
    
    if processTHCTL :
        regBits = argVal // 10
        if instrThctl.getName() == "PHX_THCTL3":
            Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg0"))
            offs = (1 << Thctl_Segment0.DCSYNC_CLK2_SEL_OFFSET) | Thctl_Segment0.DCSYNC_CLK2_SEL_WE
            Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,offs)
            Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,regBits | Thctl_Segment0.DCSYNC_CLK2_CNT_WE)
            Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg2"))
        else:
            Thctl_Reg.write(Thctl_Segment.TH_CLKDCSYNC,regBits)
        tpl = (3, '%s ns' %argVal, '[DCP]')
        CLKState['DCSync period'] = tpl
        
    if fromTHCTL :
        stateDCSYNCPER()
        stateDCSYNCFREQ()
        
    return retVal
    
    
def cmdDCSYNCPER_N(argVal):

    retVal = True
    
    if processTHCTL :
        regBits = argVal // 10
        if instrThctl.getName() == "PHX_THCTL3":
            Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg0"))
            offs = (2 << Thctl_Segment0.DCSYNC_CLK2_SEL_OFFSET) | Thctl_Segment0.DCSYNC_CLK2_SEL_WE
            Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,offs)
            Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,regBits | Thctl_Segment0.DCSYNC_CLK2_CNT_WE)
            Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg2"))
        else:
            Thctl_Reg.write(Thctl_Segment.TH_CLKDCSYNC,regBits)
        tpl = (3, '%s ns' %argVal, '[DCP]')
        CLKState['DCSync period'] = tpl
        
    if fromTHCTL :
        stateDCSYNCPER()
        stateDCSYNCFREQ()
        
    return retVal
    
    
def cmdDCSYNCFREQ(argVal):

    retVal = True
    
    if processTHCTL :
        regBits = 100000 // argVal
        if instrThctl.getName() == "PHX_THCTL3":
            Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg0"))
            offs = (1 << Thctl_Segment0.DCSYNC_CLK2_SEL_OFFSET) | Thctl_Segment0.DCSYNC_CLK2_SEL_WE
            Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,offs)
            Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,regBits | Thctl_Segment0.DCSYNC_CLK2_CNT_WE)
            Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg2"))
        else:
            Thctl_Reg.write(Thctl_Segment.TH_CLKDCSYNC,regBits)
        tpl = (4, '%s kHz' %argVal, '[DCF]')
        CLKState['DCSync freq'] = tpl
    
    if fromTHCTL :
        stateDCSYNCFREQ()
        stateDCSYNCPER()
        
    return retVal
    
    
def cmdDCSYNCFREQ_N(argVal):

    retVal = True
    
    if processTHCTL :
        regBits = 100000 // argVal
        if instrThctl.getName() == "PHX_THCTL3":
            Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg0"))
            offs = (2 << Thctl_Segment0.DCSYNC_CLK2_SEL_OFFSET) | Thctl_Segment0.DCSYNC_CLK2_SEL_WE
            Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,offs)
            Thctl_Reg.write(Thctl_Segment0.DCSYNC_CLK2,regBits | Thctl_Segment0.DCSYNC_CLK2_CNT_WE)
            Thctl_Reg.setRegisterBus(instrThctl.getRegisterBus("Seg2"))
        else:
            Thctl_Reg.write(Thctl_Segment.TH_CLKDCSYNC,regBits)
        tpl = (4, '%s kHz' %argVal, '[DCF]')
        CLKState['DCSync freq'] = tpl
    
    if fromTHCTL :
        stateDCSYNCFREQ()
        stateDCSYNCPER()
        
    return retVal
    
    
def cmdPWVAL(argVal):

    retVal = True
    
    if processTHCTL :
        argVal = argVal >> 2     #divide by 4
        regBits = 0x10000 + argVal 
        Thctl_Reg.write(Thctl_Segment.TH_FAN_CSR, regBits)

        tpl = (1, '%s mS' %argVal)
        FANState['PWVAL'] = tpl
    
    if fromTHCTL :
        statePWVAL()
    
    return retVal
    
    
def cmdLOW_LIMIT(argVal):

    retVal = True
    
    if processTHCTL :
        argVal = argVal >> 2     #divide by 4
        regBits = argVal 
        Thctl_Reg.write(Thctl_Segment.TH_FAN_LIMLO, regBits)
        tpl = (2, '%s mS' %argVal)
        FANState['Low_Limit'] = tpl
    
    if fromTHCTL :
        stateLOW_LIMIT()
    
    return retVal
    
    
    
def cmdSOAK(argVal):

    retVal = True
    
    if processTHCTL :
        regBits = argVal
        Thctl_Reg.write(Thctl_Segment.TH_FAN_SOAK, regBits)
        tpl = (4, '%s mS' %argVal)
        FANState['Soak'] = tpl
    
    if fromTHCTL :
        stateSOAK()
    
    return retVal
    

def cmdREQUEST_RPM(argVal):

    retVal = True

    if processTHCTL :
        regBits = argVal
        regBits = int(regBits)
        reg_read = Thctl_Reg.read(Thctl_Segment.TH_FAN_TACHV) & ~0x70000
        #print ('write value is 0x%x' %  ((((regBits << 16) & 0x70000) | reg_read) | Thctl_Segment.TH_FAN_TACHV_REQ_RPM_WE))
        Thctl_Reg.write(Thctl_Segment.TH_FAN_TACHV, (((regBits << 16) & 0x70000) | reg_read) | Thctl_Segment.TH_FAN_TACHV_REQ_RPM_WE)
        tpl = (5, '%s rpm' %argVal)
        #print ('tpl is ', argVal)
        FANState['Request_RPM'] = tpl

    if fromTHCTL :
    #time.sleep(2)
        stateREQUEST_RPM()

    return retVal
    
    
def cmdTEMP_LO_LIM(argVal):

    retVal = True
   
    print("argVal value", argVal)     
    if processTHCTL :
        regBits = float(argVal)    
        regBits = regBits * 8  # each bit = 0,125 deg C
        regBits = int(regBits)
        Thctl_Reg.write(Thctl_Segment.TH_AIR_LIMLO, regBits)
        tpl = (8, '%s C' %argVal)
        FANState['Temp_lo_lim'] = tpl
    
    if fromTHCTL :
        stateTEMP_LO_LIM()
    
    return retVal
    
    
def cmdTEMP_HI_LIM(argVal):

    retVal = True
    
    if processTHCTL :
    
        regBits = float(argVal)
        regBits = regBits * 8 # each bit = 0,125 deg C
        regBits = int(regBits)
        Thctl_Reg.write(Thctl_Segment.TH_AIR_LIMHI, regBits)
        tpl = (9, '%s C' %argVal)
        FANState['Temp_hi_lim'] = tpl
        
    if fromTHCTL :
        stateTEMP_HI_LIM()
    
    return retVal
    
    
def cmdTEMP_KILL(argVal):

    retVal = True
    
    if processTHCTL :
        regBits = int(argVal) * 8  # each bit = 0,125 deg C
        Thctl_Reg.write(Thctl_Segment.TH_AIR_KILL, regBits)
        tpl = (10, '%s C' %argVal)
        FANState['Temp_kill'] = tpl
        
    if fromTHCTL :
        stateTEMP_KILL()
    
    return retVal


####################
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
    delimiters = ( ',,')
    colon = ':'
    dash = '-'

    # it is all command exclude 'OPEN' and 'CLOSE'
    checkCommands = list(VIcommand.keys())
    
    replaceDash = False
    for val in tmpLst :
        for dlm in delimiters :
            val = val.replace(dlm,colon)
        
        # dash replacement
        strOC = val.upper()
        if strOC == "OPEN" or strOC == "CLOSE" :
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


def checkSTART(argVal):

    retVal, val = checkSLOT(argVal)
    
    if retVal == False :
        printError('START value is wrong')        
    return retVal, val


def checkSTOP(argVal):

    retVal,val = checkSLOT(argVal)
    if retVal == False :
        printError('STOP value is wrong')
    return retVal, val


def checkARM(argVal):

    retVal,val = checkSLOT(argVal)
    if retVal == False :
        printError('ARM value is wrong')
    return retVal, val

        
def checkSLOT(argVal):

    argVal = argVal.upper()
    retVal = True
    val = None
    if argVal == 'SLAVE' or argVal == 'SLV' :
        return retVal, int('20',10)
    if argVal == 'DIAG':
        return retVal, int('21',10)
        
    try:
        val = int(argVal,10)
        if val > 21 :
            #printError('Slot should be in range 0 - 21')
            return False, val
    except:
        return False, val

    return retVal, val


def checkPRESCALE(argVal):

    retVal = True
    val = None
    
    if argVal == 'BYP' or argVal == 'BYPASS' :
        val = 1
        return retVal, val
        
    try:
        val = int(argVal,10)
    except:
        return False, val

    if val == 1:
        return retVal, val
    else:
        if val > 16 :
            printError('PRESCALE should be <= 16')
            return False, None
        p2 = val & (val - 1)
        if p2 != 0 :
            printError('PRESCALE legal value is 2^x')
            return False, val
                        
        return retVal, val


def checkSTART_DIAG(argVal):

    retVal,val = check01(argVal)
    if retVal == False :
        printError('START_DIAG should be "0" or "1"')
    return retVal,val


def checkSTOP_DIAG(argVal):

    retVal,val = check01(argVal)
    if retVal == False :
        printError('STOP_DIAG should be "0" or "1"')
    return retVal,val


def checkARM_DIAG(argVal):

    retVal,val = check01(argVal)
    if retVal == False :
        printError('ARM_DIAG should be "0" or "1"')
    return retVal,val
    

def check01(argVal):

    try:
        val = int(argVal,10)
    except:
        return False, None
        
    if val == 0 or val == 1 :
        return True, val
    else :
        return False, None


def checkCLK_REF50(argVal):

    try:
        val = int(argVal,10)
        if val < 1 or val > 100000000000 :     
            printError('CLK_REF50 should be in 1Hz - 100000000000Hz range')
            return False, val
        return True, val
    except:
        printError('CLK_REF50 should be decimal')
        return False, val
        
        
def checkCLK_1074(argVal):

    try:
        val = int(argVal,10)
        if val < 1 or val > 100000000000 :     
            printError('CLK_1074 should be in 1Hz - 100000000000Hz range')
            return False, val
        return True, val
    except:
        printError('CLK_REF50 should be decimal')
        return False, None
        

def checkCLKRST(argVal):

    # ignore argument
    return True, argVal
    
    
def checkDCSYNCPER(argVal):

    try:
        val = int(argVal,10)
        if val >= 0 and val <= 655350 :
            return True, val
        else :
            printError('DCSYNCPER should be in 0 - 655350 range')
            return False, val
    except:
        printError('DCSYNCPER should be decimal')
        return False, None


def checkDCSYNCPER_N(argVal):
    return checkDCSYNCPER(argVal)

def checkDCSYNCFREQ(argVal):

    try:
        val = int(argVal,10)
        return True, val
    except:
        printError('DCSYNCPER should be a decimal')
        return False, None

def checkDCSYNCFREQ_N(argVal):
    return checkDCSYNCFREQ(argVal)

def checkPWVAL(argVal):

    try:
        val = int(argVal,10)
        if val > 1 and val <= 65536 :
            return True, val
        else :
            printError('PWVAL should be in 0 - 65536 range')
            return False, val
    except:
        printError('PWVAL should be decimal')
        return False, val
        
        
def checkLOW_LIMIT(argVal):

    try:
        val = int(argVal,10)
        if val >= 0 and val <= 65535 :
            return True, val
        else :
            printError('LOW_LIMIT should be in 0 - 65535 range')
            return False, val
    except:
        printError('LOW_LIMIT should be decimal')
        return False, val


        
def checkSOAK(argVal):

    try:
        val = int(argVal,10)
        if val >= 0 and val <= 65535 :
            return True, val
        else :
            printError('SOAK should be in 0 - 65535 range')
            return False, val
    except:
        printError('SOAK should be decimal')
        return False, val

def checkREQUEST_RPM(argVal):

    try:
        val = int(argVal,10)
        if val >= 0 and val <= 7 :
            return True, val
        else :
            printError('REQUEST_RRPM should be in 0 - 7 range')
            return False, val
    except:
        printError('REQUEST_RRPM should be decimal')
        return False, val



def checkTEMP_LO_LIM(argVal):
    
    #try:
     #   val = int(argVal,10)
     return True, argVal
    #except:
     #   printError('TEMP_LO_LIM should be decimal')
      #  return False, val
        
        
def checkTEMP_HI_LIM(argVal):

    #try:
     #   val = int(argVal,10)
    return True, argVal

    #except:
     #   printError('TEMP_HI_LIM should be decimal')
      #  return False, val


def checkTEMP_KILL(argVal):

    #try:
      #  val = int(argVal,10)
    return True, argVal

    #except:
      #  printError('TEMP_KILL should be decimal')
       # return False, val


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
    
def reg32Dat(dat) :
    
    retDat = dat
    
    if retDat < 0 :
        retDat = 0xffffffff + retDat + 1
        
    return retDat
    


    
####################

if __name__ == "__main__":
    
    """
        Main entry.
    """
    
    InstrSlot.setSlots('PHX_THCTL', 'Seg2')
    findSlots()
    assignReg0, assignInstr = InstrSlot.setInstrument('_Slot62.PHX_THCTL', 'PHX_THCTL', 'Seg0') 
    assignReg, assignInstr = InstrSlot.setInstrument('_Slot62.PHX_THCTL', 'PHX_THCTL', 'Seg2') 
    globals()["Thctl_Reg"]  = assignReg
    globals()["Thctl_Reg0"]  = assignReg0
    globals()["instrThctl"] = assignInstr
    
    if processTHCTL :
        stateInit()
                
    getCommand()
    
    

