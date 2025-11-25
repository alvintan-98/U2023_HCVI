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
PROGTITLE = "CPI SEG Log Tool" + ' ' + PROGVER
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
# CPI Seg Log Parser
import cpiseglog_pars

# Importing base class for dialog
sys.path.append(UTIL_PATH)

import slot_chooser_gui
import InstrSlot


################################################################################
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
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'seg_log.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'block.pdf'))}
################################################################################

# Delimiters and width data for fine printing the data
ARG_NUM_LEN = 4
DESC_LEN1 = 36
DESC_LEN2 = 50
DESC_LEN3 = 44
FIELD1_LEN = 12
FIELD2_LEN = 16
FIELD3_LEN = 16
FIELD4_LEN = 10
FIELD5_LEN = 17
DESC_ALIAS = 7

FIELD_SET1 = [ARG_NUM_LEN, DESC_LEN1, FIELD1_LEN, FIELD2_LEN, FIELD3_LEN, FIELD4_LEN]
FIELD_SET2 = [0, DESC_LEN2, FIELD5_LEN, FIELD5_LEN]
FIELD_SET_ALIAS1 = [ARG_NUM_LEN, DESC_ALIAS, DESC_LEN3, FIELD1_LEN, FIELD2_LEN, FIELD3_LEN, FIELD4_LEN]
FIELD_SET_ALIAS2 = [0, DESC_ALIAS, DESC_LEN2, FIELD4_LEN, FIELD4_LEN]

DATA_FIELD_SET = [

    8,8,8,12,12,12,10,10,10,10,10,10,12,14,10,16
]


TITLE_LEN1 = ARG_NUM_LEN + DESC_LEN1 + FIELD1_LEN + FIELD2_LEN + FIELD3_LEN
TITLE_LEN2 = DESC_LEN2 + FIELD2_LEN

TITLE_BGCOLOR = "grey"
TITLE_FGCOLOR = "black"
################################################################################
ARM_MONITOR_TIMEOUT = 0.5
################################################################################
global monObject, tkApp, monActive, refreshDone

monObject = None
tkApp = None
monActive = False
refreshDone = False
################################################################################
# Monitor class
class ArmMonitor(threading.Thread):

    m_tkApp = None

    def __init__(self, tkApp):
        '''
        '''
        super(ArmMonitor, self).__init__()
        self._stop = threading.Event()

        self.m_tkApp = tkApp

    # __init__()

    def stop(self):
        '''
        '''

        self._stop.set()

    # stop()

    def is_stopped(self):
        '''
        '''

        return self._stop.isSet()

    # stopped()

    def run(self):
        '''
        '''

        needs_refresh = False

        while True:
            time.sleep(ARM_MONITOR_TIMEOUT)

            if self.is_stopped(): # command
                break

            if cpiseglog_pars.cpiseglog.isArmed() == False:
                needs_refresh = True
                break




        # End of the loop

        if needs_refresh:
            self.m_tkApp.RefreshData()


    # run()
# End ArmMonitor class implementation
################################################################################



################################################################################
# Main Application class implementation
class BringUpApp:

    m_tkRoot = None         # Root Window variable

    m_leftText = None       # Member variable for left text window
    m_rightText = None      # Member variable for right text window

    m_hdrText = None        # Header part for the data
    m_dataText = None      # Member variable for data table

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
        cpiseglog_pars.GUImode = True
        cpiseglog_pars.cpiseglog.GUImode = True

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

        # Entering main loop
        self.m_tkRoot.mainloop()




    # __init__()

    def findSlots(self) :

        retLst = []
        for lst in list(InstrSlot.slotIdName.values()) :
            if  (("SDU3" not in lst[1]) & ("VTREF" not in lst[1])) :# Skip SDU3 and VTREF they are covered under VBP in DMDxV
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

    #===========================================================================
    def IsMonitorRunning(self):
        '''
        '''

        if self.m_loopObject is not None:
            if self.m_loopObject.is_alive():
                return True

        return False

    # IsMonitorRunning()
    #===========================================================================
    def StartMonitor(self):
        '''
        '''

        time.sleep(0.3)

        # Monitor may already be running, if it is, then nothing to do
        self.StopMonitor()

        # At this point we know exactly that we need to launch a monitor thread
        self.m_loopObject = ArmMonitor(self)
        self.m_loopObject.start()


    # StartMonitor()
    #===========================================================================
    def StopMonitor(self):
        '''
        '''

        if self.IsMonitorRunning():
            self.m_loopObject.stop()
            self.m_loopObject.join(ARM_MONITOR_TIMEOUT)
        self.m_loopObject = None



    # StopMonitor()
    #===========================================================================
    def PrintInfoData(self, wref, data, field_set, has_num = False):
        '''
        '''

        for d in data:
            desc = d[0]
            values = d[1]

            #desc.lstrip(' ')

            num = ''

            if re.match('^\d+\s+', desc):
                num, desc = re.split('\s+', desc, 1)

            strout = ''
            if (num!=''):
                strout = str.ljust(num, field_set[0], ' ')
            strout =  strout + str.ljust(desc, field_set[1], ' ')



            set_ind = 2

            for v in values:
                if type(v) is not str:
                    v = str(v)

                #v.lstrip().rstrip()

                strout = strout + str.rjust(v, field_set[set_ind], ' ')
                set_ind = set_ind + 1

            strout = strout + '\n'

            self.AppendToScreen(strout, wref, None)

    # PrintInfoData()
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
            #if has_num:
            #    strout = str.ljust(num, field_set[0], ' ')
            strout =  strout + str.ljust(alias, field_set[1], ' ')

            if re.match('^\d+\s+', desc):
                num, desc = re.split('\s+', desc, 1)

            #if has_num:
            #    strout = str.ljust(num, field_set[0], ' ')
            strout =  strout + str.ljust(desc, field_set[2], ' ')



            set_ind = 3
            for v in values:
                if type(v) is not str:
                    v = str(v)

                #v.lstrip().rstrip()

                strout = strout + str.rjust(v, field_set[set_ind], ' ')
                set_ind = set_ind + 1

            strout = strout + '\n'

            self.AppendToScreen(strout, wref, None)

    # PrintInfoAliasData()
    #===========================================================================
    def PrintTabData(self, wref, data, has_num = False):
        '''
        '''

        datakeys = list(data.keys())
        datakeys.sort()

        for d in datakeys:

            strout = ''

            lmost = ''
            desc = ''
            lstart = 0
            if has_num:
                num = data[d][0]
                if type(num) is int:
                    num = str(num)
                lmost = str.ljust(num, ARG_NUM_LEN, ' ')
                desc = str.ljust(data[d][1], DESC_LEN, ' ')
                lstart = 2
            else:
                lmost = str.center('', ARG_NUM_LEN, ' ')
                desc  = str.ljust(data[d][0], DESC_LEN, ' ')
                lstart = 1

            strout = lmost + desc

            vlen = len(data[d])
            pnum = 2
            for i in range(lstart, vlen):
                t = data[d][i]
                if type(t) is not str:
                    t = str(t)

                t.lstrip(' ').rstrip(' ')

                curr_item = str.rjust(t, FIELD_SET[pnum], ' ')
                strout = strout + curr_item
                pnum = pnum + 1

            self.AppendToScreen(strout + '\n', wref, None)

    # PrintTabData()




    #===========================================================================
    def UpdateLeftScreen(self):
        '''
        '''

        # Taking the screen to write-able mode
        self.m_leftText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_leftText)

        title = str.ljust('', FIELD_SET1[0], ' ')
        title = str.center('Cpi Segment Log Memory', FIELD_SET1[1], ' ')
        self.PrintInfoTitleLine(title, FIELD_SET1[1], 'title1', self.m_leftText, True)

        self.PrintInfoAliasData(self.m_leftText, cpiseglog_pars.cpiseglog.segLogScrn[1], FIELD_SET_ALIAS1, False)
        self.AppendToScreen('\n', self.m_leftText, None)


        title = str.ljust('F#', FIELD_SET1[0], ' ')
        title = title + str.center('Store Cycle Filter', FIELD_SET1[1], ' ')
        title = title + str.rjust('[TVAL]', FIELD_SET1[2], ' ')
        self.PrintInfoTitleLine(title, FIELD_SET1[1], 'title2', self.m_leftText, True)

        self.PrintInfoData(self.m_leftText, cpiseglog_pars.cpiseglog.segLogScrn[2], FIELD_SET1, True)
        self.AppendToScreen('\n', self.m_leftText, None)


        title = str.ljust('F#', FIELD_SET1[0], ' ')
        title = title + str.center('Capture Trigger Field', FIELD_SET1[1], ' ')
        title = title + str.rjust('# of bits', FIELD_SET1[2], ' ')
        title = title + str.rjust('[TVAL]', FIELD_SET1[3], ' ')
        title = title + str.rjust('[TENA]', FIELD_SET1[4], ' ')
        self.PrintInfoTitleLine(title, TITLE_LEN1, 'title3', self.m_leftText, False)
        self.PrintInfoData(self.m_leftText, cpiseglog_pars.cpiseglog.segLogScrn[3], FIELD_SET1, True)
        self.AppendToScreen('\n', self.m_leftText, None)

        self.m_leftText.config(state = DISABLED)




    # UpdateLeftScreen()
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
    def UpdateRightScreen(self):
        '''
        '''

        self.m_rightText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_rightText)

        title = str.center('Trigger Control', TITLE_LEN2, ' ')
        self.PrintInfoTitleLine(title, TITLE_LEN2, 'title1', self.m_rightText, True)
        self.PrintInfoAliasData(self.m_rightText, cpiseglog_pars.cpiseglog.segLogScrn[4], FIELD_SET_ALIAS2, False)
        self.AppendToScreen('\n', self.m_rightText, None)

        title = str.center('Log mem locations', TITLE_LEN1, ' ')
        self.PrintInfoTitleLine(title, TITLE_LEN1, 'title4', self.m_rightText, True)
        self.PrintInfoAliasData(self.m_rightText, cpiseglog_pars.cpiseglog.segLogScrn[5], FIELD_SET_ALIAS2, False)
        self.AppendToScreen('\n', self.m_rightText, None)

        title = str.center('Segment Log Status regs. [RST] clears counters.', TITLE_LEN2, ' ')
        self.PrintInfoTitleLine(title, TITLE_LEN2, 'title2', self.m_rightText, True)
        self.PrintInfoData(self.m_rightText, cpiseglog_pars.cpiseglog.segLogScrn[6], FIELD_SET2, False)
        self.AppendToScreen('\n', self.m_rightText, None)
        self.PrintInfoData(self.m_rightText, cpiseglog_pars.cpiseglog.segLogScrn[7], FIELD_SET2, False)

        self.m_rightText.config(state = DISABLED)

    # UpdateRightScreen()
    #===========================================================================
    def PrintTableRow(self, wref, data, is_header = False, tag = None):
        '''
        '''

        nlen = len(data)

        str_out = str.center('', 8, ' ')

        for i in range(0, nlen):
            v = data[i]
            if type(v) is not str:
                v = str(v)

            str_out = str_out + str.rjust(v, DATA_FIELD_SET[i], ' ')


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

        line_tag = 1
        for i in cpiseglog_pars.cpiseglog.segLogMemScrn:
            data = i.memlist()
            tag = None
            is_header = False

            if data[1] == '1':
                tag = 'capt' + str(line_tag)
                is_header = True
            self.PrintTableRow(self.m_dataText, data, is_header, tag)
            line_tag = line_tag + 1

        self.m_dataText.yview(cpiseglog_pars.cpiseglog.logMemDispStartPos)

        self.m_dataText.config(state = DISABLED)

    # UpdateDataTable()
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

        mon_status = self.IsMonitorRunning()
        if (mon_status):
            self.StopMonitor()

        cpiseglog_pars.cpiseglog.refreshDataScreen()
        self.RefreshData()

        if (mon_status):
            self.StartMonitor()

    # RefreshCommand()
    #===========================================================================
    def RefreshData(self, full = True):
        '''
        '''
        #cpi_ipp_opa_parser.cpi_ipp_opa.refresh()
        self.UpdateLeftScreen()
        self.UpdateRightScreen()

        if full == True:
            self.UpdateDataTable()

    # RefreshData()
    #===========================================================================
    def SetSlot(self, initial=False):
        '''
        '''
        slot = self.slotChoose(initial)
        if slot == -1:
            return

        self.StopMonitor()
        init_status = cpiseglog_pars.cpiseglog.setSlot(slot)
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

        ncmd = cmd.upper()
        full_refresh = True

        if ncmd.find('ARM') == 0:
            t = re.split('\s+', ncmd)

            if len(t) != 2:
                self.SetStatus('ERROR: arm command requires one of 0,1, on,off as an argument.', True)
                return False
            if t[1] not in ('0', '1', 'OFF', 'ON'):
                self.SetStatus('ERROR: arm command has invalid argument', True)
                return True

            if t[1] in ('0', 'OFF'):
                self.StopMonitor()
            else:
                self.StartMonitor()
                full_refresh = False
        elif (ncmd.find('LOG') == 0):
            self.StopMonitor()


        status = cpiseglog_pars.parse(cmd)
        if status == False:
            self.SetStatus(cpiseglog_pars.getLastError(), True)
            return False
        else:
            if add_to_stack:
                self.AddCommandToStack(cmd)
                self.SetStatus('Command OK', False)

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

        self.StopMonitor()
        self.m_tkRoot.destroy()


    # ExitCommand()
    #===========================================================================
    def __DrowDataHeader__(self, text_ctrl):
        '''
        '''

        text_ctrl.config(state = NORMAL)

        title_templ = [
            [    '',     '',      '',       '',          '',  'Sub RTC',       '',       '',       '',     '',    '',     '', 'Resc/',     ''],
            [ 'Log', 'Trig',  'Comp',    'RTC',  'RTC[7:0]',    '[3:0]',    'Pg0', 'SegBus', 'RdData',  'Cmd',    '',     '',  'Func',     ''],
            ['Addr',  'met', 'Stamp', '[23:8]', '512nS lsb', '32nS lsb', 'On/off', 'On/Off',  'Error', 'Orig', 'Cmd', 'Lgth',  'Addr', 'Data']
            ]



        title_tag = 1
        for title_line in title_templ:
            self.PrintTableRow(text_ctrl, title_line, True, 'title' + str(title_tag))
            title_tag = title_tag + 1


        text_ctrl.config(state = DISABLED)


    # __DrowDataHeader__()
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

        # Left Text Window
        self.m_leftText = Text(self.m_tkRoot, bg = "white",  height = 15,  width = 87)
        self.m_leftText.grid(row = 0 ,  column = 0, sticky = N+E+S+W, columnspan = 2)

        left_vscroll = Scrollbar(self.m_tkRoot, command = self.m_leftText.yview, orient = VERTICAL)
        left_vscroll.grid(row = 0, column = 2, sticky = N+S)
        self.m_leftText.configure(yscrollcommand = left_vscroll.set, state = DISABLED, wrap = NONE)

        left_hscroll = Scrollbar(self.m_tkRoot, command = self.m_leftText.xview, orient = HORIZONTAL)
        left_hscroll.grid(row = 1, column = 0, sticky = W+E, columnspan = 2)
        self.m_leftText.configure(xscrollcommand = left_hscroll.set)

        self.m_leftText.config(state = DISABLED)


        # Right Text Window
        self.m_rightText = Text(self.m_tkRoot, bg = "white",  height = 15, width = 72)
        self.m_rightText.grid(row = 0 ,  column = 3, sticky = N+E+S+W, columnspan = 3 )

        right_vscroll = Scrollbar(self.m_tkRoot, command = self.m_rightText.yview, orient = VERTICAL)
        right_vscroll.grid(row = 0, column = 6, sticky = N+S)
        self.m_rightText.configure(yscrollcommand = right_vscroll.set, state = DISABLED, wrap = NONE)

        right_hscroll = Scrollbar(self.m_tkRoot, command = self.m_rightText.xview, orient = HORIZONTAL)
        right_hscroll.grid(row = 1, column = 3, sticky = W+E, columnspan = 3)
        self.m_rightText.configure(xscrollcommand = right_hscroll.set)

        self.m_rightText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 2, column = 2)


        self.m_hdrText = Text(self.m_tkRoot, bg = "grey", height = 3, width = 130)
        self.m_hdrText.grid(row = 3, column = 0, columnspan = 7, sticky = E+W)
        self.__DrowDataHeader__(self.m_hdrText)

        # Data Text Window
        self.m_dataText = Text(self.m_tkRoot, bg = "white",  height = 32, width = 130)
        self.m_dataText.grid(row = 4 ,  column = 0, columnspan = 7, sticky = N+E+S+W )

        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.yview, orient = VERTICAL)
        data_vscroll.grid(row = 4, column = 6, sticky = N+S)
        self.m_dataText.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)

        data_hscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.xview, orient = HORIZONTAL)
        data_hscroll.grid(row = 5, column = 0, columnspan = 7, sticky = W+E)
        self.m_dataText.configure(xscrollcommand = data_hscroll.set)

        self.m_dataText.config(state = DISABLED)



                # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 6, column = 0, columnspan = 7)

        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 7, column = 0, columnspan = 5, sticky = E+W)

        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 7, column = 5, sticky=E)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 8, column = 0, columnspan = 4)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 9, column = 0, sticky=W)
        Button(self.m_tkRoot, text = "Slot", width = 6, command = self.SetSlot).grid(row = 9, column = 3, sticky = E)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 9, column = 4, sticky = E)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 9, column = 5, sticky=E)

        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 10, column = 0, columnspan = 7)

        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 11, column = 0, columnspan = 7, sticky = E+W)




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

