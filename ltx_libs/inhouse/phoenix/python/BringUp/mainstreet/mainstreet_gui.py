#!/usr/bin/python3
################################################################################
# Including TK staff
from tkinter import *
import tkinter.messagebox
################################################################################
# Other staff to import
import sys
import os.path
import string
import re
import platform
################################################################################
# Loading BringUp staff
import MainStreet_Overall
################################################################################
################################################################################
# Global variables
PROGNAME = os.path.basename(sys.argv[0])
PROGVER = "0.1"
PROGTITLE = "MainStreet Tool" + ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
################################################################################
UTIL_PATH = os.path.abspath(PROGPATH + "/../utils")
sys.path.append(UTIL_PATH)

import show_text_dlg
import slot_chooser_gui
import InstrSlot
################################################################################
# This is supported Python version to check for
PYTHON_VERSION_REQUIRED = 3.0
################################################################################
# Text formatting and main window view related variables
SWITCH_COL_SEP = 4 # Spaces between columns for switch table
SWITCH_COL_CNT = 4 # Number of columns in switch window

# The minimal size window can resized to
TITLE_BGCOLOR = "grey"
TITLE_FGCOLOR = "black"

line_tag = 0

DATA_FIELD_SHIFT = 2

#V_WND_DATA_FIELD_SET = [25, 10, 10]
V_WND_DATA_FIELD_SET = [15, 20, 15]
WND_DATA_FIELD_SIZE = V_WND_DATA_FIELD_SET[0] + \
                      V_WND_DATA_FIELD_SET[1] + \
                      V_WND_DATA_FIELD_SET[2]

# The minimal size window can resized to
DEFAULT_MIN_H_SIZE = 800#750
DEFAULT_MIN_V_SIZE = 850#920
################################################################################
# Structure to keep help-alike commands along with browser and document to show
# Variable: an environment variable which points to appropriate viewer
# Default:  viwer to call by default when variable is not set
# Args:     arguments used to call viewer
# Document: document to show by viewer (actually goes as last argument in call string
# E.g. the following record:
# 'info': {BROWSER, 'mozilla', '-geometry 800x600', 'info.html'
# spawns the following external command:
# $BROWSER -geometry 800x600 info.html
# if $BROWSER is defined or
# firefox -geometry 800x600 info.html
# otherwise
HELP_INFO_TABLE = dict()

# I am not sure this will ever work on windows however I am defining both
# help structures for
if platform.system().lower() in ('windows', 'cygwin', 'nt'):
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDITOR',  'C:/Windows/notepad.exe',              '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'help.html')),
        'ref':      ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'help.html')),
        '?':        ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'help.html')),
        # Instead of digging registry to find adobe executable, we just run iexplore, it will call PDF viewer as needed
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'block.pdf'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'mainstreet.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'mainstreet.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'mainstreet.html')),
        'block':    ('ACROBAT', '/usr/bin/xdg-open', '',      os.path.join(PROGPATH, 'block.pdf'))}
################################################################################
# Main Dialog class implementing window functionality. Initialized in __main__()
class BringUpApp:

    # public member variable
    m_tkRoot = None         # Pointer to root window
    m_cmdEntry = None       # Member variable for command entry dialog
    m_switchText = None     # Member variable for switch data text output. Top text window
    m_leftText = None       # Member variable for left text window
    m_powerText = None      # Member variable for power status window
    m_rightText = None      # Member variable for right text window
    m_statusBar = None      # Status bar (actually a label entry)

    m_commandStack = list() # Trivial command stack implementation
    m_currCommandCount = -1  # Index of current command
    m_totalCommandCount = 0 # Count of all entered commands
    def __init__(self):
        '''
            Main constructor for TK application
        '''
        # Creating a Tk application
        self.m_tkRoot = Tk()
        # Sometimes it may fail. Just to catch the case.
        assert(self.m_tkRoot is not None)

        # Setting title to main window
        self.m_tkRoot.title(PROGTITLE)

        # Setting minimal allowable size for main window
        self.m_tkRoot.minsize(width = DEFAULT_MIN_H_SIZE, height = DEFAULT_MIN_V_SIZE)

        # Drawing dialog controls
        self.__CreateControls__()

        self.slotChoose()

        # Showing initial data in switch and measurement windows
        self.RefreshCommand()

        # Setting initial status in label which serves as status bar
        self.SetStatus('Ready', False)

        # Entering main loop
        self.m_tkRoot.mainloop()

    # __init__()
#===============================================================================
    def slotChoose(self):

        InstrSlot.setSlots('PHX_SDU', 'Seg1')

        d = slot_chooser_gui.SlotChooser(self.m_tkRoot,
                                         MainStreet_Overall.findSlots(),
                                         320, 220)

        if len(d.m_selSlot) == 0:
            tkinter.messagebox.showerror('Slot selection Error', "Slot.Instrument is not selected.")
            sys.exit(1)

        self.m_tkRoot.title(PROGTITLE + " - " + d.m_selSlot)
        assignReg, assignInstr = InstrSlot.setInstrument(d.m_selSlot, 'PHX_SDU', 'Seg1')
        MainStreet_Overall.Sdu_Reg  = assignReg
        MainStreet_Overall.instrSdu = assignInstr

#===============================================================================
    def RefreshSwitchData(self):
        '''
            Refresh the information about the switches (upper window)
        '''

        # Getting switch info together with placement data
        data, max_height, max_width = self.__GetSwitchInfo__()

        # Placing the information on switched text control
        self.__PlaceSwitchInfo__(data, max_height, max_width)

     # RefreshSwitchData(self)
#===============================================================================
    def __GetSwitchInfo__(self):
        '''
            Retrieve switch status information
        '''

        screen_data = list()
        max_width = 0
        max_height = 0

        for k in list(MainStreet_Overall.groupType.keys()):
            grp_name = MainStreet_Overall.groupType[k]


            grp_data = dict()

            grp_data['NAME'] = grp_name
            grp_data['WIDTH'] = len(grp_name)
            grp_data['HEIGHT'] = 2
            grp_data['DATA'] = list()
            grp_data['DATA'].append(grp_name)


            grp_switches = MainStreet_Overall.allSwitches.getGroupByName(grp_name)

            ##### next block prepares switch list for output
            #     in right order
            grpSwLst  = list(grp_switches.values())
            size = len(grpSwLst)
            switchNameLst = []
            for i in range(size) :
                for lst in grpSwLst :
                    if lst[1] == i :
                        switchNameLst.append(lst[0])
                        grpSwLst.remove(lst)
            #####

            for switch_name in switchNameLst:

                switch_status = 1
                switch_status_str = 'Open  '
                switch_text = ''

                kvalue = MainStreet_Overall.allSwitches.getNum(switch_name)
                if switch_name in MainStreet_Overall.allSwState:
                    switch_status = MainStreet_Overall.allSwState[switch_name][0]
                    if switch_status == 1:
                        switch_status_str = 'Closed'
                    switch_text = MainStreet_Overall.allSwState[switch_name][1]

                    nspaces = 13 - len(switch_name)
                    separator1 = str.center("", nspaces, " ")


                    nspaces = 6 - len(kvalue)
                    separator2 = str.center("", nspaces, " ")

                # do not output  K-value if first character is 'F'
                if kvalue[0] == 'F' :
                    kvalue = '  '

#                str_data = "%(sw)s%(sep1)s%(kn)s%(sep2)s%(val)s" % {'sw':switch_name, \
#                    'sep1':separator1, 'sep2':separator2, 'val':switch_status_str, 'kn':kvalue}
                str_data = "%(kn)s%(sep2)s%(val)s" % {'sw':switch_name, \
                    'sep2':separator2, 'val':switch_status_str, 'kn':kvalue}
                str_data_len = len(str_data)

                if str_data_len > grp_data['WIDTH']:
                    grp_data['WIDTH'] = str_data_len

                grp_data['DATA'].append(str_data)
            grp_data['HEIGHT'] = len(grp_data['DATA']) + 1
            if grp_data['HEIGHT'] > max_height:
                max_height = grp_data['HEIGHT']
            if grp_data['WIDTH'] > max_width:
                max_width = grp_data['WIDTH']

            screen_data.append(grp_data)

        return screen_data, max_height, max_width

    # __GetSwitchInfo__()
#===============================================================================
    def __PlaceSwitchInfo__(self, data, max_height, max_width):
        '''
            Places switch data on switch screen
        '''

        ngroups = len(data)

        # Formatting a matrix to printable one
        out_data = list()
       # for i in range(0, SWITCH_COL_CNT):
        #    out_data.append(list())

        # Filling placeholders to ease placement loop
        extra_columns = SWITCH_COL_CNT - (ngroups % SWITCH_COL_CNT)
        last_height = data[ngroups - 1]['HEIGHT']
        for i in range(0, extra_columns):
            place_holder = dict()
            place_holder['WIDTH'] = 1
            place_holder['HEIGHT'] = last_height
            place_holder['DATA'] = list()
            place_holder['NAME'] = '__bogus__'
            place_holder['DATA'].append("")
            data.append(place_holder)

        curr_height = 0

        for i in range(0, ngroups, SWITCH_COL_CNT):

            for j in range(0, SWITCH_COL_CNT):
                curr_index = i + j

                data[curr_index]['DATA'][0] = str.center(data[curr_index]['DATA'][0], max_width, " ")
                if data[curr_index]['NAME'] != '__bogus__':
                    data[curr_index]['DATA'].insert(1, str.center("", max_width, "-"))  #Draw a seperator line of '----'
                else:
                    data[curr_index]['DATA'].append(str.center("", max_width, " "))

                data[curr_index]['HEIGHT'] = len(data[curr_index]['DATA'])

                if j == 0:
                    curr_height = data[curr_index]['HEIGHT']

                for k in range(2, data[curr_index]['HEIGHT']):
                    data[curr_index]['DATA'][k] = str.ljust(data[curr_index]['DATA'][k], max_width, " ")

                more_lines = curr_height - data[curr_index]['HEIGHT']
                if more_lines > 0:
                    for k in range(0, more_lines):
                        data[curr_index]['DATA'].append(str.center("", max_width, " "))

                data[curr_index]['DATA'].append(str.center("", max_width, " "))
                data[curr_index]['HEIGHT'] = len(data[curr_index]['DATA'])


        for i in range(0, ngroups, SWITCH_COL_CNT):
            curr_height = data[i]['HEIGHT']
            for j in range(0, curr_height):
                curr_str = ''
                for k in range(0, SWITCH_COL_CNT):
                    curr_str = curr_str + data[i + k]['DATA'][j] + str.center(" ", SWITCH_COL_SEP, " ")
                out_data.append(curr_str)



        self.m_switchText.config(state = NORMAL)
        self.m_switchText.delete(1.0, END)
        self.m_switchText.insert(END, str.join('\n', out_data))
        self.m_switchText.config(state = DISABLED)
    # __PlaceSwitchInfo__()



#===========================================================================
    def CleanScreen(self, txtWnd):
        '''
        '''

        txtWnd.config(state = NORMAL)
        txtWnd.delete(1.0, END)
        txtWnd.config(state = DISABLED)

    # CleanScreen()

 #===========================================================================
    def AppendToScreen(self, txtWnd, text, tag = None):
        '''
        '''

        text = text + '\n'

        if tag is None:
            txtWnd.insert(END, text)
        else:
            txtWnd.insert(END, text, tag)

    # AppendToScreen()

#===========================================================================
    def PrintInfoTitleLine(self, txtWnd, text, textlen, tag):
        '''
        '''
        self.AppendToScreen(txtWnd, text, tag)
        txtWnd.tag_config(tag, background = TITLE_BGCOLOR, foreground = TITLE_FGCOLOR)

    # PrintInfoTitleLine()

#===========================================================================
    def GetModifiedStrByAligned(self, str_out, specified_width, aligned):
        '''
        aligned:
        0 - aligned by left
        1 - aligned by center
        2 - aligned by right
        '''

        if ( aligned == 0 ):
            return str.ljust(str_out, specified_width, ' ')
        else:
            if ( aligned == 1 ):
                return str.center(str_out, specified_width, ' ')
            else:
                return str.rjust(str_out, specified_width, ' ')

    # GetModifiedStrByAligned()
#===============================================================================
    def RefreshLeftWndData(self):
        '''
        '''
        # Cleaning current content
        self.CleanScreen(self.m_leftText)

        self.m_leftText.config(state = NORMAL)

        self.PrintTxtWndGroup(self.m_leftText, \
                              [['Timing Calibration Resource Selection', '']], \
                              0, MainStreet_Overall.TCalResource,   1)

        self.PrintTxtWndGroup(self.m_leftText, \
                              [['', '[CBIT0/1]', 'Data'], ['', 'Wr Data', 'readback']], \
                              0, MainStreet_Overall.CBits, 2)
        self.PrintTxtWndGroup(self.m_leftText, \
#                              [['[LBALL r w a d]' + ' '*10 + 'Analog Bus']], \
                              [['Analog Bus']], \
                              0, MainStreet_Overall.ABusResource, 2)

        self.PrintTxtWndGroup(self.m_leftText, \
                              [['Timing Vereification Resource Selection']], \
                              0, MainStreet_Overall.TVerResource)

        self.m_leftText.config(state = DISABLED)
    # RefreshLeftWndData(self)

#===============================================================================
    def GetTxtWndRowStr(self, desc, aligned, value1, value2):
        '''
        '''

        str_out = str.center('', DATA_FIELD_SHIFT, ' ')
        str_out = str_out + self.GetModifiedStrByAligned(desc, V_WND_DATA_FIELD_SET[0], aligned)
        str_out = str_out + str.center('', DATA_FIELD_SHIFT, ' ')
        str_out = str_out + str.ljust(value1, V_WND_DATA_FIELD_SET[1], ' ')
        str_out = str_out + str.center('', DATA_FIELD_SHIFT, ' ')
        str_out = str_out + str.ljust(value2, V_WND_DATA_FIELD_SET[2], ' ')

        return str_out

    # GetTxtWndRowStr()
#===============================================================================
    def PrintTxtWndGroup(self, mText, title = [], aligned = 0, grp = {}, blank_line = 0):
        '''
        '''

        if title != None:
            for line in title:
                global line_tag
                str_out = str.center('', DATA_FIELD_SHIFT, ' ')
                size = len(line)
                if ( size == 3 ):
                    str_out = str_out + self.GetModifiedStrByAligned(line[0], V_WND_DATA_FIELD_SET[0], aligned)
                    str_out = str_out + str.center('', DATA_FIELD_SHIFT, ' ')
                    str_out = str_out + str.ljust(line[1], V_WND_DATA_FIELD_SET[1], ' ')
                    str_out = str_out + str.center('', DATA_FIELD_SHIFT, ' ')
                    str_out = str_out + str.ljust(line[2], V_WND_DATA_FIELD_SET[2], ' ')
                else:
                    str_out = str_out + str.center(line[0], WND_DATA_FIELD_SIZE + DATA_FIELD_SHIFT*2, ' ')
                self.PrintInfoTitleLine(mText, str_out, len(str_out), 'right_wnd_tag' + str(line_tag))
                line_tag = line_tag + 1

        for i in list(grp.keys()):
            str_out = self.GetTxtWndRowStr(grp[i][1], aligned, grp[i][2], grp[i][3])
            self.AppendToScreen(mText, str_out)

        for i in range(0, blank_line):
            self.AppendToScreen(mText, '')

    # PrintTxtWndGroup()
#===============================================================================
    def RefreshPowerWndData(self):
        '''
        '''

        # Cleaning current content
        self.CleanScreen(self.m_powerText)

        self.m_powerText.config(state = NORMAL)

        self.PrintTxtWndGroup(self.m_powerText, [['[LBON] [LBOFF]', 'Ena/Stat', 'Voltage'],
                                    ['Load board Pwr', '', '']], 0,
                                    MainStreet_Overall.LoadBrdPwr, 1)


        self.m_rightText.config(state = DISABLED)

    # RefreshRightWndData(self)
#===============================================================================
    def RefreshRightWndData(self):
        '''
        '''

        # Cleaning current content
        self.CleanScreen(self.m_rightText)

        self.m_rightText.config(state = NORMAL)

        self.PrintTxtWndGroup(self.m_rightText, [['[LBCSRON] [LBCSROFF]', ' ', ' '],
                              ['Function', 'Status', 'Enable/Force']], 0,
                              MainStreet_Overall.LBCSR, 2)

        self.PrintTxtWndGroup(self.m_rightText, [['[GPIO]', ' ', ' ']], 0,
                              MainStreet_Overall.GPIO, 2)

        self.PrintTxtWndGroup(self.m_rightText, [['Finger Boards', 'Primary FB', 'Secondary FB']], 0,
                              MainStreet_Overall.GPIOSLOTS)

        self.m_rightText.config(state = DISABLED)

    # RefreshRightWndData(self)
#===============================================================================
    def RefreshData(self):
        self.RefreshSwitchData()
        self.RefreshPowerWndData()
        self.RefreshLeftWndData()
        self.RefreshRightWndData()

    # RefreshData(self)
#===============================================================================
    def RefreshCommand2(self):
        '''
            Handler for REFRESH button
        '''

        self.RefreshData()
        MainStreet_Overall.warningLst = []
        MainStreet_Overall.errorLst = []

    # RefreshCommand2
#===============================================================================
    def RefreshCommand(self):
        '''
            Handler for REFRESH button
        '''

        MainStreet_Overall.stateInit()
        self.RefreshData()
        MainStreet_Overall.warningLst = []
        MainStreet_Overall.errorLst = []

    # RefreshCommand
#===============================================================================
    def HelpCommand(self):
        '''
            Handler for HELP button
        '''

        self.CallExternalBrowser('help')

    # HelpCommand()
#===============================================================================
    def BlockCommand(self):
        '''
            Handler for BLOCK button
        '''
        return

        self.CallExternalBrowser('block')

    # BlockCommand
#===============================================================================
    def ExecuteCommand(self, line = ""):
        '''
            A local wrapper for command processing performed by BringUp module
        '''

        if (line == ''):
            return None, True, ''

         # replace comma by space. both comma and space can delimit the commands
        line = line.replace(',', ' ')

        # create a list of the strings
        line = line.upper()
        lineLst = line.split(' ')
        lineCmd = lineLst[0]
        isGeneral = True

        retVal = True

        # check - is a first string a standard command?
        #standardCmdLst = ('?', 'help', 'ref', 'block', 'A')
        standardCmdLst = ('A')
        for cmd in standardCmdLst :
            if cmd == lineCmd :
                # call standard command processor
                MainStreet_Overall.cmdStandard(cmd)
                isGeneral = False

        # input command is not standard
        # pass it general command processor
        if isGeneral :
            # replace command argument delimiters by ":"
            retLst = MainStreet_Overall.checkSpaceLst(lineLst)
            newLst = []
            for arg in retLst :
                isFound = False
                for cmd, val in list(MainStreet_Overall.alias.items()) :
                    if arg == cmd :
                        newLst.append(val)
                        isFound = True
                        break
                if isFound == False :
                    newLst.append(arg)
            #retVal = MainStreet_Overall.cmdGeneral(retLst,line)
            retVal = MainStreet_Overall.cmdGeneral(newLst,line)

        errLine = ''

        if len(MainStreet_Overall.errorLst) > 0:
            errLine = str.join(". ", MainStreet_Overall.errorLst).replace("ERROR:", "")
            MainStreet_Overall.errorLst = []

        warningLine = ''
        if len(MainStreet_Overall.warningLst) > 0:
            warningLine = str.join(". ", MainStreet_Overall.warningLst)
            MainStreet_Overall.warningLst = []

        return isGeneral, retVal, line, errLine, warningLine



    # ExecuteCommand()
#===============================================================================
    def ShowAliases(self):
        '''
        '''
        return

        adlg = show_text_dlg.TextViewer(MainStreet_Overall.alias, True, 320, 200)

    # ShowAliases()
#===============================================================================
    def ProcessCommand(self, line = ""):
        '''
            Wrapper for command processor part
        '''

        line.rstrip()
        line.lstrip()

        if line == "" :
            return

        cmd_type, cmd_status, cmd, errLine, warningLine = self.ExecuteCommand(line)

        self.m_commandStack.append(line)
        self.m_totalCommandCount = len(self.m_commandStack)

        # Empty commands are ignored
        if cmd_type is None:
            return

        if cmd_status == False:
            self.SetStatus(errLine, True)
            #tkMessageBox.showerror("Input Error", "Invalid command:\n"+cmd)
            self.RefreshCommand2()
            return

        if warningLine != '' :
            #self.SetStatus(warningLine, True)
            self.SetStatus('Command OK: ' + cmd +'.  ***' +warningLine +'***', True)
            self.RefreshCommand2()
            return

        if cmd_type == False:
            if cmd == 'A':
                self.ShowAliases()
            else:
                self.CallExternalBrowser(cmd)
                self.SetStatus('Command OK: ' + cmd , False)
            self.RefreshCommand2()
            return
        else:
            # So something and call refesh string (to be implemented)
            self.SetStatus('Command OK: ' + cmd, False)
            self.RefreshCommand2()


    # ProcessCommand()
#===============================================================================
    def UpArrow(self, ev):
        '''
        '''

        # Nothing to do if no commands in stack
        if self.m_totalCommandCount == 0:
            return

        # If we already have reached the stack then do nothing
        if self.m_currCommandCount >= self.m_totalCommandCount:
            return

        self.m_currCommandCount = self.m_currCommandCount + 1
        self.m_cmdEntry.delete(0, END)
        self.m_cmdEntry.insert(0, self.m_commandStack[self.m_totalCommandCount - self.m_currCommandCount - 1])

    # UpArrow()
#===============================================================================
    def DownArrow(self, ev):
        '''
        '''
        # Nothing to do if no commands in stack
        if self.m_totalCommandCount == 0:
            return

        # If we already have reached the stack then do nothing
        if self.m_currCommandCount < 0:
            return

        self.m_currCommandCount = self.m_currCommandCount - 1
        self.m_cmdEntry.delete(0, END)
        if self.m_currCommandCount < self.m_totalCommandCount and self.m_currCommandCount >= 0:
            self.m_cmdEntry.insert(0, self.m_commandStack[self.m_totalCommandCount - self.m_currCommandCount - 1])

    # DownArrow()
#===============================================================================
    def EnterCommand(self, ev):
        '''
            Handler for Enter pressed event
        '''

        cmd = self.m_cmdEntry.get()
        self.m_cmdEntry.delete(0, END)
        self.ProcessCommand(cmd)

    # EnterCommand()
#===============================================================================
    def MeasureCommand(self):
        '''
        '''
        return

        self.ProcessCommand('measure V')


    # MeasureCommand()
#===============================================================================
    def RunCommand(self):
        '''
            Called when Run is clicked. processed a command using BringUp module
        '''

        self.ProcessCommand(self.m_cmdEntry.get())



    # RunCommand
#===============================================================================
    def CallExternalBrowser(self, cmd):
        '''
            Call external browser, on given file
        '''

        if (cmd in HELP_INFO_TABLE) == False:
            tkinter.messagebox.showerror('Data Error', "No info is associated with command " + cmd)
            return

        browser = HELP_INFO_TABLE[cmd][1]
        env_var = HELP_INFO_TABLE[cmd][0]
        if env_var in os.environ:
            browser = os.environ[env_var]

        args = HELP_INFO_TABLE[cmd][2]
        doc =  HELP_INFO_TABLE[cmd][3]

        if not os.path.exists(doc):
            tkinter.messagebox.showerror('Data Error', "File " + doc + " does not exist.")
            return

        cmd_str = "%(b)s %(a)s %(d)s" % {'b':browser, 'a':args, 'd':doc}


        try:
            #pid = os.spawnlp(os.P_NOWAIT, browser, args, doc)
            pid = subprocess.Popen([cmd_str], shell = True).pid
        except OSError as e:
            tkinter.messagebox.showerror('OS Error', "Executing command:\n" + cmd_str + "\n" + str(e))

        return

    # CallExternalBrowser
#===============================================================================
    def __CreateControls__(self):
        '''
            A private function which draws and places dialog components
        '''

        # Documentation on Tkinter (a Python interface to TK) is available here:
        # http://www.pythonware.com/library/tkinter/introduction/

        # Getting top level window for grid operations
        top = self.m_tkRoot.winfo_toplevel()
        top.rowconfigure(1, weight=1)
        top.rowconfigure(3, weight=1)
        top.rowconfigure(6, weight=1)
        top.columnconfigure(0, weight=1)
        top.columnconfigure(3, weight=1)

        # Initializing grid
        self.m_tkRoot.grid()

        self.m_tkRoot.rowconfigure(1, weight=1)
        self.m_tkRoot.rowconfigure(3, weight=1)
        self.m_tkRoot.rowconfigure(6, weight=1)
        self.m_tkRoot.columnconfigure(0, weight=1)
        self.m_tkRoot.columnconfigure(3, weight=1)

        #left_text_wnd_width = LEFT_WND_DATA_FIELD_SIZE + DATA_FIELD_SHIFT
        left_text_wnd_width = right_text_wnd_width = WND_DATA_FIELD_SIZE + 2*DATA_FIELD_SHIFT#80
        bottom_text_wnd_width = left_text_wnd_width + right_text_wnd_width

        # Relay Window
        relay_col_span = 2
#        Label(self.m_tkRoot, text = "TCal Relay Tree").grid(column = 0, row = 0, columnspan = 7, rowspan = 1)
        Label(self.m_tkRoot, text = "TCal Relay Tree").grid(column = 0, row = 0, columnspan = relay_col_span, rowspan = 1)

#        self.m_switchText = Text(self.m_tkRoot, bg = "white",  height = 7, width = bottom_text_wnd_width)
#        self.m_switchText.grid(row = 1 ,  column = 0, columnspan = 7, sticky = N+E+S+W )
        self.m_switchText = Text(self.m_tkRoot, bg = "white",  height = 7, width = 65)
        self.m_switchText.grid(row = 1 ,  column = 0, columnspan = relay_col_span, sticky = N+E+S+W )

        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_switchText.yview, orient = VERTICAL)
#        data_vscroll.grid(row = 1, column = 6, sticky = N+S)
        data_vscroll.grid(row = 1, column = 1, sticky = N+S)
        self.m_switchText.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)

        data_hscroll = Scrollbar(self.m_tkRoot, command = self.m_switchText.xview, orient = HORIZONTAL)
#        data_hscroll.grid(row = 2, column = 0, columnspan = 7, sticky = W+E)
        data_hscroll.grid(row = 2, column = 0, columnspan = relay_col_span, sticky = W+E)
        self.m_switchText.configure(xscrollcommand = data_hscroll.set)

        self.m_switchText.config(state = DISABLED)

        # Separator
#        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 3, column = 0, columnspan = 7)
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 3, column = 0, columnspan = relay_col_span)

        #=====================  
        # Power Status Window
        Label(self.m_tkRoot, text = "Power Status").grid(column = 3, row = 0, columnspan = 3, rowspan = 1)

        self.m_powerText = Text(self.m_tkRoot, bg = "white",  height = 12,  width = 60)
        self.m_powerText.grid(row = 1,  column = 3, sticky = N+S+W, columnspan = 3)

#        Button(self.m_tkRoot, text = "MS Power", width = 6, command = self.RunCommand).grid(row = 0, column = 5, sticky=W)
#        Button(self.m_tkRoot, text = "Reset FB Power", width = 6, command = self.RunCommand).grid(row = 1, column = 5, sticky=W)


        #=====================  
        # Left Text Window
        self.m_leftText = Text(self.m_tkRoot, bg = "white",  height = 40,  width = left_text_wnd_width)
        self.m_leftText.grid(row = 3 ,  column = 0, sticky = N+E+S+W, columnspan = 2)

        left_vscroll = Scrollbar(self.m_tkRoot, command = self.m_leftText.yview, orient = VERTICAL)
        left_vscroll.grid(row = 3, column = 2, sticky = N+S)
        self.m_leftText.configure(yscrollcommand = left_vscroll.set, state = DISABLED, wrap = NONE)

        left_hscroll = Scrollbar(self.m_tkRoot, command = self.m_leftText.xview, orient = HORIZONTAL)
        left_hscroll.grid(row = 4, column = 0, sticky = W+E, columnspan = 2)
        self.m_leftText.configure(xscrollcommand = left_hscroll.set)

        self.m_leftText.config(state = DISABLED)


        # Right Text Window
        self.m_rightText = Text(self.m_tkRoot, bg = "white",  height = 40, width = right_text_wnd_width)
        self.m_rightText.grid(row = 3 ,  column = 3, sticky = N+E+S+W, columnspan = 3 )

        right_vscroll = Scrollbar(self.m_tkRoot, command = self.m_rightText.yview, orient = VERTICAL)
        right_vscroll.grid(row = 3, column = 6, sticky = N+S)
        self.m_rightText.configure(yscrollcommand = right_vscroll.set, state = DISABLED, wrap = NONE)

        right_hscroll = Scrollbar(self.m_tkRoot, command = self.m_rightText.xview, orient = HORIZONTAL)
        right_hscroll.grid(row = 4, column = 3, sticky = W+E, columnspan = 3)
        self.m_rightText.configure(xscrollcommand = right_hscroll.set)

        self.m_rightText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 6, column = 0, columnspan = 7)

        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 7, column = 0, columnspan = 3, sticky = E+W)

        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 7, column = 3, sticky=W)

        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 7, column = 3, sticky = E)
        Button(self.m_tkRoot, text = "Block", width = 6, command = self.BlockCommand).grid(row = 7, column = 5, sticky=W)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 8, column = 0, columnspan = 4)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 9, column = 0, sticky=W)
        Label(self.m_tkRoot, width = 4, text = ' ').grid(row = 9, column = 4)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.m_tkRoot.destroy).grid(row = 9, column = 5, sticky=E)

        self.m_statusBar = Label(self.m_tkRoot)
        self.m_statusBar.configure(anchor = W)
        self.m_statusBar.grid(row = 11, column = 0, columnspan = 7, sticky = E+W)

    # __CreateControls__()
#===============================================================================
    def SetStatus(self, line = '', is_error = False):
        '''
            Set value to status string
        '''

        # Common messages are shown in black, error messages are shown in red
        fgcolor = 'black'
        if is_error == True:
            fgcolor = 'red'

        # Setting text color to label control
        self.m_statusBar.configure(fg = fgcolor)

        # Setting text for label control
        self.m_statusBar['text'] = line

    # SetStatus()
#===============================================================================
# End of BringUpApp class
################################################################################
if __name__ == "__main__":
    # Checking for python version
    curr_python_ver_maj = float(re.search('^\s*(\d+\.\d+)', sys.version).group(0))
    if (curr_python_ver_maj < PYTHON_VERSION_REQUIRED):
        errmsg = "%(p)s: Error: Python version %(av).1f is older than required version %(pv).1f. Exiting.\n" % {'p':PROGNAME, 'av':curr_python_ver_maj, 'pv': PYTHON_VERSION_REQUIRED}
        sys.stdout.write(errmsg)
        sys.exit(1)

    # Subprocess is used to spawn external processes. It's a replacement for oldish
    # os.spawn??. This module is available in Python 2.6 and later
    import subprocess

    # Initializing instance of BringUpApp class. Main loop will be
    # called from its consrtuctor
    tkApp = BringUpApp()

    # No exit code is needed, since exit will be called from mainloop when
    # window is closed. However just to keep the style:
    sys.exit(0)
################################################################################

