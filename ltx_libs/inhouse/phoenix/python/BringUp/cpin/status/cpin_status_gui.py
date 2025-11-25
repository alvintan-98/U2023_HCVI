#!/usr/bin/python3
################################################################################
# Including TK staff
from tkinter import *
import tkinter.messagebox
# Including general staff
import sys
import os.path
import string
import re
import platform
################################################################################
# This is supported Python version to check for
PYTHON_VERSION_REQUIRED = 3.0

# Global definitions
PROGNAME = os.path.basename(sys.argv[0])
PROGVER = "0.1"
PROGTITLE = "CPIN Status Tool" + ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../../utils")

# Importing base class for dialog
sys.path.append(UTIL_PATH)


# Window related globals
DEFAULT_MIN_H_SIZE = 880
DEFAULT_MIN_V_SIZE = 350

# Help related information (to control calling external help files)
HELP_INFO_TABLE = dict()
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
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'status.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'status.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'status.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'block.pdf'))}
################################################################################
# Importing back-end module here
import cpin_status_parser
cpin_status_parser.GUImode = True

import slot_chooser_gui
import InstrSlot

################################################################################
#                           TK Application Class
################################################################################
class BringUpApp:
    #===========================================================================
    # Member variables
    m_tkRoot = None         # Variable for root window

    m_cmdEntry = None       # Variable for command entry widget
    m_dataText = None        # Variable for output screen
    m_statBar = None           # Label used as status bar

    m_commandStack = dict()     # Command stack for up/down arrows
    m_currCmd = -1              # Current command in stack pointer

    #===========================================================================
    # Methods
    def __init__(self):
        '''
            Main constructor for TK Application
        '''

        # Tk application
        self.m_tkRoot = Tk()
        assert(self.m_tkRoot is not None)

        # Setting title to main window
        self.m_tkRoot.title(PROGTITLE)

        # Setting minimal allowable size for main window
        self.m_tkRoot.minsize(width = DEFAULT_MIN_H_SIZE, height = DEFAULT_MIN_V_SIZE)


        # Drawing controls
        self.__CreateControls__()

        self.SetSlot(True)

        # Setting initial status in label which serves as status bar
        self.SetStatus('Ready', False)

        # Entering main loop
        self.m_tkRoot.mainloop()

    # __init__()
    #===========================================================================
    def RefreshData(self):
        '''
            Reread screen content
        '''

        VIdesc = cpin_status_parser.VIdesc
        VIcommand = cpin_status_parser.VIcommand
        VIvalue = cpin_status_parser.VIvalue
        VIerr = cpin_status_parser.VIerr
        VIsel = cpin_status_parser.cpin_status.selectedInstrumentInfo

        string_arr = list()

        # Main part of the screen
        info_ids = list()
        err_ids = list()

        for id in list(VIdesc.keys()):
            if id in VIerr:
                err_ids.append(id)
            else:
                info_ids.append(id)

        info_ids.sort()
        err_ids.sort()

        curr_slot = str.ljust(VIsel, 71, ' ')
        seg0str = str.center('Seg 0', 16, ' ')
        seg1str = str.center('Seg 1', 16, ' ')
        seg2str = str.center('Seg 2', 16, ' ')

        alias = str.center('Alias', 7, ' ')
        dscr  = str.center('Description', 64, ' ')
        val  = str.center('Value', 48, ' ')

        string_arr.append(alias + dscr + val)
        string_arr.append(str.center('', 119, '-'))

        string_arr.append(curr_slot + seg0str + seg1str + seg2str)

        string_arr.append(str.center('', 119, '='))

        for id in info_ids:
            seg0, seg1, seg2 = VIvalue[id]

            descstr = str.ljust(VIdesc[id], 71, ' ')
            seg0str = str.rjust(seg0, 16, ' ')
            seg1str = str.rjust(seg1, 16, ' ')
            seg2str = str.rjust(seg2, 16, ' ')

            string_arr.append(descstr + seg0str + seg1str + seg2str)

        string_arr.append(str.center('', 119, '='))
        string_arr.append(str.center('ERRORS', 119, ' '))
        string_arr.append(str.center('', 119, '='))

        for id in err_ids:
            seg0, seg1, seg2 = VIvalue[id]

            descstr = str.ljust(VIdesc[id], 71, ' ')
            seg0str = str.rjust(seg0, 16, ' ')
            seg1str = str.rjust(seg1, 16, ' ')
            seg2str = str.rjust(seg2, 16, ' ')

            string_arr.append(descstr + seg0str + seg1str + seg2str)

        self.UpdateScreen(string_arr)



    # RefreshData()

    def findSlots(self) :

        retLst = []
        for lst in list(InstrSlot.slotIdName.values()) :
            retLst.append(lst[0] + "." + lst[1])

        return retLst

    def slotChoose(self, initial):

        InstrSlot.setCpinSlots()
        InstrSlot.setVtmcSlots()

        d = slot_chooser_gui.SlotChooser(self.m_tkRoot, self.findSlots(),
                                         320, 220)

        if len(d.m_selSlot) == 0:
            if initial == True:
                tkinter.messagebox.showerror('Slot selection Error', "Slot.Instrument is not selected.")
                sys.exit(1)
            else:
                return -1

        self.m_tkRoot.title(PROGTITLE + " - " + d.m_selSlot)

        instr_name = d.m_selSlot.split('.')
        return InstrSlot.slotNameId[instr_name[0]]

    # SetSlot()
    #===========================================================================
    def SetSlot(self, initial=False):
        '''
        '''
        slot = self.slotChoose(initial)
        if slot == -1:
            return

        init_status = cpin_status_parser.cpin_status.setSlot(slot)
        if init_status == True:
            self.SetStatus('Ready', False)

        self.RefreshCommand()

    #===========================================================================
    # Main methods and procedures
    def ProcessCommand(self, cmd, add_to_stack = True):
        '''
        '''

        if cmd == '':
            return

        ncmd = cmd.upper()
        if ncmd.find('HELP') == 0:
            if self.HelpCommand() == True:
                if add_to_stack:
                    self.AddCommandToStack(cmd)
            return

        if ncmd.find('CLEAN') == 0:
            self.CleanScreen()
            self.SetStatus('Command OK', False)
            if add_to_stack:
                self.AddCommandToStack(cmd)
            return

        if ncmd.find('REFRESH') == 0:
            self.RefreshCommand()
            self.SetStatus('Command OK', False)
            if add_to_stack:
                self.AddCommandToStack(cmd)
            return


        status = cpin_status_parser.parse(cmd)

        if status == False:
            self.SetStatus(cpin_status_parser.ErrCurrent, True)
            return

        # Only successful commands are added to stack to be called again by arrows
        if add_to_stack:
            self.AddCommandToStack(cmd)

        # Updating strin
        self.RefreshData()

        if add_to_stack:
            self.SetStatus('Command OK', False)

        return


    # ProcessCommand()
    #===========================================================================
    def AddCommandToStack(self, cmd):
        '''
        '''

        curr_pos  = len(list(self.m_commandStack.keys()))
        self.m_commandStack[curr_pos] = cmd

    # AddCommandToStack()
    #===========================================================================
    def GetCommand(self):
        '''
        '''

        text = self.m_cmdEntry.get()
        return text.lstrip(' ').rstrip(' ')

    # GetCommand()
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
    def UpdateScreen(self, data = []):
        '''
        '''

        if len(data) == 0:
            return

        self.FillScreen(str.join('\n', data))

    # UpdateScreen()
    #===========================================================================
    def FillScreen(self, line = None):
        '''
        '''

        if line is None:
            return

        self.m_dataText.config(state = NORMAL)
        self.m_dataText.delete(1.0, END)
        self.m_dataText.insert(END, line)
        self.m_dataText.config(state = DISABLED)

    # FillScreen()
    #===========================================================================
    def CleanScreen(self):
        '''
        '''

        self.m_dataText.config(state = NORMAL)
        self.m_dataText.delete(1.0, END)
        self.m_dataText.config(state = DISABLED)


    # CleanScreen()
    #===========================================================================
    def __CreateControls__(self):
        '''
            Draw and initialize dialog widgets
        '''
        # Getting top level window for grid operations
        top = self.m_tkRoot.winfo_toplevel()
        top.rowconfigure(0, weight=1)
        top.columnconfigure(0, weight=1)
        top.columnconfigure(4, weight=1)

        # Initializing grid
        self.m_tkRoot.grid()
        self.m_tkRoot.rowconfigure(0, weight=1)
        self.m_tkRoot.columnconfigure(0, weight=1)
        self.m_tkRoot.columnconfigure(4, weight=1)


        self.m_dataText = Text(self.m_tkRoot, bg = "white",  height = 20)
        self.m_dataText.grid(row = 0 ,  column = 0, columnspan = 7, sticky = N+E+S+W )

        switch_vscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.yview, orient = VERTICAL)
        switch_vscroll.grid(row = 0, column = 7, sticky = N+S)
        self.m_dataText.configure(yscrollcommand = switch_vscroll.set, state = DISABLED, wrap = NONE)

        switch_hscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.xview, orient = HORIZONTAL)
        switch_hscroll.grid(row = 1, column = 0, columnspan = 7, sticky = W+E)
        self.m_dataText.configure(xscrollcommand = switch_hscroll.set)


        # Separator line
        Label(self.m_tkRoot, width = 4).grid(row = 2, column = 0, columnspan = 7)

        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 3, column = 0, columnspan = 6, sticky = E+W)
        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 3, column = 6, sticky=W)

        # Separator line
        Label(self.m_tkRoot, width = 4).grid(row = 4, column = 0, columnspan = 6)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 5, column = 0, sticky=W)
        Label(self.m_tkRoot, width = 4).grid(row = 5, column = 1, columnspan = 2)
        #Label(self.m_tkRoot, width = 4).grid(row = 5, column = 2)
        Button(self.m_tkRoot, text = "Slot", width = 6, command = self.SetSlot).grid(row = 5, column = 4, sticky=E)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 5, column = 5, sticky=E)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 5, column = 6, sticky=E)

        Label(self.m_tkRoot, width = 4).grid(row = 6, column = 0, columnspan = 6)


        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 7, column = 0, sticky=E+W, columnspan=6)

    # __CreateControls__()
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
    # Event Handlers
    def RefreshCommand(self):
        '''
            Handler for Refresh button pressed event
        '''

        cpin_status_parser.refresh()
        self.RefreshData()

    # RefreshCommand()
    #===========================================================================
    def ExitCommand(self):
        '''
            Handler for Exit button pressed event
        '''

        self.m_tkRoot.destroy()

    # ExitCommand()
    #===========================================================================
    def HelpCommand(self):
        '''
        '''

        status = self.CallExternalBrowser('help')
        if status == False:
            self.SetStatus('ERROR: failed to show help data.', True)
        else:
            self.SetStatus('Command OK')


    # HelpCommand()
    #===========================================================================
    def RunCommand(self):
        '''
            Handler for Run button pressed event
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
    # Input/Output functions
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


# End of BringUpApp class
################################################################################
#                           M A I N  B L O C K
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
#                        E N D  O F  S C R I P T
################################################################################
