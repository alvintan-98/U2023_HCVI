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
PROGTITLE = "CPI Event Tool" + ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../../utils")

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
import ev_log

# CPI Event Parser
import ev_log_parser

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
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'ev_log.html'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'ev_log.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'ev_log.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'ev_log.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'ev_log.pdf'))}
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

# FLOG - EVSW Fail Log display
FLOG_DATA_FIELD_LEFT_SHIFT = 0

FLOG_DATA_FIELD_SET = [

    10, 10, 10, 10, 10

]

# SLOG - EVSW Slave Event Log
SLOG_DATA_FIELD_SET = [

    10, 30, 10, 10, 10

]

# MLOG - EVSW Master Event Log
MLOG_DATA_FIELD_SET = [

    10, 30, 10, 10, 10

]

# DLOG - EVSW Done Flag Log
DLOG_DATA_FIELD_LEFT_SHIFT = 0

DLOG_DATA_FIELD_SET = [

    10, 10, 10, 10

]

# TRGSRC - Trigger Source
TRGSRC_DATA_FIELD_LEFT_SHIFT = 0

TRGSRC_DATA_FIELD_SET = [

    10, 7, 7, 7, 7, 7, 7, 7, 7, 10, 10, 10, 10

]

# TRGMSK - Trigger Mask/Match
TRGMSK_DATA_FIELD_LEFT_SHIFT = 0

TRGMSK_DATA_FIELD_SET = [

    10, 10, 10, 10, 10, 30, 10, 10

]

FLOG_TITLE_LEN = FIELD1_LEN*5
SLOG_TITLE_LEN = FIELD1_LEN*4 + FIELD2_LEN
MLOG_TITLE_LEN = FIELD1_LEN*4 + FIELD2_LEN
DLOG_TITLE_LEN = FIELD1_LEN*4
TRGSRC_TITLE_LEN = FIELD1_LEN*5 + FIELD3_LEN*8
TRGMSK_TITLE_LEN = FIELD1_LEN*7 + FIELD2_LEN 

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

    m_flogText = None       # Member variable for flog text window
    m_slogText = None       # Member variable for slog text window
    m_mlogText = None       # Member variable for mlog text window
    m_dlogText = None       # Member variable for dlog text window
    m_trgSrcText = None     # Member variable for trgSrc text window
    m_trgMskText = None     # Member variable for trgMsk text window
    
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
        ev_log_parser.GUImode = True
        ev_log_parser.ev_log.GUImode = True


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
        
        # Entering main loop
        self.m_tkRoot.mainloop()
    # __init__()
    #===============================================================================
    def slotChoose(self, initial):

        InstrSlot.setSlots('THCTL', 'Seg1')
        InstrSlot.setSlots('PHX_THCTL', 'Seg1')
        InstrSlot.setSlots('PHX_VBP', 'Seg2')

        d = slot_chooser_gui.SlotChooser(self.m_tkRoot,
                                         ev_log.findSlots(),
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
        assignReg, assignInstr = InstrSlot.setInstrument(d.m_selSlot, instr_name[1], 'Seg1')
        ev_log.Thctl_Reg  = assignReg
        ev_log.instrThctl = assignInstr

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
    def UpdateFlogScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_flogText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_flogText)


        self.PrintInfoTitleLine('Fail Log', FLOG_TITLE_LEN, 'title1', self.m_flogText)
        capture_title = str.center(enum_str, FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Fail1', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Fail0', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('RTC', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_flogText, FALSE)
        capture_title = str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[F1]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[F0]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_flogText, FALSE)
        flog_mem_data = ev_log_parser.ev_log.flog_mem_dict
        self.PrintTabData(self.m_flogText, flog_mem_data, FLOG_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_flogText, None)

        self.m_flogText.config(state = DISABLED)

    # UpdateFlogScreen()

    #===========================================================================
    def UpdateSlogScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_slogText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_slogText)


        self.PrintInfoTitleLine('Slave Event Log', SLOG_TITLE_LEN, 'title1', self.m_slogText)
        capture_title = str.center(enum_str, FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('EV', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('OPC(3:0)', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('RTC', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_slogText, FALSE)
        capture_title = str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[SE]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[OPC]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_slogText, FALSE)
        slog_mem_data = ev_log_parser.ev_log.slog_mem_dict
        self.PrintTabData(self.m_slogText, slog_mem_data, SLOG_DATA_FIELD_SET, False)

        self.AppendToScreen('\n', self.m_slogText, None)

        self.m_slogText.config(state = DISABLED)

    # UpdateSlogScreen()

    #===========================================================================
    def UpdateMlogScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_mlogText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_mlogText)


        self.PrintInfoTitleLine('Master Event Log', MLOG_TITLE_LEN, 'title1', self.m_mlogText)
        capture_title = str.center(enum_str, FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('EV', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('MOPC(5:0)', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('End', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('RTC', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_mlogText, FALSE)
        capture_title = str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[ME]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[MOPC]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_mlogText, FALSE)
        mlog_mem_data = ev_log_parser.ev_log.mlog_mem_dict
        self.PrintTabData(self.m_mlogText, mlog_mem_data, MLOG_DATA_FIELD_SET, False)

        self.AppendToScreen('\n', self.m_mlogText, None)

        self.m_mlogText.config(state = DISABLED)

    # UpdateMlogScreen()    
    
    #===========================================================================
    def UpdateDlogScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_dlogText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_dlogText)


        self.PrintInfoTitleLine('DONE Flag Log', DLOG_TITLE_LEN, 'title1', self.m_dlogText)
        capture_title = str.center('Flag Id', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Done Flg', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Done Msk', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Type', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_dlogText, FALSE)
        capture_title = str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[DMSK]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[DTYP]', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_dlogText, FALSE)
        dlog_mem_data = ev_log_parser.ev_log.dlog_mem_dict
        self.PrintTabData(self.m_dlogText, dlog_mem_data, DLOG_DATA_FIELD_SET, False)

        self.AppendToScreen('\n', self.m_dlogText, None)

        self.m_dlogText.config(state = DISABLED)

    # UpdateDlogScreen()    
    
    #===========================================================================
    def UpdateTrgSrcScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_trgSrcText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_trgSrcText)

        capture_title = str.center('Trigger Source', FIELD3_LEN*8 + FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Trg En', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Trg Rcvd', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Trg Cnt', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Trg HldOff', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title1', self.m_trgSrcText, FALSE)
        capture_title = str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[LOGEN]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('[CSIZE]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('[FEN]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('[EEN]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('[CEN]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('[MEN]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('[MCEN]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('[AEN]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.center('[TEN]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' ', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[THOFF]', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_trgSrcText, FALSE)
        trg_src_mem_data = ev_log_parser.ev_log.trg_src_mem_dict
        self.PrintTabData(self.m_trgSrcText, trg_src_mem_data, TRGSRC_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_trgSrcText, None)

        self.m_trgSrcText.config(state = DISABLED)

    # UpdateTrgSrcScreen()
    
    #===========================================================================
    def UpdateTrgMskScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_trgMskText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_trgMskText)

        self.PrintInfoTitleLine('Trigger Mask/Match', TRGMSK_TITLE_LEN, 'title1', self.m_trgMskText)
        capture_title = str.center(enum_str, FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Fail1', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Fail0', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Slot EV', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('SOPC(11:0)', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('Mstr EV', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('MOPC(11:0)', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('ESTAT', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_trgMskText, FALSE)
        capture_title = str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[F1]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[F0]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[SLE]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[OPC]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[ME]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[MOPC]', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center('[ESTAT]', FIELD1_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_trgMskText, FALSE)
        trg_msk_mem_data = ev_log_parser.ev_log.trg_msk_mem_dict
        self.PrintTabData(self.m_trgMskText, trg_msk_mem_data, TRGMSK_DATA_FIELD_SET, True)

        self.AppendToScreen('\n', self.m_trgMskText, None)

        self.m_trgMskText.config(state = DISABLED)

    # UpdateTrgMskScreen()
        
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

        ev_log_parser.ev_log.refresh()
        self.RefreshData(True)

    # RefreshCommand()
    #===========================================================================
    def RefreshData(self, full = False):
        '''
        '''
        ev_log_parser.ev_log.refresh()
        self.UpdateFlogScreen()
        self.UpdateSlogScreen()
        self.UpdateMlogScreen()
        self.UpdateDlogScreen()
        self.UpdateTrgSrcScreen()
        self.UpdateTrgMskScreen()
        

    # RefreshData()
    #===========================================================================
    def SetSlot(self, initial=False):
        '''
        '''
        slot = self.slotChoose(initial)
        if slot == -1:
            return

        init_status = ev_log_parser.ev_log.setSlot(slot)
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

        status = ev_log_parser.parse(cmd)
        if status == False:
            err_line = ev_log_parser.getLastError()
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
        top.rowconfigure(0, weight=1)
        top.columnconfigure(0, weight=1)
        top.columnconfigure(3, weight=1)

        # Initializing grid
        self.m_tkRoot.grid()
        self.m_tkRoot.rowconfigure(0, weight=1)
        self.m_tkRoot.columnconfigure(0, weight=1)
        self.m_tkRoot.columnconfigure(3, weight=1)

        # FLOG Text Window
        self.m_flogText = Text(self.m_tkRoot, bg = "white",  height = 18,  width = 50)
        self.m_flogText.grid(row = 0 ,  column = 0, sticky = N+E+S+W, columnspan = 2, rowspan = 4)

        flog_vscroll = Scrollbar(self.m_tkRoot, command = self.m_flogText.yview, orient = VERTICAL)
        flog_vscroll.grid(row = 0, column = 1, sticky = N+S, columnspan = 1, rowspan = 4)
        self.m_flogText.configure(yscrollcommand = flog_vscroll.set, state = DISABLED, wrap = NONE)
        self.m_flogText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 4, column = 0, columnspan = 8)

        # SLOG Text Window
        self.m_slogText = Text(self.m_tkRoot, bg = "white",  height = 18,  width = 70)
        self.m_slogText.grid(row = 5 ,  column = 0, sticky = N+E+S+W, columnspan = 2, rowspan = 1)

        slog_vscroll = Scrollbar(self.m_tkRoot, command = self.m_slogText.yview, orient = VERTICAL)
        slog_vscroll.grid(row = 5, column = 1, sticky = N+S, columnspan = 1, rowspan = 1)
        self.m_slogText.configure(yscrollcommand = slog_vscroll.set, state = DISABLED, wrap = NONE)
        self.m_slogText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 6, column = 0, columnspan = 8)
        
        # DLOG Text Window
        self.m_dlogText = Text(self.m_tkRoot, bg = "white",  height = 18,  width = 40)
        self.m_dlogText.grid(row = 7,  column = 0, sticky = N+E+S+W, columnspan = 2, rowspan = 1)

        dlog_vscroll = Scrollbar(self.m_tkRoot, command = self.m_dlogText.yview, orient = VERTICAL)
        dlog_vscroll.grid(row = 7, column = 1, sticky = N+S, columnspan = 1, rowspan = 1)
        self.m_dlogText.configure(yscrollcommand = dlog_vscroll.set, state = DISABLED, wrap = NONE)
        self.m_dlogText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 0, column = 2, columnspan = 1, rowspan = 8)

        # TrgSrc Text Window
        self.m_trgSrcText = Text(self.m_tkRoot, bg = "white",  height = 4,  width = 108)
        self.m_trgSrcText.grid(row = 0,  column = 3, sticky = N+E+S+W, columnspan = 5, rowspan = 1)
        self.m_trgSrcText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 1, column = 3, columnspan = 5, rowspan = 1)

        # TrgMsk Text Window
        self.m_trgMskText = Text(self.m_tkRoot, bg = "white",  height = 5,  width = 108)
        self.m_trgMskText.grid(row = 2,  column = 3, sticky = N+E+S+W, columnspan = 5, rowspan = 1)
        self.m_trgMskText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 3, column = 3, columnspan = 5, rowspan = 2)

        # MLOG Text Window
        self.m_mlogText = Text(self.m_tkRoot, bg = "white",  height = 18,  width = 70)
        self.m_mlogText.grid(row = 5,  column = 3, sticky = N+E+S+W, columnspan = 5, rowspan = 1)

        mlog_vscroll = Scrollbar(self.m_tkRoot, command = self.m_mlogText.yview, orient = VERTICAL)
        mlog_vscroll.grid(row = 5, column = 8, sticky = N+S, columnspan = 1, rowspan = 1)
        self.m_mlogText.configure(yscrollcommand = mlog_vscroll.set, state = DISABLED, wrap = NONE)
        self.m_mlogText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 6, column = 3, columnspan = 5, rowspan = 2)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 8, column = 0, columnspan = 8)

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
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 11, column = 7, sticky=W)
        Button(self.m_tkRoot, text = "Load File", width = 6, command = self.LoadFile).grid(row = 11, column = 3, sticky=W)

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

