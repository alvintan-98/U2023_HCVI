#!/usr/bin/python3
################################################################################
# Including TK staff
from tkinter import *
import tkinter.messagebox
import tkinter.font
################################################################################
# Other staff to import
import sys
import os.path
import string
import string
import re
import platform
################################################################################
# Loading BringUp staff
import THCTL_Overall
################################################################################
# Global variables
PROGNAME = os.path.basename(sys.argv[0])
PROGVER = "0.1"
PROGTITLE = "THCTL Overall Tool" + ' ' + PROGVER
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
SWITCH_COL_CNT = 5 # Number of columns in switch window
GENERAL_COL_SEP = 4 # Spaces between columns for measurements table
# The minimal size window can resized to
DEFAULT_MIN_H_SIZE = 640
DEFAULT_MIN_V_SIZE = 480
################################################################################
# Structure to keep help-alike commands along with browser and document to show
# Variable: an environment variable which points to appropriate viewer
# Default:  viwer to call by default when variable is not set
# Args:     arguments used to call viewer
# Document: document to show by viewer (actually goes as last argument in call string
# E.g. the following record:
# 'info': {BROWSER, 'mozulla', '-geometry 800x600', 'info.html'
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
        # Instead of digging registry to find adobe executable, we just run iexplore, it will call PDF viewer as needed
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'block.pdf'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'thctl_overall.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'thctl_overall.html')),
        'block':    ('ACROBAT', '/usr/bin/xdg-open', '',      os.path.join(PROGPATH, 'block.pdf'))}
################################################################################
# Main Dialog class implementing window functionality. Initialized in __main__()
class BringUpApp:

    # public member variable
    m_tkRoot = None         # Pointer to root window
    m_cmdEntry = None       # Member variable for command entry dialog

    m_tmuText = None
    m_clkText = None
    m_tmsText = None
    m_fanText = None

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

        InstrSlot.setSlots('PHX_THCTL', 'Seg2')

        d = slot_chooser_gui.SlotChooser(self.m_tkRoot,
                                         THCTL_Overall.findSlots(),
                                         250, 150)

        if len(d.m_selSlot) == 0:
            tkinter.messagebox.showerror('Slot selection Error', "Slot.Instrument is not selected.")
            sys.exit(1)
        str = PROGTITLE + " - " + d.m_selSlot
        self.m_tkRoot.title(str)
        assignReg, assignInstr = InstrSlot.setInstrument(d.m_selSlot, 'PHX_THCTL', 'Seg2')
        THCTL_Overall.Thctl_Reg  = assignReg
        THCTL_Overall.instrThctl = assignInstr

#===============================================================================

    def ShowAliases(self):
        '''
        '''

        adlg = show_text_dlg.TextViewer(THCTL_Overall.alias, True, 320, 200)

    # ShowAliases()
#===============================================================================
    def RefreshTmpData(self):
        '''
        '''

        self.__PrintData__(self.__GetPrePrintData__(THCTL_Overall.TMPState), self.m_tmpText, False)

    # RefreshTmuData()
#===============================================================================
    def RefreshFanData(self):
        '''
        '''

        self.__PrintData__(self.__GetPrePrintData__(THCTL_Overall.FANState), self.m_fanText)

    # RefreshFanData()
#===============================================================================
    def RefreshClkData(self):
        '''
        '''

        self.__PrintData__(self.__GetPrePrintData__(THCTL_Overall.CLKState), self.m_clkText)

    # RefreshClkData()
#===============================================================================
    def RefreshTmuData(self):
        '''
        '''

        self.__PrintData__(self.__GetPrePrintData__(THCTL_Overall.TMUState), self.m_tmuText)


    # RefreshTmuData()
#===============================================================================
    def __PrintData__(self, pp_data, ctrl_ref, has_alias = True):
        '''
        '''

        str_out = ''

        max_name_len = pp_data["MAXNAMELEN"]
        max_val_len = pp_data["MAXVALLEN"]
        max_alias_len = 0
        if (has_alias):
            max_alias_len = pp_data["MAXALIASLEN"]



        if max_name_len < len('Description'):
            max_name_len = len('Description')

        if has_alias:
            if max_alias_len < len('Alias'):
                max_alias_len = len('Alias')

        if max_val_len < len('Value'):
            max_val_len = len('Value')

        str_max_len =  max_name_len + GENERAL_COL_SEP + max_val_len
        if has_alias:
            str_max_len = max_alias_len + GENERAL_COL_SEP + str_max_len

        sep = str.center('', GENERAL_COL_SEP, ' ')

        if has_alias:
            str_out = str.center('Alias', max_alias_len, ' ') + sep

        str_out = str_out + str.center('Description', max_name_len, ' ') + sep + str.center('Value', max_val_len, ' ') + '\n'

        str_out = str_out + str.center('', str_max_len, '=') + '\n'


        ids = list(pp_data["DATA"].keys())
        ids.sort()

        for i in ids:
            name = str.ljust(pp_data["DATA"][i][0], max_name_len, " ")
            val =  str.ljust(pp_data["DATA"][i][1], max_val_len,  " ")

            alias = ''
            if has_alias:
                alias = str.ljust(pp_data["DATA"][i][2], max_alias_len, " ")
                str_out = str_out + alias + sep

            str_out = str_out + name + sep + val + "\n"



        ctrl_ref.config(state = NORMAL)
        ctrl_ref.delete(1.0, END)
        ctrl_ref.insert(END, str_out)
        ctrl_ref.config(state = DISABLED)


    # __PrintData__()
#===============================================================================
    def __GetPrePrintData__(self, data):
        '''
        '''


        s_data = dict()

        s_data["MAXNAMELEN"] = 0
        s_data["MAXVALLEN"] = 0
        s_data["MAXALIASLEN"] = 0
        s_data["DATA"] = dict()

        for t in list(data.keys()):
            ord = data[t][0]
            val = data[t][1]
            alias = data[t][2]

            s_data["DATA"][ord] = list()
            s_data["DATA"][ord].append(t)
            s_data["DATA"][ord].append(val)
            s_data["DATA"][ord].append(alias)

            nlen = len(t)
            if (nlen > s_data["MAXNAMELEN"]):
                s_data["MAXNAMELEN"] = nlen

            vlen = len(val)
            if (vlen > s_data["MAXVALLEN"]):
                s_data["MAXVALLEN"] = vlen

            alen = len(alias)
            if (alen > s_data["MAXALIASLEN"]):
                s_data["MAXALIASLEN"] = alen


        return s_data

    # __GetPrePrintData__()
#===============================================================================
    def RefreshScreen(self):
        '''
        '''

        self.RefreshTmuData()
        self.RefreshFanData()
        self.RefreshClkData()
        self.RefreshTmpData()

    # RefreshScreen()
#===============================================================================
    def RefreshCommand(self):
        '''
            Handler for REFRESH button
        '''


        if THCTL_Overall.processTHCTL:
            THCTL_Overall.stateInit()


        self.RefreshScreen()

        #self.RefreshSwitchData()
        #self.RefreshGeneralData()

    # RefreshCommand()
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
    def ExecuteCommand(self, line):
        """
        """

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
        errStr = '';

        # check - is a first string a standard command?
        standardCmdLst = ( 'A',  'REF', 'BLOCK')
        for cmd in standardCmdLst :
            if cmd == lineCmd :
                # call standard command processor
                THCTL_Overall.cmdStandard(cmd)
                isGeneral = False

        # input command is not standard
        # pass it general command processor
        if isGeneral :
            # replace command argument delimiters by ":"
            retLst = THCTL_Overall.checkSpaceLst(lineLst)

            newLst = []
            for arg in retLst :
                isFound = False
                for cmd, val in list(THCTL_Overall.alias.items()) :
                    if arg == cmd :
                        newLst.append(val)
                        isFound = True
                        break
                if isFound == False :
                    newLst.append(arg)

            retVal = THCTL_Overall.cmdGeneral(newLst, line)
            if not retVal:
                for err in THCTL_Overall.errorLst:
                    errStr = errStr + ' ' + err;
                THCTL_Overall.errorLst = []

        return isGeneral, retVal, line, errStr


    # ExecuteCommand()
#===============================================================================
    def ProcessCommand(self, line = ""):
        '''
            Wrapper for command processor part
        '''

        line.rstrip()
        line.lstrip()

        cmd_type, cmd_status, cmd, errLine = self.ExecuteCommand(line)

        self.m_commandStack.append(line)
        self.m_totalCommandCount = len(self.m_commandStack)

        # Empty commands are ignored
        if cmd_type is None:
            return

        if cmd_status == False:
            self.SetStatus(errLine, True)
            #tkMessageBox.showerror("Input Error", "Invalid command:\n"+cmd)
            return

        if cmd_type == False:
            if cmd == 'A':
                self.ShowAliases()
            else:
                self.CallExternalBrowser(cmd)
                self.SetStatus('Command OK: ' + cmd , False)
            return
        else:
            # So something and call refesh string (to be implemented)
            self.SetStatus('Command OK: ' + cmd, False)
            self.RefreshScreen()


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
        if cmd == "" :
            return
        self.m_cmdEntry.delete(0, END)
        self.ProcessCommand(cmd)




    # EnterCommand()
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
        '''

        top = self.m_tkRoot.winfo_toplevel()
        top.rowconfigure(1, weight=1)
        top.rowconfigure(5, weight=1)
        top.columnconfigure(1, weight=1)
        top.columnconfigure(7, weight=1)

        self.m_tkRoot.grid()
        self.m_tkRoot.rowconfigure(1, weight=1)
        self.m_tkRoot.rowconfigure(5, weight=1)
        self.m_tkRoot.columnconfigure(1, weight=1)
        self.m_tkRoot.columnconfigure(7, weight=1)

        self.m_tkRoot.option_add("*Label.Font", 'Helvetica -12 bold')

        #self.m_tkRoot.grid_slaves(row = 0, column = 1)
        #self.m_tkRoot.grid_slaves(row = 0, column = 3)
        #self.m_tkRoot.grid_slaves(row = 1, column = 1)
        #self.m_tkRoot.grid_slaves(row = 1, column = 3)

        Label(self.m_tkRoot, text = "TMU Control").grid(column = 0, row = 0, columnspan=3)
        Label(self.m_tkRoot, text = "Fan Control").grid(column = 7, row = 0, columnspan=4)

        self.m_tmuText = Text(self.m_tkRoot, bg = "white",  height = 14, width=40)
        self.m_tmuText.grid(column = 1, row = 1, columnspan=2, sticky = N+E+S+W )
        switch_vscroll = Scrollbar(self.m_tkRoot, command = self.m_tmuText.yview, orient = VERTICAL)
        switch_vscroll.grid(column = 3, row = 1, sticky = N+S, rowspan=2)
        self.m_tmuText.configure(yscrollcommand = switch_vscroll.set, state = DISABLED, wrap = NONE)


        switch_hscroll = Scrollbar(self.m_tkRoot, command = self.m_tmuText.xview, orient = HORIZONTAL)
        switch_hscroll.grid(column = 1, columnspan=2, row = 2, sticky = S+W+E)
        self.m_tmuText.configure(xscrollcommand = switch_hscroll.set)


        self.m_fanText = Text(self.m_tkRoot, bg = "white",  height = 14, width=40)
        self.m_fanText.grid(column = 7, row = 1, columnspan=3, sticky = N+E+S+W )
        switch_vscroll = Scrollbar(self.m_tkRoot, command = self.m_fanText.yview, orient = VERTICAL)
        switch_vscroll.grid(column = 10, row = 1, sticky = N+S, rowspan=2)
        self.m_fanText.configure(yscrollcommand = switch_vscroll.set, state = DISABLED, wrap = NONE)


        switch_hscroll = Scrollbar(self.m_tkRoot, command = self.m_fanText.xview, orient = HORIZONTAL)
        switch_hscroll.grid(column = 7, row = 2, columnspan=3, sticky = W+E)
        self.m_fanText.configure(xscrollcommand = switch_hscroll.set)

        #Label(self.m_tkRoot, width = 4, height = 1).grid(column = 0, row = 3, columnspan = 8, sticky=S)


        iFont = tkinter.font.Font(family = 'Helvetica', size=-10, weight = tkinter.font.BOLD)

        Label(self.m_tkRoot, text = "Clk Control").grid(column = 0, row = 3, columnspan = 3, sticky=S)
        Label(self.m_tkRoot, text = "Tmp Control").grid(column = 6, row = 3, columnspan = 4, sticky=S)
        Label(self.m_tkRoot, text = "CLKREF50  valid only if CLK1074=10743741824", font = iFont).grid(column = 0, row = 4, columnspan = 3, sticky=S)



        self.m_clkText = Text(self.m_tkRoot, bg = "white",  height = 14, width=40)
        self.m_clkText.grid(column = 1, row = 5, columnspan=2, sticky = N+E+S+W )
        switch_vscroll = Scrollbar(self.m_tkRoot, command = self.m_clkText.yview, orient = VERTICAL)
        switch_vscroll.grid(column = 3, row = 5, sticky = N+S, rowspan=2)
        self.m_clkText.configure(yscrollcommand = switch_vscroll.set, state = DISABLED, wrap = NONE)

        switch_hscroll = Scrollbar(self.m_tkRoot, command = self.m_clkText.xview, orient = HORIZONTAL)
        switch_hscroll.grid(column = 1, row = 6, columnspan=2, sticky = W+E)
        self.m_clkText.configure(xscrollcommand = switch_hscroll.set)

        self.m_tmpText = Text(self.m_tkRoot, bg = "white",  height = 14, width=40)
        self.m_tmpText.grid(column = 7, row = 5, columnspan=3, sticky = N+E+S+W )
        switch_vscroll = Scrollbar(self.m_tkRoot, command = self.m_tmpText.yview, orient = VERTICAL)
        switch_vscroll.grid(column = 10, row = 5, sticky = N+S, rowspan=2)
        self.m_tmpText.configure(yscrollcommand = switch_vscroll.set, state = DISABLED, wrap = NONE)

        switch_hscroll = Scrollbar(self.m_tkRoot, command = self.m_tmpText.xview, orient = HORIZONTAL)
        switch_hscroll.grid(column = 7, row = 6, columnspan=3, sticky = S+W+E)
        self.m_tmpText.configure(xscrollcommand = switch_hscroll.set)



        Label(self.m_tkRoot, width = 4).grid(column = 0, row = 7, columnspan = 8, rowspan = 1)

        #Label(self.m_tkRoot, text = "Cmd:", width=4).grid(column = 1, row = 9, sticky=E)
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white", width=40)
        self.m_cmdEntry.grid(column = 1, row = 9, sticky = E+W, columnspan=2)
        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width=6, command = self.RunCommand).grid(column = 2, row = 9, sticky=W)
        Label(self.m_tkRoot, width = 4).grid(column = 3, row = 9, sticky=W)



        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(column = 7, row = 9, sticky=W)

        Button(self.m_tkRoot, text = "Block", width = 6, command = self.BlockCommand).grid(column = 9, row = 9, sticky=E)

        #Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(column = 8, row = 9, sticky = W)

        #Button(self.m_tkRoot, text = "Exit", width = 4, command = self.m_tkRoot.destroy).grid(column = 10, row = 9, sticky = E)

        Label(self.m_tkRoot, width = 4).grid(column = 0, row = 10, columnspan = 9, rowspan = 1)
        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(column = 1, row = 11, sticky = W)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.m_tkRoot.destroy).grid(column = 9, row = 11, sticky = E)

        Label(self.m_tkRoot, width = 4).grid(column = 0, row = 12, columnspan = 9, rowspan = 1)



        self.m_statusBar = Label(self.m_tkRoot)
        self.m_statusBar.configure(anchor = W)


        # Label which serves as a status bar
        self.m_statusBar.grid(column = 1, row = 13, sticky=E+W, columnspan=9)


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

