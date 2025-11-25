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
import event

# CPI Event Parser
import event_parser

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
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'event.pdf'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'event.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'event.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'event.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'event.pdf'))}
################################################################################
# Importing base class for dialog
sys.path.append(UTIL_PATH)
import slot_chooser_gui
import InstrSlot

# Delimiters and width data for fine printing the data
ARG_NUM_LEN = 8
DESC_LEN = 45
FIELD1_LEN = 8
FIELD2_LEN = 8
FIELD3_LEN = 2

DESC_ALIAS = 27
FIELD_SET_ALIAS2 = [0, DESC_ALIAS, DESC_LEN, FIELD1_LEN, FIELD1_LEN]

# SLX - EVSW SRC Selection display (Slave Event Crosspoint)
SLX_DATA_FIELD_LEFT_SHIFT = 0

SLX_DATA_FIELD_SET = [

    8, 8, 8, 8

]

#SOX_TH - SLOT Event Selection
SOX_TH_DATA_FIELD_SET = [

    8

]

# SOX - SLOT Event Crosspoint Table
SOX_DATA_FIELD_LEFT_SHIFT = 0

SOX_DATA_FIELD_SET = [

    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8

]

# LNKSTAT - SLOT Link Status
LNSTAT_DATA_FIELD_LEFT_SHIFT = 0

LNKSTAT_DATA_FIELD_SET = [

    8, 8, 8, 8

]

# EVMAP - Segment Event Map Input/Output
EVMAP_DATA_FIELD_LEFT_SHIFT = 0

EVMAP_DATA_FIELD_SET = [

    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8

]

SLX_TITLE_LEN = FIELD1_LEN*4
SOXTH_TITLE_LEN = FIELD1_LEN
SOX_TITLE_LEN = FIELD1_LEN + FIELD2_LEN*12
LNKSTAT_TITLE_LEN = FIELD1_LEN*6
EVMAP_TITLE_LEN = FIELD1_LEN + FIELD2_LEN*17 

TITLE_BGCOLOR = "grey"
TITLE_FGCOLOR = "black"

snum_str = 'Slot'
snum_str_len = len(snum_str)

enum_str = 'src_evnt'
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

    m_slxText = None        # Member variable for slx text window
    m_soxThText = None      # Member variable for soxTh text window
    m_soxText = None        # Member variable for sox text window
    m_segEvmapText = None   # Member variable for segEvmap text window
    m_lnkStatusText = None  # Member variable for lnkStatus text window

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
        event_parser.GUImode = True
        event_parser.event.GUImode = True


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
                                         event.findSlots(),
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
        event.Thctl_Reg  = assignReg
        event.instrThctl = assignInstr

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

                curr_item = str.center(t, EVMAP_DATA_FIELD_SET[pnum], ' ')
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
    def UpdateSlxScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_slxText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_slxText)


        self.PrintInfoTitleLine('EVSW Source Select[SLX]', SLX_TITLE_LEN, 'title1', self.m_slxText)
        capture_title = enum_str + str.center('', FIELD1_LEN - enum_str_len, ' ')
        capture_title = capture_title + str.center('[SLOT]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[EVNT]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[TH]', FIELD2_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_slxText, FALSE)
        slx_mem_data = event_parser.event.slx_mem_dict
        self.PrintTabData(self.m_slxText, slx_mem_data, True)

        self.AppendToScreen('\n', self.m_slxText, None)

        self.m_slxText.config(state = DISABLED)

    # UpdateSlxScreen()

    #===========================================================================
    def UpdateSoxThScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_soxThText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_soxThText)


        self.PrintInfoTitleLine('SLOT SLV Sel', SOXTH_TITLE_LEN, 'title1', self.m_soxThText)
        self.PrintInfoTitleLine('[SOX_TH]', SOXTH_TITLE_LEN, 'title2', self.m_soxThText)
        sox_th_mem_data = event_parser.event.sox_th_mem_dict
        self.PrintTabData(self.m_soxThText, sox_th_mem_data, False)

        self.AppendToScreen('\n', self.m_soxThText, None)

        self.m_soxThText.config(state = DISABLED)

    # UpdateSoxThScreen()
    #===========================================================================
    def UpdateSoxScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_soxText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_soxText)

        self.PrintInfoTitleLine('SLOT Event Crosspoint Table[SOX]                               Fail AND/OR Tree', SOX_TITLE_LEN, 'title2', self.m_soxText)
        capture_title = str.center('Slot', FIELD1_LEN, ' ')
        capture_title = capture_title + str.center(' E0,EN', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center(' E1,EN', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center(' E2,EN', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center(' E3,EN', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center(' E4,EN', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center(' E5,EN', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center(' E6,EN', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center(' E7,EN', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[F1MSK1]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[F1MSK0]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[F0MSK1]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[F0MSK0]', FIELD2_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_soxText, FALSE)
        sox_mem_data = event_parser.event.sox_mem_dict
        self.PrintTabData(self.m_soxText, sox_mem_data, True)

        self.AppendToScreen('\n', self.m_soxText, None)

        self.m_soxText.config(state = DISABLED)

    # UpdateSoxScreen()
    #===========================================================================
    def UpdateLnkStatusScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_lnkStatusText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_lnkStatusText)


        self.PrintInfoTitleLine('SLOT Link Status', LNKSTAT_TITLE_LEN, 'title1', self.m_lnkStatusText)
        capture_title = snum_str + str.center('', FIELD1_LEN - snum_str_len, ' ')
        capture_title = capture_title + str.center('PHYUP', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('[LNKEN]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('LNKERR', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('INSTR_NAME', FIELD2_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_lnkStatusText, FALSE)
        lnk_stat_mem_data = event_parser.event.lnk_stat_mem_dict
        self.PrintTabData(self.m_lnkStatusText, lnk_stat_mem_data, True)

        self.AppendToScreen('\n', self.m_lnkStatusText, None)

        self.m_lnkStatusText.config(state = DISABLED)

    # UpdateLnkStatusScreen()
    
    #===========================================================================
    def UpdateSegEvmapScreen(self):
        '''
        '''
        # Taking the screen to write-able mode
        self.m_segEvmapText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_segEvmapText)

        self.PrintInfoTitleLine('EVMAP Slot/Segment Selection', SOX_TITLE_LEN, 'title1', self.m_segEvmapText)
        self.PrintInfoAliasData(self.m_segEvmapText, event_parser.event.segEvmapScrn[1], FIELD_SET_ALIAS2, False)
        self.AppendToScreen('\n', self.m_segEvmapText, None)
         

        self.PrintInfoTitleLine('Segment Event Map [IN]/[OUT]', EVMAP_TITLE_LEN, 'title1', self.m_segEvmapText)
        capture_title = snum_str + str.center('', FIELD1_LEN - snum_str_len, ' ')
        capture_title = capture_title + str.center('SEG', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('IN E0', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('IN E1', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('IN E2', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('IN E3', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('IN E4', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('IN E5', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('IN E6', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('IN E7', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('OUT E0', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('OUT E1', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('OUT E2', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('OUT E3', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('OUT E4', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('OUT E5', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('OUT E6', FIELD2_LEN, ' ')
        capture_title = capture_title + str.center('OUT E7', FIELD2_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_segEvmapText, FALSE)
        seg_evmap_mem_data = event_parser.event.seg_evmap_mem_dict
        self.PrintTabData(self.m_segEvmapText, seg_evmap_mem_data, True)

        self.AppendToScreen('\n', self.m_segEvmapText, None)

        self.m_segEvmapText.config(state = DISABLED)

    # UpdateSegEvmapScreen()
    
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

        event_parser.event.refresh()
        self.RefreshData(True)

    # RefreshCommand()
    #===========================================================================
    def RefreshData(self, full = False):
        '''
        '''
        event_parser.event.refresh()
        self.UpdateSlxScreen()
        self.UpdateSoxThScreen()
        self.UpdateLnkStatusScreen()
        self.UpdateSoxScreen()
        self.UpdateSegEvmapScreen()

    # RefreshData()
    #===========================================================================
    def SetSlot(self, initial=False):
        '''
        '''
        slot = self.slotChoose(initial)
        if slot == -1:
            return

        if slot == 30:
            event_parser.event.setIma(0)
        elif slot == 62:
            event_parser.event.setIma(1)
            
        init_status = event_parser.event.setSlot(slot)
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

        status = event_parser.parse(cmd)
        if status == False:
            err_line = event_parser.getLastError()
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
        top.rowconfigure(3, weight=1)
        top.columnconfigure(0, weight=1)
        top.columnconfigure(3, weight=1)

        # Initializing grid
        self.m_tkRoot.grid()
        self.m_tkRoot.rowconfigure(0, weight=1)
        self.m_tkRoot.rowconfigure(3, weight=1)
        self.m_tkRoot.columnconfigure(0, weight=1)
        self.m_tkRoot.columnconfigure(3, weight=1)

        # SLX Text Window
        self.m_slxText = Text(self.m_tkRoot, bg = "white",  height = 44,  width = 32)
        self.m_slxText.grid(row = 0 ,  column = 0, sticky = N+E+S+W, columnspan = 1, rowspan = 4)

        slx_vscroll = Scrollbar(self.m_tkRoot, command = self.m_slxText.yview, orient = VERTICAL)
        slx_vscroll.grid(row = 0, column = 1, sticky = N+S, columnspan = 1, rowspan = 4)
        self.m_slxText.configure(yscrollcommand = slx_vscroll.set, state = DISABLED, wrap = NONE)
        self.m_slxText.config(state = DISABLED)

        # SOX Text Window
        self.m_soxText = Text(self.m_tkRoot, bg = "white",  height = 15,  width = 104)
        self.m_soxText.grid(row = 0 ,  column = 2, sticky = N+E+S+W, columnspan = 1, rowspan = 2)
        
        sox_vscroll = Scrollbar(self.m_tkRoot, command = self.m_soxText.yview, orient = VERTICAL)
        sox_vscroll.grid(row = 0, column = 3, sticky = N+S, columnspan = 1, rowspan = 2)
        self.m_soxText.configure(yscrollcommand = sox_vscroll.set, state = DISABLED, wrap = NONE)
        self.m_soxText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 1, text = ' ').grid(row = 2, column = 2, columnspan = 6)

        # SOX_TH Text Window
        self.m_soxThText = Text(self.m_tkRoot, bg = "white",  height = 4,  width = 14)
        self.m_soxThText.grid(row = 0,  column = 4, sticky = N+E+S+W, columnspan = 1, rowspan = 1)
        self.m_soxThText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, height = 11, width = 2, text = ' ').grid(row = 1, column = 4, columnspan = 1, rowspan=1)

        # LnkStatus Text Window
        self.m_lnkStatusText = Text(self.m_tkRoot, bg = "white",  height = 15,  width = 48)
        self.m_lnkStatusText.grid(row = 0,  column = 5, sticky = N+E+S+W, columnspan = 2, rowspan = 2)

        lnkStatus_vscroll = Scrollbar(self.m_tkRoot, command = self.m_lnkStatusText.yview, orient = VERTICAL)
        lnkStatus_vscroll.grid(row = 0, column = 7, sticky = N+S, columnspan = 1, rowspan = 2)
        self.m_lnkStatusText.configure(yscrollcommand = lnkStatus_vscroll.set, state = DISABLED, wrap = NONE)
        self.m_lnkStatusText.config(state = DISABLED)
               
        # EVMAP Text Window
        self.m_segEvmapText = Text(self.m_tkRoot, bg = "white",  height = 30,  width = 146)
        self.m_segEvmapText.grid(row = 3,  column = 2, sticky = N+E+S+W, columnspan = 5, rowspan = 1)
        self.m_segEvmapText.config(state = DISABLED)

        self.segEvmap_vscroll = Scrollbar(self.m_tkRoot, command = self.m_segEvmapText.yview, orient = VERTICAL)
        self.segEvmap_vscroll.grid(row = 3, column = 7, sticky = N+S, columnspan = 1, rowspan = 1)
        self.m_segEvmapText.configure(yscrollcommand = self.segEvmap_vscroll.set, state = DISABLED, wrap = NONE)
               
        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 4, column = 0, columnspan = 7)

        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 5, column = 0, columnspan = 6, sticky = E+W)

        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 5, column = 6, sticky=W)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 6, column = 0, columnspan = 8)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 7, column = 0, sticky=W)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 7, column = 5, sticky = E)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 7, column = 6, sticky=W)
        Button(self.m_tkRoot, text = "Load File", width = 6, command = self.LoadFile).grid(row = 7, column = 2, sticky=E)

        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 8, column = 0, columnspan = 8)

        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 9, column = 0, columnspan = 8, sticky = E+W)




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

