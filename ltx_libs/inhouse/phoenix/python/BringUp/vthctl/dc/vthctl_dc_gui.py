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
import VTHCTL_DC
################################################################################
################################################################################
# Global variables
PROGNAME = os.path.basename(sys.argv[0])
PROGVER = "0.1"
PROGTITLE = "VTHC BackPlane DC Tool" + ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
################################################################################
UTIL_PATH = os.path.abspath(PROGPATH + "/../../utils")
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
GENERAL_COL_SEP = 4 # Spaces between columns for measurements table
DAC_COL_SEP = 14 # Spaces between columns for measurements table for DAC
# The minimal size window can resized to
DEFAULT_MIN_H_SIZE = 875
DEFAULT_MIN_V_SIZE = 800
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
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'vthctl_dc.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'vthctl_dc.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'vthctl_dc.html')),
        'block':    ('ACROBAT', '/usr/bin/xdg-open', '',      os.path.join(PROGPATH, 'block.pdf'))}
################################################################################
# Main Dialog class implementing window functionality. Initialized in __main__()
class BringUpApp:

    # public member variable
    m_tkRoot = None         # Pointer to root window
    m_cmdEntry = None       # Member variable for command entry dialog
    m_switchText = None     # Member variable for switch data text output
    m_generalText = None    # Member variable for general data text output
    m_statusBar = None      # Status bar (actually a label entry)
    m_switchData = None     # Entry point to switch data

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

        InstrSlot.setSlots('PHX_VBP', 'Seg2')

        d = slot_chooser_gui.SlotChooser(self.m_tkRoot,
                                         VTHCTL_DC.findSlots(),
                                         320, 220)

        if len(d.m_selSlot) == 0:
            tkinter.messagebox.showerror('Slot selection Error', "Slot.Instrument is not selected.")
            sys.exit(1)

        self.m_tkRoot.title(PROGTITLE + " - " + d.m_selSlot)
        assignReg, assignInstr = InstrSlot.setInstrument(d.m_selSlot, 'PHX_VBP', 'Seg2')
        VTHCTL_DC.VThctl_Reg  = assignReg
        VTHCTL_DC.instrThctl = assignInstr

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

        for k in list(VTHCTL_DC.groupType.keys()):
            grp_name = VTHCTL_DC.groupType[k]


            grp_data = dict()

            if grp_name == 'BlankGroup' :
                grp_data['NAME'] = '__bogus__'
            else :
                grp_data['NAME'] = grp_name
            
            grp_data['WIDTH'] = len(grp_name)
            grp_data['HEIGHT'] = 2
            grp_data['DATA'] = list()
            if grp_name == 'BlankGroup' :
                grp_data['DATA'].append('          ')
            else :
                grp_data['DATA'].append(grp_name)


            grp_switches = VTHCTL_DC.allSwitches.getGroupByName(grp_name)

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

                kvalue = VTHCTL_DC.allSwitches.getNum(switch_name)
                if switch_name in VTHCTL_DC.allSwState:
                    switch_status = VTHCTL_DC.allSwState[switch_name][0]
                    if switch_status == 1:
                        switch_status_str = 'Closed'
                    switch_text = VTHCTL_DC.allSwState[switch_name][1]

                    nspaces = 12 - len(switch_name)
                    separator1 = str.center("", nspaces, " ")


                    nspaces = 6 - len(kvalue)
                    separator2 = str.center("", nspaces, " ")

                # do not output  K-value if first character is 'F'
                if kvalue[0] == 'F' :
                    kvalue = '  '
                    
                if grp_name == 'BlankGroup' :
                    str_data ='                   '
                else :
                    str_data = "%(sw)s%(sep1)s%(kn)s%(sep2)s%(val)s" % {'sw':switch_name, \
                    'sep1':separator1, 'sep2':separator2, 'val':switch_status_str, 'kn':kvalue}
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


#===============================================================================
    def RefreshGeneralData(self):
        '''
            Refresh general information (lower window)
        '''

        data_list = list()

        max_desc_len = 0
        max_val_len = 0

        vlist = list(VTHCTL_DC.VIcommand.values())
        vlist.sort()
        VIc2 = dict()

        #Add header for display
        data_list.append(['Alias  Description    Value', '', ''])
        data_list.append(['---------------------------', '', ''])

        for i in vlist:
            for k in list(VTHCTL_DC.VIcommand.keys()):
                if VTHCTL_DC.VIcommand[k] == i:
                    VIc2[i] = k
                    continue

        for id in vlist:

            cm = VIc2[id]

            desc = VTHCTL_DC.VIdesc[id][2] + '     ' + VTHCTL_DC.VIdesc[id][0]
            aLias = VTHCTL_DC.VIdesc[id][2]

            need_float_hex = False
            need_DAC_hex = False

            if aLias in ('[MS] '):
                need_float_hex = True

            if aLias in ('[DAC]'):
                need_DAC_hex = True
            desc =  desc + ':'

            desc_len = len(desc)
            if desc_len > max_desc_len:
                max_desc_len = desc_len

            unit = VTHCTL_DC.VIdesc[id][1]

            val = VTHCTL_DC.VIvalue[id]

            hval = None
            if need_float_hex:
                hval = hex(int(round(((float(val) + 10.226) * 65535) / 20.452)))
                val = val + str.center('', GENERAL_COL_SEP, ' ') + hval

            if need_DAC_hex:
                hval = hex(int(val))
                val = val + str.center('', DAC_COL_SEP - len(val), ' ') + hval

            val_len = len(val)
            if val_len > max_val_len:
                max_val_len = val_len




            data_list.append([desc, val, unit])


        # Now formating the fields
        desc_col_width = GENERAL_COL_SEP + max_desc_len
        val_col_width = GENERAL_COL_SEP + max_val_len
        out_data = list()
        for l in data_list:
            d_str = str.ljust(l[0], desc_col_width, " ")
            v_str = str.ljust(l[1], val_col_width, " ")
            u_str = l[2]
            out_data.append(d_str + v_str + u_str)

        self.m_generalText.config(state = NORMAL)
        self.m_generalText.delete(1.0, END)
        self.m_generalText.insert(END, str.join('\n', out_data))
        self.m_generalText.config(state = DISABLED)




     # RefreshSwitchData(self)

#===============================================================================
    def RefreshCommand2(self):
        '''
            Handler for REFRESH button
        '''

        self.RefreshSwitchData()
        self.RefreshGeneralData()
        VTHCTL_DC.warningLst = []
        VTHCTL_DC.errorLst = []

    # RefreshCommand


#===============================================================================
    def RefreshCommand(self):
        '''
            Handler for REFRESH button
        '''

        VTHCTL_DC.stateInit()
        self.RefreshSwitchData()
        self.RefreshGeneralData()
        VTHCTL_DC.warningLst = []
        VTHCTL_DC.errorLst = []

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
                VTHCTL_DC.cmdStandard(cmd)
                isGeneral = False

        # input command is not standard
        # pass it general command processor
        if isGeneral :
            # replace command argument delimiters by ":"
            retLst = VTHCTL_DC.checkSpaceLst(lineLst)
            newLst = []
            for arg in retLst :
                isFound = False
                for cmd, val in list(VTHCTL_DC.alias.items()) :
                    if arg == cmd :
                        newLst.append(val)
                        isFound = True
                        break
                if isFound == False :
                    newLst.append(arg)
            #retVal = VTHCTL_DC.cmdGeneral(retLst,line)
            retVal = VTHCTL_DC.cmdGeneral(newLst,line)

        errLine = ''

        if len(VTHCTL_DC.errorLst) > 0:
            errLine = str.join(". ", VTHCTL_DC.errorLst).replace("ERROR:", "")
            VTHCTL_DC.errorLst = []

        warningLine = ''
        if len(VTHCTL_DC.warningLst) > 0:
            warningLine = str.join(". ", VTHCTL_DC.warningLst)
            VTHCTL_DC.warningLst = []

        return isGeneral, retVal, line, errLine, warningLine



    # ExecuteCommand()
#===============================================================================
    def ShowAliases(self):
        '''
        '''

        adlg = show_text_dlg.TextViewer(VTHCTL_DC.alias, True, 320, 200)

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

        # Attention: grid configuration should be applied to
        # top window which is NOT tk() application
        top = self.m_tkRoot.winfo_toplevel()
        top.rowconfigure(1, weight=1)
        top.rowconfigure(2, weight=1)
        top.rowconfigure(5, weight=1)
        top.rowconfigure(10, weight=1)
        top.columnconfigure(1, weight=1)

        # Attention: grid configuration should be defined for child windows
        # too to get correct resize propagation
        self.m_tkRoot.grid()
        self.m_tkRoot.rowconfigure(1, weight=1)
        self.m_tkRoot.rowconfigure(2, weight=1)
        self.m_tkRoot.rowconfigure(5, weight=1)
        self.m_tkRoot.rowconfigure(10, weight=1)
        self.m_tkRoot.columnconfigure(1, weight=1)

        # Propagation is defined for particular cells in grid
        self.m_tkRoot.grid_slaves(row = 1, column = 1)
        self.m_tkRoot.grid_slaves(row = 5, column = 1)
        self.m_tkRoot.grid_slaves(row = 7, column = 1)
        self.m_tkRoot.grid_slaves(row = 10, column = 1)

        ############## Create relay display window ##############
        Label(self.m_tkRoot, text = "Switches").grid(column = 0, row = 0, columnspan = 7, rowspan = 1)

        # Creating a horizontally and vertically scrolled text window
        self.m_switchText = Text(self.m_tkRoot, bg = "white",  height = 15)
        self.m_switchText.grid(column = 1, row = 1, columnspan = 6, rowspan = 2, sticky = N+E+S+W )

        switch_vscroll = Scrollbar(self.m_tkRoot, command = self.m_switchText.yview, orient = VERTICAL)
        switch_vscroll.grid(column = 7, row = 1, sticky = N+S, rowspan=2)
        self.m_switchText.configure(yscrollcommand = switch_vscroll.set, state = DISABLED, wrap = NONE)

        switch_hscroll = Scrollbar(self.m_tkRoot, command = self.m_switchText.xview, orient = HORIZONTAL)
        switch_hscroll.grid(column = 1, row = 2, sticky = S+W+E, columnspan = 7)
        self.m_switchText.configure(xscrollcommand = switch_hscroll.set)

        ############## Create measurements display window ##############
        Label(self.m_tkRoot, text = "Measurements").grid(column = 0, row = 3, columnspan = 6, rowspan = 1)

        # Creating a horizontally and vertically scrolled text window
        self.m_generalText = Text(self.m_tkRoot, bg = "white", height = 9)
        self.m_generalText.grid(column = 1, row = 4, columnspan = 6, rowspan = 2, sticky = N+E+S+W )

        general_vscroll = Scrollbar(self.m_tkRoot, command = self.m_generalText.yview, orient = VERTICAL)
        general_vscroll.grid(column = 7, row = 4, sticky = N+S, rowspan=2)
        self.m_generalText.configure(yscrollcommand = general_vscroll.set)

        general_hscroll = Scrollbar(self.m_tkRoot, command = self.m_generalText.xview, orient = HORIZONTAL)
        general_hscroll.grid(column = 1, row = 5, sticky = S+W+E, columnspan = 7)
        self.m_generalText.configure(xscrollcommand = general_hscroll.set, state = DISABLED, wrap = NONE)

        # This cell is used as a separator
        Label(self.m_tkRoot, width = 4).grid(column = 0, row = 6, columnspan = 7, rowspan = 1)

        ############## Command entry dialog ##############
        Label(self.m_tkRoot, text = "Cmd:", width=4).grid(column = 0, row = 7, sticky=E)
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(column = 1, row = 7, sticky = E+W)
        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        # Button set
        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(column = 2, row = 7, sticky=W)
        Label(self.m_tkRoot, width = 4).grid(column = 3, row = 7, sticky=W)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(column = 4, row = 7)
        Button(self.m_tkRoot, text = "Measure", width = 6, command = self.MeasureCommand).grid(column = 5, row = 7)
        Button(self.m_tkRoot, text = "Block", width = 6, command = self.BlockCommand).grid(column = 6, row = 7)

        # This cell is used as a separator
        Label(self.m_tkRoot, width = 4).grid(column = 0, row = 8, columnspan = 8, rowspan = 1)

        # Button set
        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(column = 1, row = 9, sticky = W)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.m_tkRoot.destroy).grid(column = 6, row = 9, sticky = E)

        # These cell is used as separators
        Label(self.m_tkRoot, width=4).grid(column = 7, row = 9, sticky=E, columnspan = 8)

        self.m_statusBar = Label(self.m_tkRoot)
        self.m_statusBar.configure(anchor = W)


        # Label which serves as a status bar
        self.m_statusBar.grid(column = 1, row = 10, sticky=E+W, columnspan=5)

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

