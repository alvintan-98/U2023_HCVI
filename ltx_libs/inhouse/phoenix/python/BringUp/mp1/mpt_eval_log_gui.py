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
PROGTITLE = "MPT Eval Board Panel" #+ ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../utils")

# Window related globals
DEFAULT_MIN_H_SIZE = 1024
DEFAULT_MIN_V_SIZE = 800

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
import mpt_eval_log

# CPI Event Parser
import mpt_eval_log_parser
import mpt_eval_log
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
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'mpt_eval_log_help.html'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'mpt_eval_log_help.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'mpt_eval_log_help.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'mpt_eval_log_help.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'mpt_eval_log.pdf'))}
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
PE_TRAINING_SETUP_DATA_FIELD_SET = [

    10, 10,10,10,12,5,5,5,5,5,5,15,8,10,25,10,10,10,10

]
# TRGSRC - Trigger Source
CLOCK_SETUP_DATA_FIELD_LEFT_SHIFT = 0

CLOCK_SETUP_DATA_FIELD_SET = [

    10, 7, 29,1,10, 5

]
#10, 7, 7, 7, 7, 7, 7, 7, 7, 10, 10, 10, 15
# TRGMSK - Trigger Mask/Match
STATUS_DATA_FIELD_LEFT_SHIFT = 0

STATUS_DATA_FIELD_SET = [

    10,20,1,1,1,1,1

]

PE_TRAIN_TITLE_LEN = FIELD1_LEN*4 + FIELD2_LEN
CLOCK_SETUP_TITLE_LEN = FIELD1_LEN*5 + FIELD3_LEN*8 + FIELD3_LEN*8
STATUS_TITLE_LEN = FIELD1_LEN*7 + FIELD2_LEN 


TITLE_BGCOLOR = "grey"
TITLE_FGCOLOR = "black"

fnum_str = 'FlagId'
fnum_str_len = len(fnum_str)

enum_str = 'Entry'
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

    m_peTrainText = None       # Member variable for RX Event log text window
    #m_txText = None       # Member variable for TX event log text window
    m_clockSetuptext = None     # Member variable for trgSrc text window
    m_statusText = None     # Member variable for trgMsk text window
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
        mpt_eval_log_parser.GUImode = True
        mpt_eval_log_parser.mpt_eval_log.GUImode = True
        
        self.m_tkRoot = Tk()
        assert(self.m_tkRoot is not None)

        # Setting title to main window
        self.m_tkRoot.title(PROGTITLE)

        # Setting minimal allowable size for main window
        #self.m_tkRoot.minsize(width = DEFAULT_MIN_H_SIZE, height = DEFAULT_MIN_H_SIZE)
        self.m_tkRoot.resizable(0,0)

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
                                         mpt_eval_log.findSlots(),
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
    #print ("slotNum is ", slotNum)
    #print ("segIdRsrc[0] is ", segIdRsrc[0])
        mpt_eval_log.Mpt_Eval_Reg = mpt_eval_log.assignRes(instrName, slotName, slotNum, 'Seg1', 0)
        #mpt_eval_log.Thctl_Reg  = assignReg
        #mpt_eval_log.Mpt_Eval_Reg = assignReg
        #mpt_eval_log.instrThctl = assignInstr

    # Hardware reset and load Software default values
    mpt_eval_log.hdwSoft_reset()
    
    #setting  PE central register and PMU channel register
    mpt_eval_log.PE_central_reg()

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
    def UpdatePeTrainScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_peTrainText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_peTrainText)


        self.PrintInfoTitleLine('PE Interface Training Setup', PE_TRAIN_TITLE_LEN*2+2, 'title1', self.m_peTrainText)
        capture_title = str.center(enum_str, FIELD3_LEN, ' ')
     capture_title = capture_title + str.center('  ', FIELD3_LEN+1, ' ')         
        capture_title = capture_title + str.center('Channel', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('CLK', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('CLK', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('TX', 9, ' ')
        capture_title = capture_title + str.center('RX', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center(' ', 11, ' ')
        capture_title = capture_title + str.center('Data', 15, ' ')
        capture_title = capture_title + str.center('Training', 8, ' ')
    capture_title = capture_title + str.center('Training', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center(' ', FIELD3_LEN, ' ')
    capture_title = capture_title + str.center('Sweep', 13, ' ')
    capture_title = capture_title + str.center(' ', FIELD3_LEN, ' ')
    capture_title = capture_title + str.center('Sweep', 8, ' ')
    capture_title = capture_title + str.center('Phase', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center('Margin', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center('Margin', FIELD1_LEN, ' ')
    self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_peTrainText, FALSE)
        
    capture_title = str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN+5, ' ')
        capture_title = capture_title + str.center('Select', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Phase', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Data', 9, ' ')
        capture_title = capture_title + str.center('Data', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center(' ', 12, ' ')
    capture_title = capture_title + str.center('Phase', 15, ' ')
    capture_title = capture_title + str.center('Start', 8, ' ')    
    capture_title = capture_title + str.center('Busy', 8, ' ')
    capture_title = capture_title + str.center(' ', FIELD3_LEN, ' ')
    capture_title = capture_title + str.center('Data', 13, ' ')
    capture_title = capture_title + str.center(' ', FIELD3_LEN, ' ')
    capture_title = capture_title + str.center('Value', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center('Selected', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center('High', 8, ' ')
    capture_title = capture_title + str.center('Low', 12, ' ')
        #capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        #capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_peTrainText, FALSE)

    #self.PrintInfoTitleLine(capture_title, 0, 'title4', self.m_peTrainText, FALSE)
        capture_title = str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN-5, ' ')
        capture_title = capture_title + str.center('[CH] ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[CSL]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[CPH]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[TXD]', 11, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
    capture_title = capture_title + str.center(' ', 11, ' ')
    capture_title = capture_title + str.center(' ', 9, ' ')
        capture_title = capture_title + str.center('[DPH]', 15, ' ')
        capture_title = capture_title + str.center('[TRS]', 8, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title4', self.m_peTrainText, FALSE)    

        pe_inter_train_setup_mem_dict = mpt_eval_log_parser.mpt_eval_log.pe_inter_train_setup_mem_dict
        self.PrintTabData(self.m_peTrainText, pe_inter_train_setup_mem_dict, PE_TRAINING_SETUP_DATA_FIELD_SET, False)
    

        self.AppendToScreen('\n', self.m_peTrainText, None)
    
        self.m_peTrainText.config(state = DISABLED)

    #===========================================================================
    def UpdateClockSetupScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_clockSetuptext.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_clockSetuptext)

        capture_title = str.center('Clock Setup', FIELD3_LEN*8 + 13, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title1', self.m_clockSetuptext, FALSE)
        #capture_title = str.center('', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_clockSetuptext, FALSE)
        clock_setup_mem_dict  = mpt_eval_log_parser.mpt_eval_log.clock_setup_mem_dict 
        self.PrintTabData(self.m_clockSetuptext, clock_setup_mem_dict , CLOCK_SETUP_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_clockSetuptext, None)

        self.m_clockSetuptext.config(state = DISABLED)

    # UpdateClockSetupScreen()
    
    #===========================================================================
    def UpdateStatusScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_statusText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_statusText)

        self.PrintInfoTitleLine('Status', 5, 'title1', self.m_statusText)
        #capture_title = str.center(' ', FIELD1_LEN, ' ')
        #self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_statusText, FALSE)
        status_mem_dict = mpt_eval_log_parser.mpt_eval_log.status_mem_dict
        self.PrintTabData(self.m_statusText, status_mem_dict, STATUS_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_statusText, None)

        self.m_statusText.config(state = DISABLED)

    # UpdateStatusScreen()
        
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

        mpt_eval_log_parser.mpt_eval_log.refresh()
        self.RefreshData(True)
    #RefreshCommand()
   #============================================================================
    def ResetCommand(self):
        '''
        '''

        mpt_eval_log_parser.mpt_eval_log.hdwSoft_reset()
    mpt_eval_log_parser.mpt_eval_log.refresh()
        self.RefreshData(True)
        #self.Reset(True)


    # ResetCommand()

   #============================================================================
    def PECommand(self):
        '''
        '''

        mpt_eval_log_parser.mpt_eval_log.PE_central_reg()
        mpt_eval_log_parser.mpt_eval_log.refresh()
        self.RefreshData(True)
        #self.Reset(True)


    # PECommand()

    #===========================================================================
    def RefreshData(self, full = False):
        '''
        '''
        mpt_eval_log_parser.mpt_eval_log.refresh()
        self.UpdatePeTrainScreen()
        #self.UpdateTxLogScree()
        self.UpdateClockSetupScreen()
        self.UpdateStatusScreen()
    #self.UpdateRWptrScreen()        

    # RefreshData()
    #===========================================================================
    def SetSlot(self, initial=False):
        '''
        '''
        slot = self.slotChoose(initial)
        if slot == -1:
            return

        init_status = mpt_eval_log_parser.mpt_eval_log.setSlot(slot)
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

        status = mpt_eval_log_parser.parse(cmd)
        if status == False:
            err_line = mpt_eval_log_parser.getLastError()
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


    # PE Training Setup Text Window
        self.m_peTrainText = Text(self.m_tkRoot, bg = "white",  height = 15,  width = 190)
        self.m_peTrainText.grid(row = 6,  column = 0, sticky = N+E+W+S,  columnspan = 10, rowspan=2)
        self.m_peTrainText.config(state = DISABLED)
        
    # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 5, column =2)

        # Clock Setup Text Window
        self.m_clockSetuptext = Text(self.m_tkRoot, bg = "white",  height = 40,  width = 33)
        self.m_clockSetuptext.grid(row=0,column=0, sticky = N+E+S+W,  rowspan=4)
        self.m_clockSetuptext.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 0, column = 2)

        # Status Text Window
        self.m_statusText = Text(self.m_tkRoot, bg = "white",  height =0,  width = 5)
        self.m_statusText.grid(row = 0,  column = 3, sticky = N+E+S+W)
        self.m_statusText.config(state = DISABLED)
    
        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 10, column = 0, columnspan = 5)

        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 9, column = 0, columnspan = 6, sticky = E+W)

        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 9, column = 7, sticky=W)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 10, column = 0, columnspan = 8)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 11, column = 0, sticky=W)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 11, column = 5, sticky = E)
        Button(self.m_tkRoot, text = "Slot", width = 6, command = self.SetSlot).grid(row = 11, column = 3, sticky = E)
    Button(self.m_tkRoot, text = "Reset DDS", width = 6, command = self.ResetCommand).grid(row = 11, column = 2, sticky = E)
    Button(self.m_tkRoot, text = "Set PE", width = 6, command = self.PECommand).grid(row = 11, column = 4, sticky = E)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 11, column = 7, sticky=W)
    
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 12, column = 0, columnspan = 8)

        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 13, column = 0, columnspan = 8, sticky = E+W)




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

