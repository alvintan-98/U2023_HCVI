#!/usr/bin/python3
################################################################################
# Including general staff
import sys
import os.path
import string
import re
import platform
#import ctypes
import threading
import time
import sequencer_log_parser
import sequencer_log
import InstrGeneric
from InstrGeneric import TesterBus

################################################################################
# This is supported Python version to check for
PYTHON_VERSION_REQUIRED = 3.0

# Global definitions
PROGNAME = os.path.basename(sys.argv[0])
#PROGVER = "0.1"
PROGTITLE = "Tornado Sequencer Panel" #+ ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../utils")

# Window related globals
#DEFAULT_MIN_H_SIZE = 1024
#DEFAULT_MIN_V_SIZE = 800

DEFAULT_MIN_H_SIZE = 1024
DEFAULT_MIN_V_SIZE = 1024

DISPLAY_ROW_SIZE = 16

# Table control size
TROWS = 16,
TCOLS = 14
################################################################################
# Tk staff
from tkinter import *
import tkinter.messagebox
import tkinter.font
import tkinter.filedialog
import sequencer_log

# CPI Event Parser
#import sequencer_log_parser
#import sequencer_log
#import pin_gui
################################################################################
HELP_INFO_TABLE = dict()
if platform.system().lower() in ('windows', 'cygwin', 'nt'):
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDITOR',  'C:/Windows/notepad.exe',              '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'help.html')),
        'ref':      ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'help.html')),
        '?':        ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'help.html')),
        # Instead of digging registry to find adobe executable, we just run iexplore, it will call PDF viewer as needed
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'sequencer.html'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'sequencer.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'sequencer.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'sequencer.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'sequencer.pdf'))}
#########################################################################################################
#Data Sheet
DATA_SHEET = dict()
if platform.system().lower() in ('windows', 'cygwin', 'nt'):
    DATA_SHEET= {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDITOR',  'C:/Windows/notepad.exe',              '', os.path.join(PROGPATH, 'aliases.txt')),
        'DataSheet':     ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'DataSheet.html')),
        'ref':      ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'DataSheet.html')),
        '?':        ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'DataSheet.html')),
        # Instead of digging registry to find adobe executable, we just run iexplore, it will call PDF viewer as needed
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'MPT_EVAL_FS.html'))}
else:
    DATA_SHEET = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'DataSheet':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'MPT_EVAL_FS.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'MPT_EVAL_FS.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'MPT_EVAL_FS.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'MPT_EVAL_FS.pdf'))}

################################################################################
# Importing base class for dialog
sys.path.append(UTIL_PATH)
import slot_chooser_gui
import InstrSlot

# Delimiters and width data for fine printing the data
ARG_NUM_LEN = 10
FIELD1_LEN = 10
FIELD2_LEN = 30
FIELD3_LEN = 7

segIdRsrc = []


SEG_ORDER_TABLE_READ_DATA_FIELD_SET = [

    12,14,14,15,14,14,14,14,8
]

PARALLEL_VECTOR_MEMORY_READ_DATA_FIELD_SET = [

    2,6,6,10,7,5
]

ACQUIRE_MEMORY_READ_DATA_FIELD_SET = [

    9,12,10,10,19
]

SCAN_VECTOR_MEMORY_READ_DATA_FIELD_SET = [

    10,5,62
]

AUXILLARY_VECTOR_MEMORY_READ_DATA_FIELD_SET = [

    10,19,17
]

IOS_MAP_READ_DATA_FIELD_SET = [

    3,4,15,32
]

DUT_PIN_DIR_READ_DATA_FIELD_SET = [

    10,55
]

SEQ_CTRL_STAT_READ_DATA_FIELD_SET = [

    10,10,10
]


ACQUIRE_INTER_READ_DATA_FIELD_SET = [

    10,10,10
]


RPT_LOOK_UP_READ_DATA_FIELD_SET= [

    10,5,10
]


SEQ_POINTERS_READ_DATA_FIELD_SET = [

    10,10,10,10,10,10
]


FAIL_STAT_READ_DATA_FIELD_SET = [

    10,10
]

MATCH_STAT_READ_DATA_FIELD_SET = [

    10,10,10
]

SERDES_STAT_READ_DATA_FIELD_SET = [

    10,10,10,10
]




#RX - Log
PE_LEVEL_READ_DATA_FIELD_SET = [

    10,1,1,5,12,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10

]
# TRGSRC - Trigger Source
CLOCK_SETUP_DATA_FIELD_LEFT_SHIFT = 0

PE_REF_SETUP_DATA_FIELD_SET = [

    10, 1,1,5,11,10,10,10,10,10,10,10,10,10

]
#10, 7, 7, 7, 7, 7, 7, 7, 7, 10, 10, 10, 15
# TRGMSK - Trigger Mask/Match
STATUS_DATA_FIELD_LEFT_SHIFT = 0

ADC_MEASURE_DATA_FIELD_SET = [

    10,7,10

]

CAL_COEFFICIENTS_DATA_FIELD_SET= [

    10,10,10,10,10,10,10

]

PE_TRAIN_TITLE_LEN = FIELD1_LEN*4 + FIELD2_LEN
CLOCK_SETUP_TITLE_LEN = FIELD1_LEN*5 + FIELD3_LEN*8 + FIELD3_LEN*8
STATUS_TITLE_LEN = FIELD1_LEN*7 + FIELD2_LEN 


TITLE_BGCOLOR = "grey"
TITLE_FGCOLOR = "black"

fnum_str = 'FlagId'
fnum_str_len = len(fnum_str)

enum_str = 'Signal'
enum_str_len = len(enum_str)
################################################################################
global monObject, tkApp, monActive, refreshDone

monObject = None
tkApp = None
monActive = False
refreshDone = False
################################################################################
# Main Application class implementation
class BringUpApp:

    m_tkRoot = None         # Root Window variable

    m_segOrderTableText = None
    m_parallelVecMemText =None
    m_acquireMemText = None        
    m_scanVecMemText = None    
    m_auxVecMemText = None    
    m_iosMapText = None    
    m_dutPinDirText = None
    m_dutseqCtrlStatText = None
    m_dutacquireInterText = None
    m_rptltabelText =None    
    m_dutseqPointersText = None
    m_dutfailStatText = None
    m_dutmatchStatext = None
    m_dutserdesStatText = None
        


    


    #m_RWptrText  = None
    
    m_mode = None

    m_cmdEntry = None       # variable for command entry

    m_statBar = None        # Status bar

    m_commandStack = dict()     # Command stack for up/down arrows
    m_currCmd = -1              # Current command in stack pointer

    m_loopObject = None

    def __init__(self):
        '''
            Main constructor for CpiDialog object
        '''

        # Disabling console output
        sequencer_log_parser.GUImode = True
        sequencer_log_parser.sequencer_log.GUImode = True
        self.m_tkRoot = Tk()
        assert(self.m_tkRoot is not None)

        # Setting title to main window
        self.m_tkRoot.title(PROGTITLE)

        # Setting minimal allowable size for main window
       # self.m_tkRoot.minsize(width = DEFAULT_MIN_H_SIZE, height = DEFAULT_MIN_H_SIZE)
        #self.m_tkRoot.resizable(0,0)
    #self.m_tkRoot.resizable(width=FALSE,height=FALSE)

        # Drawing controls
        self.__CreateControls__()

        #self.slotChoose()


        #self.RefreshCommand()
        self.SetSlot(True)

    #self.ResetCommand()
        #self.Reset(True)

        


        # Entering main loop
        self.m_tkRoot.mainloop()
    
    
    # __init__()
    #===============================================================================
    def slotChoose(self, initial):

        #InstrSlot.setSlots('THCTL', 'Seg0')
        #InstrSlot.setSlots('PHX_THCTL', 'Seg0')

        InstrSlot.setCpinSlots()
        InstrSlot.setVtmcSlots()
    
        d = slot_chooser_gui.SlotChooser(self.m_tkRoot,
                                         sequencer_log.findSlots(),
                                         250, 150)

        if len(d.m_selSlot) == 0:
            if initial == True:
                tkinter.messagebox.showerror('Slot selection Error', "Slot.Instrument is not selected.")
                sys.exit(1)
            else:
                return -1
            
        str = PROGTITLE + " - " + d.m_selSlot
        self.m_tkRoot.title(str)
        instr_name = d.m_selSlot.split('.')
    # *******************************************************************
    # This code is to retrieve the MPT Eval board resources for Segment 1
        #curSlot           = TesterBus.Resource(instr_name[1]) # get slot
        #slt               = curSlot.getInstrument()         # get instrument
        #segBus            = slt.getRegisterBus('Seg1')      # get segment
        #segBusRsrcs       = segBus.getBusResourceGroup()    # get resources for that bus/segment
        #segIdRsrc         = segBusRsrcs.listResourceItems() # list them into the dictionary
    #print ("The resources for MPT Eval Board Seg 1 are ", segIdRsrc)
    # *******************************************************************

        #assignReg, assignInstr = InstrSlot.setInstrument(d.m_selSlot, instr_name[1], 'Seg1')
        #assignRes(instrName, slotName, slotNum (integer), segName, rsrcName)
        instrName = instr_name[1]
        slotName = instr_name[0]
        slotNum = int(slotName.strip("_Slot"))
        print("instrName:", instrName)
        print("slotName:", slotName)
        print("slotNum:", slotNum)
    


        #print ("slotNum is ", slotNum)
        #print ("segIdRsrc[0] is ", segIdRsrc[0])
        sequencer_log.Mpt_Reg = sequencer_log.assignRes(instrName, slotName, slotNum, 'Seg1', 0)
        #sequencer_log.Mpt_Reg = sequencer_log.assignRes(slotNum,slotName)
        #sequencer_log.Thctl_Reg  = assignReg
        #sequencer_log.Mpt_Reg = assignReg
        #sequencer_log.instrThctl = assignInstr

        # DDS initialization
        #sequencer_log.hdwSoft_reset()
    
        #PE initialization
        #sequencer_log.PE_central_reg()
    
    
        #Setting cal coefficient c1 tp 0x1 as deafualt value
        #sequencer_log.default_c1()

        return InstrSlot.slotNameId[instr_name[0]]

    #===========================================================================
    def PrintTabData(self, wref, data, data_field_set, has_num = False):
        '''
        '''

        datakeys = list(data.keys())
        datakeys.sort()

        for d in datakeys:

            strout = ''

            lmost = ''
            lstart = 0
            if has_num:
                num = data[d][0]
                if type(num) is int:
                    num = str(num)
                lmost = str.center(num, ARG_NUM_LEN, ' ')
                lstart = 1
            else:
                lmost = str.center(data[d][0], ARG_NUM_LEN, ' ')
                lstart = 1

            strout = lmost

            vlen = len(data[d])
            pnum = 1
            for i in range(lstart, vlen):
                t = data[d][i]
                if type(t) is not str:
                    t = str(t)
        
                curr_item = str.center(t, data_field_set[pnum], ' ')
        
                strout = strout + curr_item             
                pnum = pnum + 1


            self.AppendToScreen(strout + '\n', wref, None)

    # PrintTabData()
    #===========================================================================
    def PrintInfoAliasData(self, wref, data, field_set, has_num = False):
        '''
        '''

        for d in data:
            alias = d[0]
            desc = d[1]
            values = d[2]

            strout = ''
            strout =  strout + str.ljust(alias, field_set[1], ' ')

            if re.match('^\d+\s+', desc):
                num, desc = re.split('\s+', desc, 1)

            strout =  strout + str.ljust(desc, field_set[2], ' ')



            set_ind = 3
            for v in values:
                if type(v) is not str:
                    v = str(v)

                strout = strout + str.rjust(v, field_set[set_ind], ' ')
                set_ind = set_ind + 1

            strout = strout + '\n'

            self.AppendToScreen(strout, wref, None)

    # PrintInfoAliasData()
    
    #============================================================================================================== 
      
    def UpdateSegOrderTableScreen(self):
       
        # Taking the screen to write-able mode
        self.m_segOrderTableText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_segOrderTableText)

    
        self.PrintInfoTitleLine('        Segment Order Table    ',30 , 'title1', self.m_segOrderTableText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_segOrderTableText, FALSE)

        capture_title = str.center('AddrStart', 8, ' ')
        capture_title = capture_title + str.center('AddrEnd', 14, ' ')
        capture_title = capture_title + str.center('Type', 14, ' ')
        capture_title = capture_title + str.center('VecStart Offset  ', 14, ' ')
        capture_title = capture_title + str.center('VecEnd Offset', 14, ' ')
        capture_title = capture_title + str.center('JTO', 14, ' ')
        capture_title = capture_title + str.center('Attr', 14, ' ')
        capture_title = capture_title + str.center('Rpt', 14, ' ')
        capture_title = capture_title + str.center('End', 8, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_segOrderTableText, FALSE)

        seg_order_read_mem_dict = sequencer_log_parser.sequencer_log.seg_order_read_mem_dict
        self.PrintTabData(self.m_segOrderTableText, seg_order_read_mem_dict, SEG_ORDER_TABLE_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_segOrderTableText, None)

        self.m_segOrderTableText.config(state = DISABLED)

    # UpdateSegOrderTableScreen()

    #=====================================================================================================================    
    def UpdateParallelVecMemScreen(self):
       
        # Taking the screen to write-able mode
        self.m_parallelVecMemText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_parallelVecMemText)

    
        self.PrintInfoTitleLine('           Parallel Vector Memory    ',30 , 'title1', self.m_parallelVecMemText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_parallelVecMemText, FALSE)

        capture_title = str.center('Addr', 8, ' ')
        capture_title = capture_title + str.center('Opcode', 8, ' ')
        capture_title = capture_title + str.center('Operand', 8, ' ')
        capture_title = capture_title + str.center('IOS', 7, ' ')
        capture_title = capture_title + str.center('DC/FC', 8, ' ')
        capture_title = capture_title + str.center('Pin Data[71:0]', 14, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_parallelVecMemText, FALSE)

        parallel_vec_read_mem_dict = sequencer_log_parser.sequencer_log.parallel_vec_read_mem_dict
        self.PrintTabData(self.m_parallelVecMemText, parallel_vec_read_mem_dict, PARALLEL_VECTOR_MEMORY_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_parallelVecMemText, None)

        self.m_parallelVecMemText.config(state = DISABLED)

    #UpdateParallelVecMemScreen()


    #=====================================================================================================================    
    def UpdateAcquireMemScreen(self):
       
        # Taking the screen to write-able mode
        self.m_acquireMemText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_acquireMemText)

    
        self.PrintInfoTitleLine('     Acquire Memory',30 , 'title1', self.m_acquireMemText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_acquireMemText, FALSE)

        capture_title = str.center('Addr',8, ' ')
        capture_title = capture_title + str.center('Vec Addr', 14, ' ')
        capture_title = capture_title + str.center('Cycle Cnt',14, ' ')
        capture_title = capture_title + str.center('Data/Fail',7, ' ')
        capture_title = capture_title + str.center('',1, ' ')
        capture_title = capture_title + str.center('Pin Data[71:0]', 13, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_acquireMemText, FALSE)

        acq_read_mem_dict = sequencer_log_parser.sequencer_log.acq_read_mem_dict
        self.PrintTabData(self.m_acquireMemText, acq_read_mem_dict, ACQUIRE_MEMORY_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_acquireMemText, None)

        self.m_acquireMemText.config(state = DISABLED)

    #UpdateAcquireMemScreen()

    #=====================================================================================================================    
    def UpdateScanVecMemScreen(self):
       
        # Taking the screen to write-able mode
        self.m_scanVecMemText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_scanVecMemText)

    
        self.PrintInfoTitleLine('   Scan Vector Memory',40 , 'title1', self.m_scanVecMemText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_scanVecMemText, FALSE)

        capture_title = str.center('Addr', 8, ' ')
        capture_title = capture_title + str.center('Scan Bus#', 8, ' ')
        capture_title = capture_title + str.center('    ', 8, ' ')
        capture_title = capture_title + str.center('   ', 8, ' ')
        capture_title = capture_title + str.center('   ', 5, ' ')
        capture_title = capture_title + str.center('Pin Data[71:0]', 13, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')


        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_scanVecMemText, FALSE)

        scan_vec_read_mem_dict = sequencer_log_parser.sequencer_log.scan_vec_read_mem_dict
        self.PrintTabData(self.m_scanVecMemText, scan_vec_read_mem_dict, SCAN_VECTOR_MEMORY_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_scanVecMemText, None)

        self.m_scanVecMemText.config(state = DISABLED)

    #UpdateScanVecMemScreen()

    #=====================================================================================================================    
    def UpdateAuxVecMemScreen(self):
       
        # Taking the screen to write-able mode
        self.m_auxVecMemText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_auxVecMemText)

    
        self.PrintInfoTitleLine('   Auxilary Vector Memory',30 , 'title1', self.m_auxVecMemText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_auxVecMemText, FALSE)

        capture_title = str.center('Addr', 8, ' ')
        capture_title = capture_title + str.center('         ', 8, ' ')
        capture_title = capture_title + str.center('Drv En[13:0]', 8, ' ')
        #capture_title = capture_title + str.center('        ', 8, ' ')
        capture_title = capture_title + str.center('        ', 2, ' ')
        capture_title = capture_title + str.center('Pin Data[71:0]', 13, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_auxVecMemText, FALSE)

        aux_vec_read_mem_dict = sequencer_log_parser.sequencer_log.aux_vec_read_mem_dict
        self.PrintTabData(self.m_auxVecMemText, aux_vec_read_mem_dict, AUXILLARY_VECTOR_MEMORY_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_auxVecMemText, None)

        self.m_auxVecMemText.config(state = DISABLED)

    #UpdateAuxVecMemScreen()

    #=====================================================================================================================    
    def UpdateIosMapScreen(self):
       
        # Taking the screen to write-able mode
        self.m_iosMapText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_iosMapText)

    
        self.PrintInfoTitleLine('   IOS MAP ',40 , 'title1', self.m_iosMapText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_iosMapText, FALSE)

        capture_title = str.center('Addr', 8, ' ')
        capture_title = capture_title + str.center('KAP', 8, ' ')
        capture_title = capture_title + str.center(' ', 3, ' ')
        capture_title = capture_title + str.center('Drv En[13:0]',8 , ' ')
        capture_title = capture_title + str.center('       ',2 , ' ')
        capture_title = capture_title + str.center('Msk Data[71:0]', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_iosMapText, FALSE)

        ios_map_read_mem_dict = sequencer_log_parser.sequencer_log.ios_map_read_mem_dict
        self.PrintTabData(self.m_iosMapText, ios_map_read_mem_dict, IOS_MAP_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_iosMapText, None)

        self.m_iosMapText.config(state = DISABLED)

    #UpdateIosMapScreen()

    #=====================================================================================================================    
    def UpdateDutPinDirScreen(self):
       
        # Taking the screen to write-able mode
        self.m_dutPinDirText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_dutPinDirText)

    
        self.PrintInfoTitleLine('   DUT Pin Direction ',40 , 'title1', self.m_dutPinDirText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_dutPinDirText, FALSE)

        capture_title = str.center('Pin Type', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Pin Dir[71:0]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_dutPinDirText, FALSE)

        dut_pin_dir_read_mem_dict = sequencer_log_parser.sequencer_log.dut_pin_dir_read_mem_dict
        self.PrintTabData(self.m_dutPinDirText, dut_pin_dir_read_mem_dict, DUT_PIN_DIR_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_dutPinDirText, None)

        self.m_dutPinDirText.config(state = DISABLED)

    #UpdateDutPinDirScreen()

    #=====================================================================================================================    
    def UpdateSeqCtrlStatScreen(self):
       
        # Taking the screen to write-able mode
        self.m_seqCtrlStatText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_seqCtrlStatText)

    
        self.PrintInfoTitleLine('  Seq Control & Status ',40 , 'title1', self.m_seqCtrlStatText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_seqCtrlStatText, FALSE)

        #capture_title = str.center('Pin Type', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('Pin Dir[71:0]', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_seqCtrlStatText, FALSE)

        seq_ctrl_stat_read_mem_dict = sequencer_log_parser.sequencer_log.seq_ctrl_stat_read_mem_dict
        self.PrintTabData(self.m_seqCtrlStatText, seq_ctrl_stat_read_mem_dict, SEQ_CTRL_STAT_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_seqCtrlStatText, None)

        self.m_seqCtrlStatText.config(state = DISABLED)

    #UpdateSeqCtrlStatScreen()

    #=====================================================================================================================    
    def UpdateAcquireInterScreen(self):
       
        # Taking the screen to write-able mode
        self.m_acquireInterText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_acquireInterText)

    
        self.PrintInfoTitleLine('  Acquire Interface ',40 , 'title1', self.m_acquireInterText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_acquireInterText, FALSE)

        #capture_title = str.center('Pin Type', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('Pin Dir[71:0]', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_acquireInterText, FALSE)

        acq_inter_read_mem_dict = sequencer_log_parser.sequencer_log.acq_inter_read_mem_dict
        self.PrintTabData(self.m_acquireInterText, acq_inter_read_mem_dict, ACQUIRE_INTER_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_acquireInterText, None)

        self.m_acquireInterText.config(state = DISABLED)

    #UpdateAcquireInterScreen()

    #=====================================================================================================================
    def UpdateRPTLookUpTabel(self):
       
        # Taking the screen to write-able mode
        self.m_rptltabelText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_rptltabelText)

    
        self.PrintInfoTitleLine(' RPT LOOK UP TABEL ',40 , 'title1', self.m_rptltabelText)
        
        capture_title = str.center('Addr', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('       ', FIELD1_LEN, ' ')       
        capture_title = capture_title + str.center('Value   ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('             ', FIELD1_LEN, ' ')
    
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_rptltabelText, FALSE)

        rpt_look_up_read_mem_dict = sequencer_log_parser.sequencer_log.rpt_look_up_read_mem_dict
        self.PrintTabData(self.m_rptltabelText, rpt_look_up_read_mem_dict, RPT_LOOK_UP_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_rptltabelText, None)

        self.m_rptltabelText.config(state = DISABLED)



    #UpdateRPTLookUpTabel()
    #=====================================================================================================================    
    def UpdateSeqPointersScreen(self):
       
        # Taking the screen to write-able mode
        self.m_seqPointersText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_seqPointersText)

    
        self.PrintInfoTitleLine('  Sequencer Pointers ',40 , 'title1', self.m_seqPointersText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_seqPointersText, FALSE)

        capture_title = str.center('Ptr Type', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('    ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Addr', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('len', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('En', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Cache Stat', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_seqPointersText, FALSE)

        seq_pointers_read_mem_dict = sequencer_log_parser.sequencer_log.seq_pointers_read_mem_dict
        self.PrintTabData(self.m_seqPointersText, seq_pointers_read_mem_dict, SEQ_POINTERS_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_seqPointersText, None)

        self.m_seqPointersText.config(state = DISABLED)

    #UpdateSeqPointersScreen()

    #=====================================================================================================================    
    def UpdateFailStatScreen(self):
       
        # Taking the screen to write-able mode
        self.m_failStatText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_failStatText)

    
        self.PrintInfoTitleLine('  Fail Status ',40 , 'title1', self.m_failStatText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_failStatText, FALSE)

        #capture_title = str.center('Match Ptr', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('Status', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('Offset', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('len', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('En ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('Cache Stat', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_failStatText, FALSE)

        fail_stat_read_mem_dict = sequencer_log_parser.sequencer_log.fail_stat_read_mem_dict
        self.PrintTabData(self.m_failStatText, fail_stat_read_mem_dict, FAIL_STAT_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_failStatText, None)

        self.m_failStatText.config(state = DISABLED)

    #UpdateFailStatScreen()

    
    #=====================================================================================================================    
    def UpdateMatchStatScreen(self):
       
        # Taking the screen to write-able mode
        self.m_matchStatText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_matchStatText)

    
        self.PrintInfoTitleLine('  Match Status ',40 , 'title1', self.m_matchStatText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_matchStatText, FALSE)

        capture_title = str.center('Match Ptr', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Status', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Offset', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('len', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('En ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('Cache Stat', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_matchStatText, FALSE)

        match_stat_read_mem_dict = sequencer_log_parser.sequencer_log.match_stat_read_mem_dict
        self.PrintTabData(self.m_matchStatText, match_stat_read_mem_dict, MATCH_STAT_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_matchStatText, None)

        self.m_matchStatText.config(state = DISABLED)

    #UpdateMatchStatScreen()

    #=====================================================================================================================    
    def UpdateSerdesStatScreen(self):
       
        # Taking the screen to write-able mode
        self.m_serdesStatText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_serdesStatText)

    
        self.PrintInfoTitleLine('  SERDES Status ',40 , 'title1', self.m_serdesStatText)
        #capture_title = str.center('Level', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_serdesStatText, FALSE)

        capture_title = str.center('    ', 7, ' ')
        capture_title = capture_title + str.center('MPAT', 14, ' ')
        capture_title = capture_title + str.center('    ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('XPAT', 8, ' ')
        #capture_title = capture_title + str.center('En ', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('Cache Stat', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_serdesStatText, FALSE)

        serdes_stat_read_mem_dict = sequencer_log_parser.sequencer_log.serdes_stat_read_mem_dict
        self.PrintTabData(self.m_serdesStatText, serdes_stat_read_mem_dict, SERDES_STAT_READ_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_serdesStatText, None)

        self.m_serdesStatText.config(state = DISABLED)

    #UpdateSerdesStatScreen()


        
    #===========================================================================
    def PrintInfoTitleLine(self, text, textlen, tag, wref, center = True):
        '''
        '''

        #curr_font = tkFont.Font(family = 'currier', weight = 'bold')
        str_out = ''
        if center == True:
            str_out = str.center(text, textlen, ' ')
        else:
            str_out = text

        self.AppendToScreen(str_out + '\n', wref, tag)
        wref.tag_config(tag, background = TITLE_BGCOLOR, foreground = TITLE_FGCOLOR)

    # PrintInfoTitleLine()

    #===========================================================================
    def AppendToScreen(self, text, wref, tag = None):
        '''
        '''

        if tag is None:
            wref.insert(END, text)
        else:
            wref.insert(END, text, tag)

    # AppendToScreen()

    #===========================================================================
    def SetStatus(self, line = '', is_error = False):
        '''
            Set value to status string, if is_error is True, then print in red
        '''

        # Common messages are shown in black, error messages are shown in red
        fgcolor = 'black'
        if is_error == True:
            fgcolor = 'red'

        # Setting text color to label control
        self.m_statBar.configure(fg = fgcolor)

        # Setting text for label control
        self.m_statBar['text'] = line

    # SetStatus()
    #===========================================================================
    def SetCommand(self, text = ''):
        '''
            Set value to command entry control
        '''

        if text == '':
            self.CleanCommand()
            return

        self.m_cmdEntry.delete(0, END)
        self.m_cmdEntry.insert(0, text)

    # SetCommand()
    #===========================================================================
    def CleanScreen(self, wref):
        '''
        '''

        wref.delete(1.0, END)


    # CleanScreen()
    #===========================================================================
    def CleanCommand(self):
        '''
        '''

        self.m_cmdEntry.delete(0, END)

    # CleanCommand()
    #===========================================================================
    def AddCommandToStack(self, cmd):
        '''
        '''

        curr_pos  = len(list(self.m_commandStack.keys()))
        self.m_commandStack[curr_pos] = cmd

    # AddCommandToStack()
    #===========================================================================
    def RefreshCommand(self):
        '''
        '''

        sequencer_log_parser.sequencer_log.refresh()
        self.RefreshData(True)
    #RefreshCommand()
    #===========================================================================
    def RefreshData(self, full = False):
        '''
        '''
        #sequencer_log_parser.sequencer_log.refresh()
    
        self.UpdateSegOrderTableScreen()
        self.UpdateParallelVecMemScreen()
        self.UpdateAcquireMemScreen()
        self.UpdateScanVecMemScreen()
        self.UpdateAuxVecMemScreen()
        self.UpdateIosMapScreen()
        self.UpdateDutPinDirScreen()
        self.UpdateSeqCtrlStatScreen()
        self.UpdateAcquireInterScreen()
        self.UpdateRPTLookUpTabel()
        self.UpdateSeqPointersScreen()
        self.UpdateFailStatScreen()
        self.UpdateMatchStatScreen()
        self.UpdateSerdesStatScreen()

    

    # RefreshData()
    #===========================================================================
    def SetSlot(self, initial=False):
        '''
        '''
        slot = self.slotChoose(initial)
        if slot == -1:
            return

        init_status = sequencer_log_parser.sequencer_log.setSlot(slot)
        if init_status == True:
            self.SetStatus('Ready', False)

        self.RefreshCommand()

    # SetSlot()
    #===========================================================================
    def ProcessCommand(self, cmd, add_to_stack = True):
        '''
        '''

        if cmd == '':
            return

        full_refresh = True

        status = sequencer_log_parser.parse(cmd)
        if status == False:
            err_line = sequencer_log_parser.getLastError()
            self.SetStatus(err_line, True)
            return False
        else:
            if add_to_stack:
                self.AddCommandToStack(cmd)
                self.SetStatus('Command OK', False)

            self.RefreshData(full_refresh)

    # ProcessCommand()
    #===========================================================================
    def LoadFile(self, initial=False):
        '''
        '''
        file_name = tkinter.filedialog.askopenfile(mode='r')

        while 1:
            line = file_name.readline()
            if not line:
                break
            self.ProcessCommand(line) 
   

    # LoadFile()
    #===========================================================================
    def CallExternalBrowser(self, cmd):
        '''
            Call external browser, on given file
        '''

        if (cmd in HELP_INFO_TABLE) == False:
            tkinter.messagebox.showerror('Data Error', "No info is associated with command " + cmd)
            return False

        browser = HELP_INFO_TABLE[cmd][1]
        env_var = HELP_INFO_TABLE[cmd][0]
        if env_var in os.environ:
            browser = os.environ[env_var]

        args = HELP_INFO_TABLE[cmd][2]
        doc =  HELP_INFO_TABLE[cmd][3]

        if not os.path.exists(doc):
            tkinter.messagebox.showerror('Data Error', "File " + doc + " does not exist.")
            return False

        cmd_str = "%(b)s %(a)s %(d)s" % {'b':browser, 'a':args, 'd':doc}


        try:
            #pid = os.spawnlp(os.P_NOWAIT, browser, args, doc)
            pid = subprocess.Popen([cmd_str], shell = True).pid
        except OSError as e:
            tkinter.messagebox.showerror('OS Error', "Executing command:\n" + cmd_str + "\n" + str(e))
            return False

        return True

    # CallExternalBrowser

    #===========================================================================
    def CallExternalBrowserDataSheet(self, cmd):
        '''
            Call external browser, on given file
        '''

        if (cmd in DATA_SHEET) == False:
            tkinter.messagebox.showerror('Data Error', "No info is associated with command " + cmd)
            return False

        browser = DATA_SHEET[cmd][1]
        env_var = DATA_SHEET[cmd][0]
        if env_var in os.environ:
            browser = os.environ[env_var]

        args = DATA_SHEET[cmd][2]
        doc =  DATA_SHEET[cmd][3]

        if not os.path.exists(doc):
            tkinter.messagebox.showerror('Data Error', "File " + doc + " does not exist.")
            return False

        cmd_str = "%(b)s %(a)s %(d)s" % {'b':browser, 'a':args, 'd':doc}


        try:
            #pid = os.spawnlp(os.P_NOWAIT, browser, args, doc)
            pid = subprocess.Popen([cmd_str], shell = True).pid
        except OSError as e:
            tkinter.messagebox.showerror('OS Error', "Executing command:\n" + cmd_str + "\n" + str(e))
            return False

        return True

    # CallExternalBrowserDataSheet

    #===========================================================================



    #===========================================================================
    def RunCommand(self):
        '''
        '''

        self.ProcessCommand(self.GetCommand())


    # RunCommand()
    #===========================================================================
    def EnterCommand(self, ev):
        '''
            Handler for <ENTER> key pressed event
        '''

        self.ProcessCommand(self.GetCommand())
        self.CleanCommand()

    # EnterCommand()
    #===========================================================================
    def UpArrow(self, ev):
        '''
            Handler for Up Arrow key pressed event
        '''

        cmd_cnt = len(list(self.m_commandStack.keys()))
        if cmd_cnt == 0:
            return

        if self.m_currCmd == -1:
            self.m_currCmd = cmd_cnt

        if self.m_currCmd == 0:
            return

        self.m_currCmd = 1

        cmd_str = self.m_commandStack[self.m_currCmd]

        self.SetCommand(cmd_str)


    # UpArrow()
    #===========================================================================
    def DownArrow(self, ev):
        '''
            Handler for Down Arrow key pressed event
        '''

        cmd_cnt = len(list(self.m_commandStack.keys()))
        if cmd_cnt == 0:
            return

        cmd_cnt -= 1

        if self.m_currCmd == -1:
            return

        if self.m_currCmd == cmd_cnt:
            self.CleanCommand()
            return

        self.m_currCmd += 1

        cmd_str = self.m_commandStack[self.m_currCmd]

        self.SetCommand(cmd_str)


    # DownArrow()
    #===========================================================================
    def HelpCommand(self):
        '''
        '''

        self.CallExternalBrowser('help');

    # HelpCommand()
    #===========================================================================
    def GetCommand(self):
        '''
        '''

        return self.m_cmdEntry.get().lstrip(' ').rstrip(' ')

    # GetCommand()
    #===========================================================================
    def ExitCommand(self):
        '''
        '''

        self.m_tkRoot.destroy()
    

    # ExitCommand()
    #===========================================================================
    
    def ddsCommand(self):
        '''
        '''

        sequencer_log.hdwSoft_reset()

    

    #===========================================================================
    def sbusCommand(self):
        '''
        '''

        sequencer_log.sbus_ctl()

    

    #===========================================================================

    def peclkfullCommand(self):
        '''
        '''
        sequencer_log.pe_clk_div_full()

   #===========================================================================

    def peclkhalfCommand(self):
        '''
        '''

        sequencer_log.pe_clk_div_half()
     

    #===========================================================================


    '''
    #===========================================================================
    def DataSheetCommand(self):
        
        

        self.CallExternalBrowserDataSheet('DataSheet');


    # DataSheetCommand()
    #===========================================================================

    #===========================================================================
    def PinSelectCommand(self):
        
        
    
        d = pin_gui.PinSelect(self.m_tkRoot,250,150)

        sequencer_log.setpin_gui()
        self.RefreshData(True)
    #self.UpdateSelectSignalsScreen()
    '''
    #===========================================================================




    def __CreateControls__(self):
        '''
        '''

        # Getting top level window for grid operations
        top = self.m_tkRoot.winfo_toplevel()
        #top.rowconfigure(0, weight=1)
        #top.columnconfigure(0, weight=1)
        #top.columnconfigure(3, weight=1)
    
        top.rowconfigure(0, weight=1)
        top.rowconfigure(3, weight=1)
        top.columnconfigure(0, weight=1)
        top.columnconfigure(3, weight=1)


        #Initializing grid
        #self.m_tkRoot.grid()
        #self.m_tkRoot.rowconfigure(0, weight=1)
        #self.m_tkRoot.columnconfigure(0, weight=1)
        #self.m_tkRoot.columnconfigure(3, weight=1)
        
        self.m_tkRoot.grid()
        self.m_tkRoot.rowconfigure(0, weight=1)
        self.m_tkRoot.rowconfigure(3, weight=1)
        self.m_tkRoot.columnconfigure(0, weight=1)
        self.m_tkRoot.columnconfigure(3, weight=1)

        # Segment Order Table
        self.m_segOrderTableText= Text(self.m_tkRoot, bg = "white",  height = 6, width = 50)
        self.m_segOrderTableText.grid(row = 0 ,column = 0, rowspan=3, columnspan=2,sticky =N+W+E+S)
        #self.m_segOrderTableText.config(state = DISABLED)
    
        seg_vscroll = Scrollbar(self.m_tkRoot, command = self.m_segOrderTableText.yview, orient = VERTICAL)
        seg_vscroll.grid(row = 0, column = 1, sticky = N+S)
        self.m_segOrderTableText.configure(yscrollcommand = seg_vscroll.set, state = DISABLED, wrap = NONE)

        seg_hscroll = Scrollbar(self.m_tkRoot, command = self.m_segOrderTableText.xview, orient = HORIZONTAL)
        seg_hscroll.grid(row = 3, column = 0, sticky = W+E)
        self.m_segOrderTableText.configure(xscrollcommand = seg_hscroll.set, state = DISABLED, wrap = NONE)


        self.m_segOrderTableText.config(state = DISABLED)    


        # Separator
        #Label(self.m_tkRoot, width = 1, text = '').grid(row = 3, column = 0, columnspan = 2)
    
        # PRALLEL VECTOR MEMORY
        self.m_parallelVecMemText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 50)
        self.m_parallelVecMemText.grid(row = 4 ,column = 0, rowspan=3, columnspan=2,sticky =N+W+E+S)
        #self.m_parallelVecMemText.config(state = DISABLED)
    
        vec_vscroll = Scrollbar(self.m_tkRoot, command = self.m_parallelVecMemText.yview, orient = VERTICAL)
        vec_vscroll.grid(row = 4, column = 1, rowspan=3, sticky = N+S)
        self.m_parallelVecMemText.configure(yscrollcommand = vec_vscroll.set, state = DISABLED, wrap=NONE)

        seg_hscroll = Scrollbar(self.m_tkRoot, command = self.m_parallelVecMemText.xview, orient = HORIZONTAL)
        seg_hscroll.grid(row = 7, column = 0, sticky = W+E)
        self.m_parallelVecMemText.configure(xscrollcommand = seg_hscroll.set, state = DISABLED, wrap = NONE)

        self.m_parallelVecMemText.config(state = DISABLED)    
 
        # Separator
        #Label(self.m_tkRoot, width = 1, text = '').grid(row = 7, column = 0, columnspan = 2)

        # Acquire memory
        self.m_acquireMemText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 50)
        self.m_acquireMemText.grid(row = 8,column = 0, rowspan=3, columnspan=2,sticky =N+W+E+S)
        #self.m_acquireMemText.config(state = DISABLED)

        acq_vscroll = Scrollbar(self.m_tkRoot, command = self.m_acquireMemText.yview, orient = VERTICAL)
        acq_vscroll.grid(row = 8, column = 1, rowspan=3, sticky = N+S)
        self.m_acquireMemText.configure(yscrollcommand = acq_vscroll.set, state = DISABLED, wrap = NONE)

        seg_hscroll = Scrollbar(self.m_tkRoot, command = self.m_acquireMemText.xview, orient = HORIZONTAL)
        seg_hscroll.grid(row = 11, column = 0, sticky = W+E)
        self.m_acquireMemText.configure(xscrollcommand = seg_hscroll.set, state = DISABLED, wrap = NONE)
    
        self.m_acquireMemText.config(state = DISABLED)    

        # Separator
        #Label(self.m_tkRoot, width = 1, text = '').grid(row = 11, column = 0, columnspan = 2)

        # Scan vector memory
        self.m_scanVecMemText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 50)
        self.m_scanVecMemText.grid(row = 12 ,column = 0, rowspan=3, columnspan=2,sticky =N+W+E+S)
        #self.m_scanVecMemText.config(state = DISABLED)
        sca_vscroll = Scrollbar(self.m_tkRoot, command = self.m_scanVecMemText.yview, orient = VERTICAL)
        sca_vscroll.grid(row = 12, column = 1, rowspan=3, sticky = N+S)
        self.m_scanVecMemText.configure(yscrollcommand = sca_vscroll.set, state = DISABLED, wrap = NONE)

        seg_hscroll = Scrollbar(self.m_tkRoot, command = self.m_scanVecMemText.xview, orient = HORIZONTAL)
        seg_hscroll.grid(row = 15, column = 0, sticky = W+E)
        self.m_scanVecMemText.configure(xscrollcommand = seg_hscroll.set, state = DISABLED, wrap = NONE)
    

        self.m_scanVecMemText.config(state = DISABLED)


        # Separator
        #Label(self.m_tkRoot, width = 1, text = '').grid(row = 15, column = 0, columnspan = 2)

        # Auxillary Vector memory
        self.m_auxVecMemText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 50)
        self.m_auxVecMemText.grid(row = 16 ,column = 0, rowspan=2, columnspan=2,sticky =N+W+E+S)
        #self.m_auxVecMemText.config(state = DISABLED)

        aux_vscroll = Scrollbar(self.m_tkRoot, command = self.m_auxVecMemText.yview, orient = VERTICAL)
        aux_vscroll.grid(row = 16, column = 1, rowspan=2, sticky = N+S)
        self.m_auxVecMemText.configure(yscrollcommand = aux_vscroll.set, state = DISABLED, wrap = NONE)

        seg_hscroll = Scrollbar(self.m_tkRoot, command = self.m_auxVecMemText.xview, orient = HORIZONTAL)
        seg_hscroll.grid(row = 18, column = 0, sticky = W+E)
        self.m_auxVecMemText.configure(xscrollcommand = seg_hscroll.set, state = DISABLED, wrap = NONE)

        self.m_auxVecMemText.config(state = DISABLED)
    

        # Separator
        #Label(self.m_tkRoot, width = 1, text = '').grid(row = 18, column = 0, columnspan = 2)

        # IOS MAP
        self.m_iosMapText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 50)
        self.m_iosMapText.grid(row = 19 ,column = 0, rowspan=2, columnspan=2,sticky =N+W+E+S)
        #self.m_iosMapText.config(state = DISABLED)

        ios_vscroll = Scrollbar(self.m_tkRoot, command = self.m_iosMapText.yview, orient = VERTICAL)
        ios_vscroll.grid(row = 19, column = 1, rowspan=2, sticky = N+S)
        self.m_iosMapText.configure(yscrollcommand = ios_vscroll.set, state = DISABLED, wrap = NONE)

        seg_hscroll = Scrollbar(self.m_tkRoot, command = self.m_iosMapText.xview, orient = HORIZONTAL)
        seg_hscroll.grid(row = 21, column = 0, sticky = W+E)
        self.m_iosMapText.configure(xscrollcommand = seg_hscroll.set, state = DISABLED, wrap = NONE)


        self.m_iosMapText.config(state = DISABLED)


        # Separator
        Label(self.m_tkRoot, width = 1, text = '').grid(row = 23, column = 0, columnspan = 2)


        # Dut Pin Direction
        self.m_dutPinDirText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 50)
        self.m_dutPinDirText.grid(row = 24 ,column = 0, rowspan=3, columnspan=2,sticky =N+W+E+S)
        self.m_dutPinDirText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = '').grid(row = 27, column = 0, columnspan = 2)

        # Separator
        Label(self.m_tkRoot, width = 1, text = '').grid(row = 0, column = 2, rowspan=19)


        # SEQ CONTROL & STATUA
        self.m_seqCtrlStatText = Text(self.m_tkRoot, bg = "white",  height = 10, width = 40)
        self.m_seqCtrlStatText.grid(row = 0 ,column = 3, rowspan=9, columnspan=3,sticky =N+W+E+S)

        seq_vscroll = Scrollbar(self.m_tkRoot, command = self.m_seqCtrlStatText.yview, orient = VERTICAL)
        seq_vscroll.grid(row = 0, column = 6, rowspan=9, sticky = N+S)
        self.m_seqCtrlStatText.configure(yscrollcommand = seq_vscroll.set, state = DISABLED, wrap = NONE)

        self.m_seqCtrlStatText.config(state = DISABLED)

    

        # ACQUIRE INTERFACE
        self.m_acquireInterText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 40)
        self.m_acquireInterText.grid(row = 10 ,column = 3, rowspan=10, columnspan=3,sticky =N+W+E+S)
        self.m_acquireInterText.config(state = DISABLED)

        # RPT Loopup tabel
        self.m_rptltabelText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 40)
        self.m_rptltabelText.grid(row = 24 ,column = 3, rowspan=3, columnspan=2,sticky =N+W+E+S)

        rpt_vscroll = Scrollbar(self.m_tkRoot, command = self.m_rptltabelText.yview, orient = VERTICAL)
        rpt_vscroll.grid(row = 24, column = 5, rowspan=3, sticky = N+S)
        self.m_rptltabelText.configure(yscrollcommand = rpt_vscroll.set, state = DISABLED, wrap = NONE)

        self.m_rptltabelText.config(state = DISABLED)
    
    

        # Separator
        Label(self.m_tkRoot, width = 1, text = '').grid(row = 0, column = 7, rowspan = 21)

        # SEQUENCER POINTERS
        self.m_seqPointersText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 60)
        self.m_seqPointersText.grid(row = 0,column = 8, rowspan=9, columnspan=3,sticky =N+W+E+S)

        seqp_vscroll = Scrollbar(self.m_tkRoot, command = self.m_seqPointersText.yview, orient = VERTICAL)
        seqp_vscroll.grid(row = 0, column = 11, rowspan=9, sticky = N+S)
        self.m_seqPointersText.configure(yscrollcommand = seqp_vscroll.set, state = DISABLED, wrap = NONE)
    
        self.m_seqPointersText.config(state = DISABLED)
    
        #FALL STATUS
        self.m_failStatText = Text(self.m_tkRoot, bg = "white",  height = 10, width = 40)
        self.m_failStatText.grid(row = 10,column = 8,rowspan=3, columnspan=2, sticky =N+W+E+S)
        self.m_failStatText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = '').grid(row = 14, column = 8, columnspan = 2)
    
        # MATCH STATUS
        self.m_matchStatText = Text(self.m_tkRoot, bg = "white",  height = 6, width = 40)
        self.m_matchStatText.grid(row = 15 ,column = 8,rowspan=3, columnspan=2, sticky =N+W+E+S)
        self.m_matchStatText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = '').grid(row = 18, column = 8, columnspan = 2)


        # SERDES STATUS
        self.m_serdesStatText = Text(self.m_tkRoot, bg = "white",  height = 8, width = 40)
        self.m_serdesStatText.grid(row = 19 ,column = 8,sticky =N+W+E+S)
        self.m_serdesStatText.config(state = DISABLED)
    
#------------------------------------------------------------------------------------------------------
        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 30, column = 0, columnspan = 3, sticky = E+W)

        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 30, column = 3)

        # Separator
        #Label(self.m_tkRoot, width = 2, text = 'error label ').grid(row = 32, column = 1, columnspan = 4)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 31, column = 0, sticky=W)
        Button(self.m_tkRoot, text = "Slot", width = 6, command = self.SetSlot).grid(row = 31, column = 0, sticky = E)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 31, column = 2, sticky = W)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 31, column = 4, sticky=E)

        Button(self.m_tkRoot, text = "DDS setup", width = 6, command = self.ddsCommand).grid(row = 31, column = 3, sticky=W)
        Button(self.m_tkRoot, text = "SBUS", width = 6, command = self.sbusCommand).grid(row = 31, column = 3, sticky=E)
        Button(self.m_tkRoot, text = "CLK Full", width = 6, command = self.peclkfullCommand).grid(row = 32, column = 0, sticky=E)
        Button(self.m_tkRoot, text = "CLK Half", width = 6, command = self.peclkhalfCommand).grid(row = 32, column = 2, sticky=W)
    

        #Label(self.m_tkRoot, width = 2, text = 'e').grid(row = 32, column = 0, columnspan = 4)

        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 34, column = 0, columnspan = 7, sticky = E+W)




    # __CreateControls__()

# End class BringUpApp Implementation
################################################################################
#                            M A I N  B L O C K
################################################################################
if __name__ == "__main__":
    # Checking for python version
    curr_python_ver_maj = float(re.search('^\s*(\d+\.\d+)', sys.version).group(0))
    if (curr_python_ver_maj < PYTHON_VERSION_REQUIRED):
        errmsg = "%(p)s: Error: Python version %(av).1f is older than required version %(pv).1f. Exiting.\n" % {'p':PROGNAME, 'av':curr_python_ver_maj, 'pv': PYTHON_VERSION_REQUIRED}
        sys.stdout.write(errmsg)
        sys.exit(1)


    import subprocess

    # Initializing TK application
    tkApp = BringUpApp()
    assert(tkApp is not None)


    # Actually not needed because exit will happen from tkApp's main loop
    sys.exit(0)
################################################################################
#                         E N D  O F  S C R I P T
################################################################################

