#!/usr/bin/python3
# -*- coding: iso-8859-1 -*-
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
PROGTITLE = "PHX SYSTEM INFO PANEL" + ' ' + PROGVER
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
# PHX System Info
import system_info

import system_info_parser

# Importing base class for dialog
sys.path.append(UTIL_PATH)


###############################################################################
HELP_INFO_TABLE = dict()
if platform.system().lower() in ('windows', 'cygwin', 'nt'):
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDITOR',  'C:/Windows/notepad.exe',              '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'help.html')),
        # Instead of digging registry to find adobe executable, we just run iexplore, it will call PDF viewer as needed
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'block.pdf'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'system_info.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'block.pdf'))}
################################################################################# Importing base class for dialog
sys.path.append(UTIL_PATH)

# Delimiters and width data for fine printing the data

DATA_FIELD_SET = [

    10,25,25,15,15,20,20,15,20,15,20,15,20,15,20,15,20,15,20,15,20,15,20, \
    # SPR 155382
    15,20,15,20,15,20

]

FIELD1_LEN = 10
FIELD2_LEN = 15
FIELD3_LEN = 20
FIELD4_LEN = 25

TITLE_LEN = 200
TITLE_BGCOLOR = "grey"
TITLE_FGCOLOR = "black"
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

    m_rightText = None      # Member variable for right text window

    m_hdrText = None        # Header part for the data
    m_dataText = None       # Member variable for data table
    m_dataText2 = None      # Member variable for data table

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
        system_info.GUImode = True
        system_info_parser.GUImode = True

        self.m_tkRoot = Tk()
        assert(self.m_tkRoot is not None)

        # Setting title to main window
        self.m_tkRoot.title(PROGTITLE)

        # Setting minimal allowable size for main window
        #self.m_tkRoot.minsize(width = DEFAULT_MIN_H_SIZE, height = DEFAULT_MIN_H_SIZE)
        self.m_tkRoot.resizable(0,0)

        # Drawing controls
        self.__CreateControls__()

        self.RefreshCommand()

        # Entering main loop
        self.m_tkRoot.mainloop()

    # __init__()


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

    def PrintTableRow(self, wref, data, is_header = False, tag = None):
        '''
        '''

        nlen = len(data)

        str_out = ''

        for i in range(0, nlen):
            v = data[i]
            if type(v) is not str:
                v = str(v)

            if (i == 0):
                # Center the Slot number
                str_out = str_out + str.center(v, DATA_FIELD_SET[i], ' ')
            else:
                str_out = str_out + str.ljust(v, DATA_FIELD_SET[i], ' ')


        if is_header:
            self.PrintInfoTitleLine(str_out, 0, tag, wref, False)
        else:
            self.AppendToScreen(str_out + '\n', wref, tag)



    # PrintTableRow()
    #===========================================================================
    def UpdateDataTable(self):
        '''
        '''

        self.m_dataText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_dataText)
        self.__DrowDataHeader__(self.m_dataText)
        for i in system_info.sysInfoScrn:
            data = i.memlist()
            self.PrintTableRow(self.m_dataText, data, False, None)

        self.m_dataText.yview(0)

        self.m_dataText.config(state = DISABLED)


    # UpdateDataTable()
    #===========================================================================
    def CleanScreen(self, wref):
        '''
        '''

        wref.delete(1.0, END)


    # CleanScreen()
    #===========================================================================
    def RefreshCommand(self):
        '''
        '''

        system_info.readAllSlots()
        self.RefreshData()

    # RefreshCommand()
    #===========================================================================
    def RefreshData(self, full = True):
        '''
        '''

        if full == True:
            self.UpdateDataTable()

    # RefreshData()
    #===========================================================================
    def ExitCommand(self):
        '''
        '''

        self.m_tkRoot.destroy()

    # ExitCommand()
    #===========================================================================
    def __DrowDataHeader__(self, text_ctrl):
        '''
        '''

        # Taking the screen to write-able mode
        text_ctrl.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(text_ctrl)

        self.PrintInfoTitleLine('System Information Display', TITLE_LEN, 'title1', text_ctrl)
        capture_title = str.center('Slot', FIELD1_LEN, ' ')
        capture_title = capture_title + str.ljust('Instr', FIELD4_LEN, ' ')
        capture_title = capture_title + str.ljust('Serial Num', FIELD4_LEN, ' ')
        capture_title = capture_title + str.ljust('TempHot(C)', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('TempCold(C)', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DCSyncPer(ns)', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('DCSyncFreq(KHz)', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_1',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_1', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_2',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_2', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_3',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_3', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_4',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_4', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_5',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_5', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_6',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_6', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_7',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_7', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_8',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_8', FIELD3_LEN, ' ')
        # SPR 155382
        capture_title = capture_title + str.ljust('Dev_9',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_9', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_10',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_10', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('Dev_11',   FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('DevID_11', FIELD3_LEN, ' ')

        self.PrintInfoTitleLine(capture_title, 0, 'title2', text_ctrl, FALSE)
        capture_title = str.center('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD4_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD4_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('[DCP]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('[DCF]', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        # SPR 155382
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.ljust('', FIELD3_LEN, ' ')


        self.PrintInfoTitleLine(capture_title, 0, 'title3', text_ctrl, FALSE)

        #text_ctrl.config(state = DISABLED)


    # __DrowDataHeader__()
    #===========================================================================
    def ProcessCommand(self, cmd, add_to_stack = True):
        '''
        '''

        if cmd == '':
            return

        full_refresh = True

        status = system_info_parser.parse(cmd)
        if status == False:
            err_line = system_info_parser.getLastError()
            self.SetStatus(err_line, True)
            return False
        else:
            if add_to_stack:
                self.AddCommandToStack(cmd)
                self.SetStatus('Command OK', False)

            self.RefreshData(full_refresh)

    # ProcessCommand()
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


        # Data Text Window
        self.m_dataText = Text(self.m_tkRoot, bg = "white",  height = 35, width = 200)
        self.m_dataText.grid(row = 1 ,  column = 0, columnspan = 7, sticky = N+E+S+W )

        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.yview, orient = VERTICAL)
        data_vscroll.grid(row = 1, column = 7, sticky = N+S)
        self.m_dataText.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)

        data_hscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.xview, orient = HORIZONTAL)
        data_hscroll.grid(row = 2, column = 0, columnspan = 7, sticky = W+E)
        self.m_dataText.configure(xscrollcommand = data_hscroll.set)

        self.m_dataText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 3, column = 0, columnspan = 7)

        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 4, column = 0, columnspan = 6, sticky = E+W)

        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 4, column = 6, sticky=E)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 5, column = 0, columnspan = 7)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 6, column = 0, sticky=W)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 6, column = 5, sticky = E)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 6, column = 6, sticky=E)

        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 7, column = 0, columnspan = 7)

        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 8, column = 0, columnspan = 7, sticky = E+W)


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
