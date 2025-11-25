#!/usr/bin/python3
################################################################################
# Including general staff
import sys
import os.path
import string
import re
import platform
import ctypes
import threading
import time
import InstrGeneric
from InstrGeneric import TesterBus

################################################################################
# This is supported Python version to check for
PYTHON_VERSION_REQUIRED = 3.0

# Global definitions
PROGNAME = os.path.basename(sys.argv[0])
#PROGVER = "0.1"
PROGTITLE = "MPT Levels Panel" #+ ' ' + PROGVER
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
import mpt_levels_log

# CPI Event Parser
import mpt_levels_log_parser
import mpt_levels_log
import pin_gui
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
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'mpt_levels_log_help.html'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'mpt_levels_log_help.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'mpt_levels_log_help.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'mpt_levels_log_help.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'mpt_levels_log.pdf'))}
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

    10,7,10,5,8,8,8,8

]

CAL_COEFFICIENTS_DATA_FIELD_SET= [

    10,10,10,10,10,10,10,10,10,10,10,10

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

    m_peLevelReadText = None       # Member variable for RX Event log text window
    #m_txText = None       # Member variable for TX event log text window
    m_peRefLevelText = None     # Member variable for trgSrc text window
    m_adcMeasureText = None     # Member variable for trgMsk text window
    m_selectSigText = None    
    m_levelStatText = None
    m_calCoefficientsText = None    
    
    mpt_levels_log.createBST()  #Btree object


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
        mpt_levels_log_parser.GUImode = True
        mpt_levels_log_parser.mpt_levels_log.GUImode = True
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
    
        #InstrSlot.setSlots('MP1', 'Seg1')


        d = slot_chooser_gui.SlotChooser(self.m_tkRoot,
                                         mpt_levels_log.findSlots(),
                                         250, 150)

        if len(d.m_selSlot) == 0:
            if initial == True:
                tkinter.messagebox.showerror('Slot selection Error', "Slot.Instrument is not selected.")
                sys.exit(1)
            else:
                return -1
            
        str = PROGTITLE + " - " + d.m_selSlot
        #assignReg, assignInstr = InstrSlot.setInstrument(d.m_selSlot, 'MP1', 'Seg1')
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
        print("slotNum is ", slotNum)
        print("slotName  ", slotName)
        print("instrName  ", instrName)
        #print ("segIdRsrc[0] is ", segIdRsrc[0])
        mpt_levels_log.Mpt_Reg = mpt_levels_log.assignRes(instrName, slotName, slotNum, 'Seg1', 0)
        #mpt_levels_log.Mpt_Reg = mpt_levels_log.assignRes(slotNum,slotName)
        #mpt_levels_log.Thctl_Reg  = assignReg
        #mpt_levels_log.Mpt_Reg = assignReg
        #mpt_levels_log.instrThctl = assignInstr

        # DDS initialization
        mpt_levels_log.hdwSoft_reset()
    
        #PE initialization
        #mpt_levels_log.PE_central_reg()
    
    
        #Setting cal coefficient c1 tp 0x1 as deafualt value
        #mpt_levels_log.default_c1()
    
        mpt_levels_log.sbus_clear()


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
    #===========================================================================
    def UpdatePeLevelReadScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_peLevelReadText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_peLevelReadText)


        self.PrintInfoTitleLine('                   PE Corrected Levels Readback', PE_TRAIN_TITLE_LEN*2+2, 'title1', self.m_peLevelReadText)
        capture_title = str.center(enum_str, FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('  ', FIELD3_LEN+1, ' ')         
        capture_title = capture_title + str.center('DUT Pin', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('DRH', FIELD1_LEN+10, ' ')
        capture_title = capture_title + str.center('DRL', FIELD1_LEN+10, ' ')
        capture_title = capture_title + str.center('Vterm', 20, ' ')
        capture_title = capture_title + str.center('CMP', FIELD1_LEN+10, ' ')
        capture_title = capture_title + str.center('PMU FV', 20, ' ')
        capture_title = capture_title + str.center('PMU FI', 20, ' ')
        capture_title = capture_title + str.center('V Clamp', FIELD1_LEN+10, ' ')
        capture_title = capture_title + str.center('I Clamp', 20, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_peLevelReadText, FALSE)
        
        capture_title = str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN-5, ' ')
        capture_title = capture_title + str.center('Direction', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_peLevelReadText, FALSE)

        capture_title = str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN-5, ' ')
        capture_title = capture_title + str.center('[PDIR]', FIELD1_LEN, ' ')
        #DRH
        capture_title = capture_title + str.center('Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Realized', FIELD1_LEN, ' ')
        #DRL
        capture_title = capture_title + str.center('Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Realized', FIELD1_LEN, ' ')
        #Vterm
        capture_title = capture_title + str.center('Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Realized', FIELD1_LEN, ' ')
        #CMP
        capture_title = capture_title + str.center('Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Realized', FIELD1_LEN, ' ')
        #PMU FV
        capture_title = capture_title + str.center('Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Realized', FIELD1_LEN, ' ')
        #PMU FI
        capture_title = capture_title + str.center('Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Realized', FIELD1_LEN, ' ')
        #V Clamp
        capture_title = capture_title + str.center('Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Realized', FIELD1_LEN, ' ')
        #I Clamp
        capture_title = capture_title + str.center('Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Realized', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title4', self.m_peLevelReadText, FALSE)    

        pe_level_read_mem_dict = mpt_levels_log_parser.mpt_levels_log.pe_level_read_mem_dict
        self.PrintTabData(self.m_peLevelReadText, pe_level_read_mem_dict, PE_LEVEL_READ_DATA_FIELD_SET, False)
    

        self.AppendToScreen('\n', self.m_peLevelReadText, None)
    
        self.m_peLevelReadText.config(state = DISABLED)






    #===========================================================================
    def UpdatePeRefSetupScreen(self):
    
        '''
        '''
                
        # Taking the screen to write-able mode
        self.m_peRefLevelText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_peRefLevelText)

        self.PrintInfoTitleLine('PE Reference Levels Setup     ', PE_TRAIN_TITLE_LEN*2+2, 'title1', self.m_peRefLevelText)
        capture_title = str.center(enum_str, FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('  ', FIELD3_LEN+1, ' ')         
        capture_title = capture_title + str.center('DUT Pin', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('DRH', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('DRL', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Vterm', 10, ' ')
        capture_title = capture_title + str.center('CMP', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('PMU Force', 10, ' ')
        capture_title = capture_title + str.center('PMU Force', 10, ' ')
        capture_title = capture_title + str.center('V Clamp', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('I Clamp', 10, ' ')
        capture_title = capture_title + str.center('PMU Force ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('PMU IRange ', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_peRefLevelText, FALSE)
        
        capture_title = str.center(' ', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD3_LEN+1, ' ')
        capture_title = capture_title + str.center('Direction', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Voltage ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Current ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Config ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('IRange ', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_peRefLevelText, FALSE)

        capture_title = str.center(' ', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD3_LEN+1, ' ')
        capture_title = capture_title + str.center('[PDIR]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[F1]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[F0]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[VT]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[CV]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[FV]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[FI]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[VCLMP]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[ICLMP]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[FM]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[IR]', FIELD1_LEN, ' ')

        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title4', self.m_peRefLevelText, FALSE)    

        pe_ref_setup_mem_dict  = mpt_levels_log_parser.mpt_levels_log.pe_ref_setup_mem_dict 
        self.PrintTabData(self.m_peRefLevelText, pe_ref_setup_mem_dict , PE_REF_SETUP_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_peRefLevelText, None)

        self.m_peRefLevelText.config(state = DISABLED)

    # UpdatePeRefSetupScreen()
    
    #===========================================================================
    def UpdateAdcMeasureScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_adcMeasureText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_adcMeasureText)


    
        self.PrintInfoTitleLine('ADC Measure   ',40 , 'title1', self.m_adcMeasureText)
        capture_title = str.center('Sample Cnt', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD3_LEN+1, ' ')         
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_adcMeasureText, FALSE)
        
        capture_title = str.center('[ADC] ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Avg Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Raw Value', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_adcMeasureText, FALSE)

        adc_measure_mem_dict = mpt_levels_log_parser.mpt_levels_log.adc_measure_mem_dict
        self.PrintTabData(self.m_adcMeasureText, adc_measure_mem_dict, ADC_MEASURE_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_adcMeasureText, None)

        self.m_adcMeasureText.config(state = DISABLED)

    # UpdateAdcMeasureScreen()

    #=================================================================================

    def UpdateSelectSignalsScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_selectSigText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_selectSigText)


    
        self.PrintInfoTitleLine('         Select Signals',15 , 'title1', self.m_selectSigText)
        self.PrintInfoTitleLine('          [PIN]', 15, 'title2', self.m_selectSigText)#, FALSE)
        
    
        select_signals_mem_dict = mpt_levels_log_parser.mpt_levels_log.select_signals_mem_dict
        self.PrintTabData(self.m_selectSigText, select_signals_mem_dict, ADC_MEASURE_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_selectSigText, None)

        self.m_selectSigText.config(state = DISABLED)

    # UpdateSelectSignalsScreen()


    #=================================================================================

    def UpdateLevelStatusScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_levelStatText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_levelStatText)


    
        self.PrintInfoTitleLine('    Level Status',30, 'title1', self.m_levelStatText)
        self.PrintInfoTitleLine(' ', 15, 'title2', self.m_levelStatText)#, FALSE)
        self.PrintInfoTitleLine(' ', 15, 'title3', self.m_levelStatText)#, FALSE)
        self.PrintInfoTitleLine(' ', 15, 'title4', self.m_levelStatText)#, FALSE)
        self.PrintInfoTitleLine(' ', 15, 'title5', self.m_levelStatText)#, FALSE) 
        self.PrintInfoTitleLine(' ', 15, 'title6', self.m_levelStatText)#, FALSE)
        
        level_status_mem_dict = mpt_levels_log_parser.mpt_levels_log.level_status_mem_dict
        self.PrintTabData(self.m_levelStatText, level_status_mem_dict, ADC_MEASURE_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_levelStatText, None)

        self.m_levelStatText.config(state = DISABLED)

    # UpdateLevelStatusScreen()

    #==============================================================================================================   
    def UpdateCalCoefficientsScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_calCoefficientsText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_calCoefficientsText)



        self.PrintInfoTitleLine('     Cal Coefficients',40 , 'title1', self.m_calCoefficientsText)
        capture_title = str.center('Level', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_calCoefficientsText, FALSE)

        capture_title = str.center('[LVL] ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[C3] ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[C2]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[C1] ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[C0] ', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_calCoefficientsText, FALSE)

        cal_coefficients_mem_dict = mpt_levels_log_parser.mpt_levels_log.cal_coefficients_mem_dict
        self.PrintTabData(self.m_calCoefficientsText, cal_coefficients_mem_dict, CAL_COEFFICIENTS_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_calCoefficientsText, None)

        self.m_calCoefficientsText.config(state = DISABLED)

    # UpdateCalCoefficientsScreen()

        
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

        mpt_levels_log_parser.mpt_levels_log.refresh()
        self.RefreshData(True)
    #RefreshCommand()
    #===========================================================================
    def RefreshData(self, full = False):
        '''
        '''
        mpt_levels_log_parser.mpt_levels_log.refresh()
    
        self.UpdatePeLevelReadScreen()
        self.UpdatePeRefSetupScreen()
        self.UpdateAdcMeasureScreen()
        self.UpdateSelectSignalsScreen()
        self.UpdateLevelStatusScreen()
        self.UpdateCalCoefficientsScreen()

    # RefreshData()
    #===========================================================================
    def SetSlot(self, initial=False):
        '''
        '''
        slot = self.slotChoose(initial)
        if slot == -1:
            return

        init_status = mpt_levels_log_parser.mpt_levels_log.setSlot(slot)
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

        status = mpt_levels_log_parser.parse(cmd)
        if status == False:
            err_line = mpt_levels_log_parser.getLastError()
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

        self.m_currCmd -= 1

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

    def PECommand(self):
        '''
        '''

        mpt_levels_log.PE_reg()

   #===========================================================================

    def SBUSCommand(self):
        '''
        '''

        mpt_levels_log.sbus_clear()

  #===========================================================================

    def PEpwrupCommand(self):
        '''
        '''

        mpt_levels_log.PE_pwrup()



   #===========================================================================

    def peclkfullCommand(self):
        '''
        '''

        mpt_levels_log.pe_clk_div_full()

   #===========================================================================

    def peclkhalfCommand(self):
        '''
        '''

        mpt_levels_log.pe_clk_div_half()
     

    #===========================================================================
    def DataSheetCommand(self):
        '''
        '''

        self.CallExternalBrowserDataSheet('DataSheet');


    # DataSheetCommand()
    #===========================================================================

    #===========================================================================
    def PinSelectCommand(self):
        '''
        '''
    
        d = pin_gui.PinSelect(self.m_tkRoot,250,150)

        mpt_levels_log.setpin_gui()
        self.RefreshData(True)
        #self.UpdateSelectSignalsScreen()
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


        # Initializing grid
        #self.m_tkRoot.grid()
        #self.m_tkRoot.rowconfigure(0, weight=1)
        #self.m_tkRoot.columnconfigure(0, weight=1)
       # self.m_tkRoot.columnconfigure(3, weight=1)
        
        self.m_tkRoot.grid()
        self.m_tkRoot.rowconfigure(0, weight=1)
        self.m_tkRoot.rowconfigure(3, weight=1)
        self.m_tkRoot.columnconfigure(0, weight=1)
        self.m_tkRoot.columnconfigure(3, weight=1)

        #Select Signals
        self.m_selectSigText = Text(self.m_tkRoot, bg = "white", height = 5,  width = 50)
        self.m_selectSigText.grid(row = 0, column = 0, sticky = N+W)
        self.m_selectSigText.config(state = DISABLED)
    
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 0, column = 0)    

        # Level Status
        self.m_levelStatText = Text(self.m_tkRoot, bg = "white",  height =12,  width = 35)
        self.m_levelStatText.grid(row =0,  column = 0, sticky = N+E)
        self.m_levelStatText.config(state = DISABLED)
    
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 1, column = 0)

    
        # PE Reference Levels Setup 
        self.m_peRefLevelText = Text(self.m_tkRoot, bg = "white",  height = 15,  width =130)
        self.m_peRefLevelText.grid(row=2,column=0, columnspan=1, sticky = N+E+W)
        #self.m_peRefLevelText.config(state = DISABLED)
    
        peref_vscroll = Scrollbar(self.m_tkRoot, command = self.m_peRefLevelText.yview, orient = VERTICAL)
        peref_vscroll.grid(row = 2, column = 1,  sticky = N+S+W)
        self.m_peRefLevelText.configure(yscrollcommand = peref_vscroll.set, state = DISABLED, wrap = NONE)
        self.m_peRefLevelText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 2, column =1)
    
        #Cal Coefficients
        self.m_calCoefficientsText = Text(self.m_tkRoot, bg = "white",  height =15,  width = 50)
        self.m_calCoefficientsText.grid(row =2,  column = 3, sticky = N+E+W)
        #self.m_calCoefficientsText.config(state = DISABLED)
    
        cal_vscroll=Scrollbar(self.m_tkRoot, command=self.m_calCoefficientsText.yview, orient=VERTICAL)
        cal_vscroll.grid(row=2, column=4, sticky =N+S)
        self.m_calCoefficientsText.configure(yscrollcommand=cal_vscroll.set, state=DISABLED, wrap=NONE)
        self.m_calCoefficientsText.config(state=DISABLED)  


        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 4, column =0)
    
    
        #PE Corrected Levels Readback  
        self.m_peLevelReadText = Text(self.m_tkRoot, bg = "white",  height = 15,  width = 190)
        self.m_peLevelReadText.grid(row = 5,  column = 0, sticky = N+E+W,  columnspan = 4)#, rowspan=2)
        #self.m_peLevelReadText.config(state = DISABLED)

        pecor_vscroll = Scrollbar(self.m_tkRoot, command = self.m_peLevelReadText.yview, orient = VERTICAL)
        pecor_vscroll.grid(row = 5, column = 4,  sticky = N+S+W)
        self.m_peLevelReadText.configure(yscrollcommand = pecor_vscroll.set, state = DISABLED, wrap = NONE)
        self.m_peLevelReadText.config(state = DISABLED)

    
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 8, column =0)

        # ADC Measure   
        self.m_adcMeasureText = Text(self.m_tkRoot, bg = "white",  height = 14,  width = 70)
        self.m_adcMeasureText.grid(row = 9,  column = 0, columnspan=2, sticky = N+W+S, rowspan=2)
        self.m_adcMeasureText.config(state = DISABLED)

        # Separator
        #Label(self.m_tkRoot, width = 1, text = 's7').grid(row = 13, column =)    
            
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 16, column = 0)

        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 17, column = 0, columnspan = 3, sticky = E+W)

        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 17, column = 2, sticky=W)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 18, column = 0, columnspan = 8)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 19, column = 0, sticky=W)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 19, column = 2, sticky = E)
        Button(self.m_tkRoot, text = "Slot", width = 6, command = self.SetSlot).grid(row = 19, column = 1, sticky = E)
        #Button(self.m_tkRoot, text = "PE reg dump", width = 6, command = self.ResetCommand).grid(row = 19, column = 2, sticky = W)
        #Button(self.m_tkRoot, text = "Data Sheet", width = 6, command = self.DataSheetCommand).grid(row = 19, column = 2, sticky = E)
        Button(self.m_tkRoot, text = "PIN select", width = 6, command = self.PinSelectCommand).grid(row = 19, column = 0, sticky = E)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 22, column = 3, sticky=W)
        Button(self.m_tkRoot, text = "PE reg dump", width = 6, command = self.PECommand).grid(row = 19, column = 3, sticky=E)
        Button(self.m_tkRoot, text = "CLK Full", width = 6, command = self.peclkfullCommand).grid(row = 20, column = 3, sticky=E)
        Button(self.m_tkRoot, text = "CLK Half", width = 6, command = self.peclkhalfCommand).grid(row = 21, column = 3, sticky=E)
        Button(self.m_tkRoot, text = "SBUS clear", width = 6, command = self.SBUSCommand).grid(row = 21, column = 2, sticky=E)
        Button(self.m_tkRoot, text = "PE PWR up", width = 6, command = self.PEpwrupCommand).grid(row = 21, column = 4, sticky=E)
    
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 23, column = 0, columnspan = 8)

        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 24, column = 0, columnspan = 8, sticky = E+W)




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

