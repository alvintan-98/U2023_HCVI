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

################################################################################
# This is supported Python version to check for
PYTHON_VERSION_REQUIRED = 3.0

# Global definitions
PROGNAME = os.path.basename(sys.argv[0])
PROGVER = "0.1"
PROGTITLE = "FIFO PANEL" + ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../../utils")

# Window related globals
DEFAULT_MIN_H_SIZE = 1024
DEFAULT_MIN_V_SIZE = 800

# Table control size
TROWS = 16,
TCOLS = 14
################################################################################
# Tk staff
from tkinter import *
import tkinter.messagebox
import tkinter.font
import tkinter.filedialog

import fifo_panel
import fifo_panel_parser

# Importing base class for dialog
sys.path.append(UTIL_PATH)

import slot_chooser_gui
import InstrSlot


###############################################################################
HELP_INFO_TABLE = dict()
if platform.system().lower() in ('windows', 'cygwin', 'nt'):
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDITOR',  'C:/Windows/notepad.exe',              '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'fifo_panel.html')),
        # Instead of digging registry to find adobe executable, we just run iexplore, it will call PDF viewer as needed
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'block.pdf'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'fifo_panel.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'block.pdf'))}
################################################################################# Importing base class for dialog

# Delimiters and width data for fine printing the data
ARG_NUM_LEN = 10
DESC_LEN1 = 45

FIELD1_LEN = 10
FIELD2_LEN = 10
FIELD3_LEN = 12

FIELD_SET_ALIAS = [0,ARG_NUM_LEN,DESC_LEN1,FIELD1_LEN,FIELD3_LEN]

FIFO_FIELD_SET = [
    
    10,10,10,10,10,10,10,10
]


CPI_DBG_FIFO_TITLE_LEN =  FIELD1_LEN*4
SEGINFIFO_TITLE_LEN = FIELD1_LEN*7
SEG_COMMAND_QUEUE_TITLE_LEN = FIELD1_LEN*6
SEG_READ_ASSEMBLER_TITLE_LEN = FIELD1_LEN*7
DMA_DESCRIPTOR_TABLE_TITLE_LEN = FIELD1_LEN*7
DMA_CDC_INSTR_FIFO_TITLE_LEN = FIELD1_LEN*8
DMA_SDC_INSTR_FIFO_TITLE_LEN = FIELD1_LEN*8
DMA_CPL_DATA_FIFO_TITLE_LEN = FIELD1_LEN*7
DMA_MRx_DATA_FIFO_TITLE_LEN = FIELD1_LEN*8



TITLE_BGCOLOR = "grey"
TITLE_FGCOLOR = "black"

snum_str = 'Slot'
snum_str_len = len(snum_str)

enum_str = 'loc'
enum_str_len = len(enum_str)
################################################################################
global monObject, tkApp, monActive, refreshDone

monObject = None
tkApp = None
monActive = False
refreshDone = False
################################################################################# Monitor class
# Main Application class implementation
class BringUpApp:

    m_tkRoot = None         # Root Window variable

    m_hdrText = None        # Header part for the data
   
    m_CPI_DBG_FIFO_Text             = None  # Member variable for dbg fifo text window
    m_CPI_SEGINFIFO_Text            = None  # Member variable for seginfifo text window
    m_SEG_COMMAND_QUEUE_Text        = None
    m_SEG_READ_ASSEMBLER_Text       = None
    m_DMA_CDC_INSTR_FIFO_Text       = None
    m_DMA_SDC_INSTR_FIFO_Text       = None
    m_DMA_CPL_DATA_FIFO_Text        = None
    m_DMA_MRx_DATA_FIFO_Text        = None
    
    m_cmdEntry = None       # variable for command entry

    m_statBar = None        # Status bar

    m_commandStack = dict()     # Command stack for up/down arrows
    m_currCmd = -1              # Current command in stack pointer

    m_noRefresh = False


    m_loopObject = None

    def __init__(self):
        '''
            Main constructor for CpinDialog object
        '''

        # Disabling console output
        fifo_panel_parser.GUImode = True
        fifo_panel_parser.fifo_panel.GUImode = True

        self.m_tkRoot = Tk()
        assert(self.m_tkRoot is not None)

        # Setting title to main window
        self.m_tkRoot.title(PROGTITLE)

        # Setting minimal allowable size for main window
        #self.m_tkRoot.minsize(width = DEFAULT_MIN_H_SIZE, height = DEFAULT_MIN_H_SIZE)
        self.m_tkRoot.resizable(0,0)

        # Drawing controls
        self.__CreateControls__()
        
           
        self.SetSlot(True)

        self.RefreshCommand()

        # Entering main loop
        self.m_tkRoot.mainloop()

    # __init__()

    #===========================================================================
    def slotChoose(self, initial):
        
        InstrSlot.setCpinSlots()
        InstrSlot.setVtmcSlots()
        #InstrSlot.setSlots('THCTL', 'Seg0')
        #InstrSlot.setSlots('PHX_THCTL', 'Seg0')
        

        d = slot_chooser_gui.SlotChooser(self.m_tkRoot,
                                         fifo_panel.findSlots(),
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
        assignReg, assignInstr = InstrSlot.setInstrument(d.m_selSlot, instr_name[1], 'Seg0')
        fifo_panel.Instr_Reg  = assignReg
        fifo_panel.instrThctl = assignInstr

        return InstrSlot.slotNameId[instr_name[0]]


    #===========================================================================
    def PrintTabData(self, wref, data, has_num = False):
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
                lmost = str.ljust(num, ARG_NUM_LEN, ' ')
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

                curr_item = str.center(t, FIFO_FIELD_SET[pnum], ' ')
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

            #desc.lstrip(' ')

            num = ''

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

    def UpdateCPI_DBG_FIFO(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_CPI_DBG_FIFO_Text.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_CPI_DBG_FIFO_Text)

        self.PrintInfoTitleLine('CPI DBG FIFO',CPI_DBG_FIFO_TITLE_LEN,'title1',self.m_CPI_DBG_FIFO_Text)
        self.PrintInfoAliasData(self.m_CPI_DBG_FIFO_Text, fifo_panel_parser.fifo_panel.segfifoScrn[1], FIELD_SET_ALIAS, False)
        self.AppendToScreen('\n', self.m_CPI_DBG_FIFO_Text, None)
       
       
    #===========================================================================
    def UpdateCPI_SEGINFIFO(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_CPI_SEGINFIFO_Text.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_CPI_SEGINFIFO_Text)

               
        self.PrintInfoTitleLine('SEG INFIFO', SEGINFIFO_TITLE_LEN, 'title1', self.m_CPI_SEGINFIFO_Text)

        capture_title = str.center('Loc', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Cmd', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Len', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Addr', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Data', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('ReqID', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Tag', FIELD2_LEN, ' ')
        
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_CPI_SEGINFIFO_Text, FALSE)
        SEGINFIFO_mem_data = fifo_panel.seginfifo_inf_dict
        
        self.PrintTabData(self.m_CPI_SEGINFIFO_Text, SEGINFIFO_mem_data, True)

        self.AppendToScreen('\n', self.m_CPI_SEGINFIFO_Text, None)

        self.m_CPI_SEGINFIFO_Text.config(state = DISABLED)

    # UpdateCPI_SEGINFIFO()
    #===========================================================================
    def UpdateSEG_COMMAND_QUEUE(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_SEG_COMMAND_QUEUE_Text.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_SEG_COMMAND_QUEUE_Text)

        self.PrintInfoTitleLine('SEG COMMAND QUEUE', SEG_COMMAND_QUEUE_TITLE_LEN, 'title1', self.m_SEG_COMMAND_QUEUE_Text)

        capture_title = str.center('Loc', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Cmd', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Len', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Res/Func', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Data', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Org', FIELD2_LEN, ' ')
        
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_SEG_COMMAND_QUEUE_Text, FALSE)
        COMMAND_QUEUE_mem_data = fifo_panel.segcmdq_dict
        
        self.PrintTabData(self.m_SEG_COMMAND_QUEUE_Text, COMMAND_QUEUE_mem_data, True)

        self.AppendToScreen('\n', self.m_SEG_COMMAND_QUEUE_Text, None)

        self.m_SEG_COMMAND_QUEUE_Text.config(state = DISABLED)

    # UpdateSEG_COMMAND_QUEUE()

       
    #===========================================================================
    def UpdateSEG_READ_ASSEMBLER(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_SEG_READ_ASSEMBLER_Text.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_SEG_READ_ASSEMBLER_Text)

        self.PrintInfoTitleLine('READ ASSEMBLER (CPIn/CPIx Only)', SEG_READ_ASSEMBLER_TITLE_LEN, 'title1', self.m_SEG_READ_ASSEMBLER_Text)
        capture_title = str.center('Loc', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Cmd', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Len', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Data', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('ReqID', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Tag', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Err', FIELD2_LEN, ' ')
        
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_SEG_READ_ASSEMBLER_Text, FALSE)
        READ_ASSEMBLER_mem_data = fifo_panel.segrda_dict
        self.PrintTabData(self.m_SEG_READ_ASSEMBLER_Text, READ_ASSEMBLER_mem_data, True)

        self.AppendToScreen('\n', self.m_SEG_READ_ASSEMBLER_Text, None)

        self.m_SEG_READ_ASSEMBLER_Text.config(state = DISABLED)

    # UpdateSEG_COMMAND_QUEUE()

        
    #===========================================================================
    def UpdateDMA_DESCRIPTOR_TABLE(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_DMA_DESCRIPTOR_TABLE_Text.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_DMA_DESCRIPTOR_TABLE_Text)

        self.PrintInfoTitleLine('DMA DESCRIPTOR TABLE', DMA_DESCRIPTOR_TABLE_TITLE_LEN, 'title1', self.m_DMA_DESCRIPTOR_TABLE_Text)
        capture_title = str.center('Loc', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Cmd', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Seg Addr', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Cpu Addr', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Data', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('WordCnt', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Idx', FIELD2_LEN, ' ')
        
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_DMA_DESCRIPTOR_TABLE_Text, FALSE)
        DMA_DESCRIPTOR_TABLE_mem_data = fifo_panel.segdma_desc_dict
        self.PrintTabData(self.m_DMA_DESCRIPTOR_TABLE_Text, DMA_DESCRIPTOR_TABLE_mem_data, True)

        self.AppendToScreen('\n', self.m_DMA_DESCRIPTOR_TABLE_Text, None)

        self.m_DMA_DESCRIPTOR_TABLE_Text.config(state = DISABLED)

        
    # UpdateDMA_DESCRIPTOR_TABLE()

     
    #===========================================================================
    def UpdateDMA_CDC_INSTRUCTION_FIFO(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_DMA_CDC_INSTR_FIFO_Text.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_DMA_CDC_INSTR_FIFO_Text)

        self.PrintInfoTitleLine('DMA CDC INSTRUCTION FIFO', DMA_CDC_INSTR_FIFO_TITLE_LEN, 'title1', self.m_DMA_CDC_INSTR_FIFO_Text)
        
        capture_title = str.center('Loc', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Cmd', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('MxLen', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('XferCnt', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Seg Addr', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Data', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Dst', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Tag', FIELD2_LEN, ' ')
        
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_DMA_CDC_INSTR_FIFO_Text, FALSE)
        DMA_CDC_INSTR_FIFO_mem_data = fifo_panel.dmacdc_instr_fifo_dict
        self.PrintTabData(self.m_DMA_CDC_INSTR_FIFO_Text, DMA_CDC_INSTR_FIFO_mem_data, True)

        self.AppendToScreen('\n', self.m_DMA_CDC_INSTR_FIFO_Text, None)

        self.m_DMA_CDC_INSTR_FIFO_Text.config(state = DISABLED)

        
    # UpdateDMA_CDC_INSTRUCTION_FIFO()
    #==========================================================================
    def UpdateDMA_SDC_INSTRUCTION_FIFO(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_DMA_SDC_INSTR_FIFO_Text.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_DMA_SDC_INSTR_FIFO_Text)

        self.PrintInfoTitleLine('DMA SDC INSTRUCTION FIFO', DMA_SDC_INSTR_FIFO_TITLE_LEN, 'title1', self.m_DMA_SDC_INSTR_FIFO_Text)
        
        capture_title = str.center('Loc', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Cmd', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('MxLen', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('XferCnt', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Seg Addr', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Src', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Tag', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('A', FIELD2_LEN, ' ')
        
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_DMA_SDC_INSTR_FIFO_Text, FALSE)
        DMA_SDC_INSTR_FIFO_mem_data = fifo_panel.dmasdc_instr_fifo_dict
      
        self.PrintTabData(self.m_DMA_SDC_INSTR_FIFO_Text, DMA_SDC_INSTR_FIFO_mem_data, True)

        self.AppendToScreen('\n', self.m_DMA_SDC_INSTR_FIFO_Text, None)

        self.m_DMA_SDC_INSTR_FIFO_Text.config(state = DISABLED)

        
    # UpdateDMA_SDC_INSTRUCTION_FIFO()

    #============================================================================

    def UpdateDMA_CPL_DATA_FIFO(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_DMA_CPL_DATA_FIFO_Text.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_DMA_CPL_DATA_FIFO_Text)

        self.PrintInfoTitleLine('DMA CPL DATA FIFO', DMA_CPL_DATA_FIFO_TITLE_LEN, 'title1', self.m_DMA_CPL_DATA_FIFO_Text)

        capture_title = str.center('Loc', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Cmd', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Len', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Lwr Adr', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Data', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Tag', FIELD2_LEN, ' ')
               
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_DMA_CPL_DATA_FIFO_Text, FALSE)
 
        DMA_CPL_DATA_FIFO_mem_data = fifo_panel.dmadcpl_data_fifo_dict
        self.PrintTabData(self.m_DMA_CPL_DATA_FIFO_Text, DMA_CPL_DATA_FIFO_mem_data, True)

        self.AppendToScreen('\n', self.m_DMA_CPL_DATA_FIFO_Text, None)

        self.m_DMA_CPL_DATA_FIFO_Text.config(state = DISABLED)

        
    # UpdateDMA_CPL_DATA_FIFO()
    #=============================================================================
    
    def UpdateDMA_MRx_DATA_FIFO(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_DMA_MRx_DATA_FIFO_Text.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_DMA_MRx_DATA_FIFO_Text)

        self.PrintInfoTitleLine('DMA MRx DATA FIFO', DMA_MRx_DATA_FIFO_TITLE_LEN, 'title1', self.m_DMA_MRx_DATA_FIFO_Text)
        capture_title = str.center('Loc', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Cmd', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Len', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('CPU Addr', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Data', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('Tag', FIELD2_LEN, ' ')
                
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_DMA_MRx_DATA_FIFO_Text, FALSE)
        DMA_MRx_DATA_FIFO_mem_data = fifo_panel.dmamrx_data_fifo_dict
        self.PrintTabData(self.m_DMA_MRx_DATA_FIFO_Text, DMA_MRx_DATA_FIFO_mem_data, True)

        self.AppendToScreen('\n', self.m_DMA_MRx_DATA_FIFO_Text, None)

        self.m_DMA_MRx_DATA_FIFO_Text.config(state = DISABLED)

        
    # UpdateDMA_MRx_DATA_FIFO()
    #===============================================================================
    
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

        fifo_panel_parser.fifo_panel.refresh()    
        
        self.RefreshData(True)

        
    # RefreshCommand()
    #===========================================================================
    def RefreshData(self, full = True):
        '''
        '''
        
        if full == True:
          
            self.UpdateCPI_DBG_FIFO()
            self.UpdateCPI_SEGINFIFO()
            self.UpdateSEG_COMMAND_QUEUE()
            self.UpdateSEG_READ_ASSEMBLER()
            self.UpdateDMA_DESCRIPTOR_TABLE()
            self.UpdateDMA_CDC_INSTRUCTION_FIFO()
            self.UpdateDMA_SDC_INSTRUCTION_FIFO()
            self.UpdateDMA_CPL_DATA_FIFO()
            self.UpdateDMA_MRx_DATA_FIFO()
           
    # RefreshData()
    
    #===========================================================================
    def SetSlot(self, initial=False):

         
        slot = self.slotChoose(initial)
        if slot == -1:
            return

        init_status =  fifo_panel_parser.fifo_panel.setSlot(slot)
       
        if init_status == True:
            self.SetStatus('Ready', False)

        self.RefreshCommand()

    # SetSlot()
    #===========================================================================
    def LoadFile(self, initial=False):
        file_name = tkinter.filedialog.askopenfile(mode='r')

        while 1:
            line = file_name.readline()
            if not line:
                break
            self.ProcessCommand(line) 
   

    # LoadFile()

    #===========================================================================
    #===========================================================================
    def ProcessCommand(self, cmd, add_to_stack = True):

        if cmd == '':
            return

        full_refresh = True
        status = fifo_panel_parser.parse(cmd)
        if status == False:
            print("status = %s" % ( status))
            self.SetStatus(fifo_panel_parser.getLastError(), True)
            return False
        else:
            if add_to_stack:
                self.AddCommandToStack(cmd)
                self.SetStatus('Command OK', False)

            if not self.m_noRefresh:
                self.RefreshData(full_refresh)
            return True




    # ProcessCommand()
    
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
    def RunCommand(self):

        self.ProcessCommand(self.GetCommand())


    # RunCommand()
    #===========================================================================
    def EnterCommand(self, ev):
        #    Handler for <ENTER> key pressed event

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
    def __CreateControls__(self):
        '''
        '''

        # Getting top level window for grid operations
        top = self.m_tkRoot.winfo_toplevel()
        top.rowconfigure(0, weight=1)
        #top.rowconfigure(3, weight=1)
        top.columnconfigure(0, weight=1)
        #top.columnconfigure(3, weight=1)

        # Initializing grid
        self.m_tkRoot.grid()
        self.m_tkRoot.rowconfigure(0, weight=1)
        #self.m_tkRoot.rowconfigure(3, weight=1)
        self.m_tkRoot.columnconfigure(0, weight=1)
        #self.m_tkRoot.columnconfigure(3, weight=1)

        # CPI DBG FIFO
        self.m_CPI_DBG_FIFO_Text = Text(self.m_tkRoot, bg = "white",  height = 6, width = 40)
        self.m_CPI_DBG_FIFO_Text.grid(row = 0 ,  column = 0, columnspan = 1, sticky = N+E+S+W)
        self.m_CPI_DBG_FIFO_Text.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 1, column = 0, columnspan = 5)

        # SEG INFIFO WINDOW
        self.m_CPI_SEGINFIFO_Text = Text(self.m_tkRoot, bg = "white",  height = 7, width = 70)
        self.m_CPI_SEGINFIFO_Text.grid(row = 2,  column = 0, columnspan = 1, sticky = N+E+S+W )
        self.m_CPI_SEGINFIFO_Text.config(state = DISABLED)
        
        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_CPI_SEGINFIFO_Text.yview, orient = VERTICAL)
        data_vscroll.grid(row = 2, column = 0, sticky = N+S+E)
        self.m_CPI_SEGINFIFO_Text.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)
        
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 3, column = 0, columnspan = 5)

        # SEG COMMAND QUEUE 
        self.m_SEG_COMMAND_QUEUE_Text = Text(self.m_tkRoot, bg = "white",  height = 7, width = 60)
        self.m_SEG_COMMAND_QUEUE_Text.grid(row = 4,  column = 0, columnspan = 1, sticky = N+E+S+W )
        self.m_SEG_COMMAND_QUEUE_Text.config(state = DISABLED)
        
        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_SEG_COMMAND_QUEUE_Text.yview, orient = VERTICAL)
        data_vscroll.grid(row = 4, column = 0, sticky = N+S+E)
        self.m_SEG_COMMAND_QUEUE_Text.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)
        
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 4, column = 1, columnspan = 1)
        
        # SEG READ ASSEMBLER 
        self.m_SEG_READ_ASSEMBLER_Text = Text(self.m_tkRoot, bg = "white",  height = 7, width = 70)
        self.m_SEG_READ_ASSEMBLER_Text.grid(row = 4,  column = 2, columnspan = 1, sticky = N+E+S+W )
        self.m_SEG_READ_ASSEMBLER_Text.config(state = DISABLED)
        
        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_SEG_READ_ASSEMBLER_Text.yview, orient = VERTICAL)
        data_vscroll.grid(row = 4, column = 2, sticky = N+S+E)
        self.m_SEG_READ_ASSEMBLER_Text.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)        
        
               
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 5, column = 0, columnspan = 5)
      
       #---------------------------------------------------------------------------------------- 
       
        # DMA DESCRIPTOR TABLE
        self.m_DMA_DESCRIPTOR_TABLE_Text = Text(self.m_tkRoot, bg = "white",  height = 7, width = 70)
        self.m_DMA_DESCRIPTOR_TABLE_Text.grid(row = 6,  column = 0, columnspan = 1, sticky = N+E+S+W )
        self.m_DMA_DESCRIPTOR_TABLE_Text.config(state = DISABLED)
        
        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_DMA_DESCRIPTOR_TABLE_Text.yview, orient = VERTICAL)
        data_vscroll.grid(row = 6, column = 0 , sticky = N+S+E)
        self.m_DMA_DESCRIPTOR_TABLE_Text.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)
        
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 7, column = 0, columnspan = 4)

        # DMA CDC INSTRUCTION FIFO
        self.m_DMA_CDC_INSTR_FIFO_Text = Text(self.m_tkRoot, bg = "white",  height = 7, width = 82)
        self.m_DMA_CDC_INSTR_FIFO_Text.grid(row = 8,  column = 0, columnspan = 1, sticky = N+E+S+W )
        self.m_DMA_CDC_INSTR_FIFO_Text.config(state = DISABLED)

     
        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_DMA_CDC_INSTR_FIFO_Text.yview, orient = VERTICAL)
        data_vscroll.grid(row = 8, column = 0, sticky = N+S+E)
        self.m_DMA_CDC_INSTR_FIFO_Text.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)
        
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 8, column = 1, columnspan = 1)
        
        # DMA CPL DATA FIFO
        self.m_DMA_CPL_DATA_FIFO_Text = Text(self.m_tkRoot, bg = "white",  height = 7, width = 70)
        self.m_DMA_CPL_DATA_FIFO_Text.grid(row = 8,  column = 2, columnspan = 1, sticky = N+E+S+W )
        self.m_DMA_CPL_DATA_FIFO_Text.config(state = DISABLED)
        
        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_DMA_CPL_DATA_FIFO_Text.yview, orient = VERTICAL)
        data_vscroll.grid(row = 8, column = 2, sticky = N+S+E)
        self.m_DMA_CPL_DATA_FIFO_Text.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)
        
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 9, column = 0, columnspan = 5)
        
        # DMA SDC INSTRUCTION FIFO 
        self.m_DMA_SDC_INSTR_FIFO_Text = Text(self.m_tkRoot, bg = "white",  height = 7, width = 82)
        self.m_DMA_SDC_INSTR_FIFO_Text.grid(row = 10,  column = 0, columnspan = 1, sticky = N+E+S+W )
        self.m_DMA_SDC_INSTR_FIFO_Text.config(state = DISABLED)
        
        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_DMA_SDC_INSTR_FIFO_Text.yview, orient = VERTICAL)
        data_vscroll.grid(row = 10, column = 0, sticky = N+S+E)
        self.m_DMA_SDC_INSTR_FIFO_Text.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)        
                       
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 10, column = 1, columnspan = 1)
        
        # DMA MRx DATA FIFO 
        self.m_DMA_MRx_DATA_FIFO_Text = Text(self.m_tkRoot, bg = "white",  height = 7, width = 82)
        self.m_DMA_MRx_DATA_FIFO_Text.grid(row = 10,  column = 2, columnspan = 1, sticky = N+E+S+W )
        self.m_DMA_MRx_DATA_FIFO_Text.config(state = DISABLED)
        
        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_DMA_MRx_DATA_FIFO_Text.yview, orient = VERTICAL)
        data_vscroll.grid(row = 10, column = 2, sticky = N+S+E)
        self.m_DMA_MRx_DATA_FIFO_Text.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)  
        
        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 11, column = 0, columnspan = 5)
        
#------------------------------------------------------------------------------------------------------
        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 13, column = 0, columnspan = 3, sticky = E+W)

        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 13, column = 3)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 14, column = 1, columnspan = 4)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 14, column = 0, sticky=W)
        Button(self.m_tkRoot, text = "Slot", width = 6, command = self.SetSlot).grid(row = 14, column = 0, sticky = E)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 14, column = 2, sticky = W)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 14, column = 2, sticky=E)
       
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 15, column = 0, columnspan = 4)

        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 20, column = 0, columnspan = 7, sticky = E+W)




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


