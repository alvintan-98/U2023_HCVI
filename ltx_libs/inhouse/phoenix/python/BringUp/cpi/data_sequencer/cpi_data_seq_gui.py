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
PROGTITLE = "CPI DATA SEQUENCER" + ' ' + PROGVER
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
# CPIN Data Sequencer Parser
import cpidataseq_pars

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
        'help':     ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'help.html')),
        # Instead of digging registry to find adobe executable, we just run iexplore, it will call PDF viewer as needed
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'block.pdf'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'data_seq.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'block.pdf'))}
################################################################################# Importing base class for dialog

# Delimiters and width data for fine printing the data
ARG_NUM_LEN = 4
DESC_LEN1 = 36
DESC_LEN2 = 60
DESC_LEN3 = 35
FIELD1_LEN = 12
FIELD2_LEN = 16
FIELD3_LEN = 16
FIELD4_LEN = 10
FIELD5_LEN = 17
DESC_ALIAS = 27

FIELD_SET1 = [ARG_NUM_LEN, DESC_LEN1, FIELD1_LEN, FIELD2_LEN, FIELD3_LEN, FIELD4_LEN]
#FIELD_SET2 = [0, DESC_LEN2, FIELD5_LEN, FIELD5_LEN]
FIELD_SET2 = [0, DESC_LEN3, FIELD5_LEN, FIELD5_LEN]
FIELD_SET_ALIAS1 = [ARG_NUM_LEN, DESC_ALIAS, DESC_LEN1, FIELD1_LEN, FIELD2_LEN, FIELD3_LEN, FIELD4_LEN]
FIELD_SET_ALIAS2 = [0, DESC_ALIAS, DESC_LEN3, FIELD4_LEN, FIELD4_LEN]

DATA_FIELD_SET = [

    12,16,12,12,20,20,10,20,20 #10,10,10,12,14,10,16
]


TITLE_LEN1 = ARG_NUM_LEN + DESC_LEN1 + FIELD1_LEN + FIELD2_LEN + FIELD3_LEN
TITLE_LEN2 = DESC_LEN2 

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
################################################################################# Monitor class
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

            if cpidataseq_pars.cpidataseq.isArmed() == False:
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
        cpidataseq_pars.GUImode = True
        cpidataseq_pars.cpidataseq.GUImode = True

        #cpidataseq_pars.cpidataseq.refreshDataScreen()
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

        #self.RefreshCommand()

        #Setting initial status in label which serves as status bar

        #if init_status == True:
        #    self.SetStatus('Ready', False)

        # Entering main loop
        self.m_tkRoot.mainloop()

    # __init__()

    def findSlots(self) :

        retLst = []
        for lst in list(InstrSlot.slotIdName.values()) :
            if  (("SDU3" not in lst[1]) & ("VTREF" not in lst[1])) : # Skip SDU3 and VTREF they are covered under VBP in DMDxV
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
            if self.m_loopObject.isAlive():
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
    def UpdateLeftScreen(self):
        '''
        '''

        # Taking the screen to write-able mode
        self.m_leftText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_leftText)

        title = str.center('CPI DATA SEQUENCER', TITLE_LEN2, ' ')
        self.PrintInfoTitleLine(title, TITLE_LEN2, 'title1', self.m_leftText, True)
        self.PrintInfoAliasData(self.m_leftText, cpidataseq_pars.cpidataseq.dataSeqScrn[1], FIELD_SET_ALIAS2, False)
        self.AppendToScreen('\n', self.m_leftText, None)

        title = str.center('MEMORY LOCATION', TITLE_LEN2, ' ')
        self.PrintInfoTitleLine(title, TITLE_LEN2, 'title2', self.m_leftText, True)
        self.PrintInfoAliasData(self.m_leftText, cpidataseq_pars.cpidataseq.dataSeqScrn[2], FIELD_SET_ALIAS2, False)
        self.AppendToScreen('\n', self.m_leftText, None)

        title = str.center('CONTROL', TITLE_LEN2, ' ')
        self.PrintInfoTitleLine(title, TITLE_LEN2, 'title4', self.m_leftText, True)
        self.PrintInfoAliasData(self.m_leftText, cpidataseq_pars.cpidataseq.dataSeqScrn[4], FIELD_SET_ALIAS2, False)
        self.AppendToScreen('\n', self.m_leftText, None)

        title = str.center('OPCODE COMMANDS and OPERANDS', TITLE_LEN2, ' ')
        self.PrintInfoTitleLine(title, TITLE_LEN2, 'title5', self.m_leftText, True)
        self.PrintInfoAliasData(self.m_leftText, cpidataseq_pars.cpidataseq.dataSeqScrn[5], FIELD_SET_ALIAS2, False)
        self.AppendToScreen('\n', self.m_leftText, None)

        self.m_leftText.config(state = DISABLED)


    # UpdateLeftScreen()
    #===========================================================================
    def UpdateRightScreen(self):
        '''
        '''

        self.m_rightText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_rightText)

        title = str.center('CPI DATA SEQUENCER STATUS', TITLE_LEN2, ' ')
        self.PrintInfoTitleLine(title, TITLE_LEN2, 'title3', self.m_rightText, True)
        self.PrintInfoData(self.m_rightText, cpidataseq_pars.cpidataseq.dataSeqScrn[3], FIELD_SET2, False)
        self.AppendToScreen('\n', self.m_rightText, None)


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
        for i in cpidataseq_pars.cpidataseq.dataSeqMemScrn:
            data = i.memlist()
            tag = None
            is_header = False

            if data[1] == '1':
                tag = 'capt' + str(line_tag)
                is_header = True
            self.PrintTableRow(self.m_dataText, data, is_header, tag)
            line_tag = line_tag + 1

        self.m_dataText.yview(0)

        self.m_dataText.config(state = DISABLED)
        self.m_dataText2.tag_add('region', str(float(0)), str(float(cpidataseq_pars.cpidataseq.BLK_SIZE/2)))
        self.m_dataText.tag_config('region', foreground='white')
        self.m_dataText.tag_config('region', background='black')
        

    # UpdateDataTable()
    #===========================================================================
    def UpdateDataTable2(self):
        '''
        '''

        self.m_dataText2.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_dataText2)

        region_vals = []  # list which tracks line numbers of changed MFIFO data

        line_tag = 1
        mismatch = 0
        for i in cpidataseq_pars.cpidataseq.mfifoMemScrn:
            data = i.memlist()
            if len(cpidataseq_pars.cpidataseq.mfifoMemScrn_prev) != 0:
               j = cpidataseq_pars.cpidataseq.mfifoMemScrn_prev[line_tag-1]
               data_prev = j.memlist()
               if mismatch == 0 and data_prev != data:
                   region_vals.append(line_tag)
                   mismatch = 1
               elif mismatch and data_prev == data:
                   region_vals.append(line_tag)
                   mismatch = 0
            
            tag = None
            is_header = False

            if data[1] == '1':
                tag = 'capt' + str(line_tag)
                is_header = True
            self.PrintTableRow(self.m_dataText2, data, is_header, tag)
            line_tag = line_tag + 1

        self.m_dataText2.yview(cpidataseq_pars.cpidataseq.mfifoDispStartPos)

        self.m_dataText2.config(state = DISABLED)

        for i in range(0,len(region_vals),2):
            '''
            startPos = region_vals[i] 
            endPos   = region_vals[i+1]
            '''
            startPos = region_vals[i-1] 
            endPos   = region_vals[i]
            self.m_dataText2.tag_add('region', str(float(startPos)), str(float(endPos)))
            
        self.m_dataText2.tag_config('region', foreground='white')
        self.m_dataText2.tag_config('region', background='black')


    # UpdateDataTable2()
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

        cpidataseq_pars.cpidataseq.refreshDataScreen()
        self.RefreshData()

        if (mon_status):
            self.StartMonitor()

    # RefreshCommand()
    #===========================================================================
    def RefreshData(self, full = True):
        '''
        '''
        #cpin_ipp_opa_parser.cpin_ipp_opa.refresh()
        self.UpdateLeftScreen()
        self.UpdateRightScreen()

        if full == True:
            self.UpdateDataTable()
            self.UpdateDataTable2()

    # RefreshData()
    #===========================================================================
    def SetSlot(self, initial=False):
        '''
        '''
        slot = self.slotChoose(initial)
        if slot == -1:
            return

        self.StopMonitor()
        init_status = cpidataseq_pars.cpidataseq.setSlot(slot)
        if init_status == True:
            self.SetStatus('Ready', False)

        self.RefreshCommand()

    # SetSlot()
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
    #===========================================================================
    def ProcessCommand(self, cmd, add_to_stack = True):
        '''
        '''

        if cmd == '':
            return

        full_refresh = True
        status = cpidataseq_pars.parse(cmd)
        if status == False:
            print("status = %s" % ( status))
            self.SetStatus(cpidataseq_pars.getLastError(), True)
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
            ['     ', '  ', '********************', ' Data Sequencer Memory (DSQ_MEM) ', '********************', ' ', '        ', '          '],
            ['   64-bit Addr',  'Cmd Name', 'Cmd Opc', 'Reg Addr', 'Extr Addr', 'Field Value', 'LD/LE', 'Cond', 'Addr Macro']
            ]



        title_tag = 1
        for title_line in title_templ:
            self.PrintTableRow(text_ctrl, title_line, True, 'title' + str(title_tag))
            title_tag = title_tag + 1


        text_ctrl.config(state = DISABLED)


    # __DrowDataHeader__()
    #===========================================================================
    def __DrowDataHeader2__(self, text_ctrl):
        '''
        '''

        text_ctrl.config(state = NORMAL)

        title_templ = [
            ['',  '', '', '********************', '******* MFIFO *******', '*********************', '', '', ''],
            ['   64-bit Addr',  'Cmd Name', 'Cmd Opc', 'Reg Addr', 'Data/Offset', 'RTC Count', 'LE', 'Cond', 'Addr Macro']
            ]



        title_tag = 1
        for title_line in title_templ:
            self.PrintTableRow(text_ctrl, title_line, True, 'title' + str(title_tag))
            title_tag = title_tag + 1


        text_ctrl.config(state = DISABLED)


    # __DrowDataHeader2__()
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
        self.m_leftText = Text(self.m_tkRoot, bg = "white",  height = 10,  width = 87) # w=87
        self.m_leftText.grid(row = 0, column = 0, sticky = N+E+S+W, columnspan = 3)

        left_vscroll = Scrollbar(self.m_tkRoot, command = self.m_leftText.yview, orient = VERTICAL)
        left_vscroll.grid(row = 0, column = 2, sticky = N+S)
        self.m_leftText.configure(yscrollcommand = left_vscroll.set, state = DISABLED, wrap = NONE)

        left_hscroll = Scrollbar(self.m_tkRoot, command = self.m_leftText.xview, orient = HORIZONTAL)
        left_hscroll.grid(row = 1, column = 0, sticky = W+E, columnspan = 3)
        self.m_leftText.configure(xscrollcommand = left_hscroll.set)

        self.m_leftText.config(state = DISABLED)


        # Right Text Window
        self.m_rightText = Text(self.m_tkRoot, bg = "white",  height = 10, width = 72)
        self.m_rightText.grid(row = 0, column = 3, sticky = N+E+S+W, columnspan = 3)

        right_vscroll = Scrollbar(self.m_tkRoot, command = self.m_rightText.yview, orient = VERTICAL)
        right_vscroll.grid(row = 0, column = 6, sticky = N+S)
        self.m_rightText.configure(yscrollcommand = right_vscroll.set, state = DISABLED, wrap = NONE)

        right_hscroll = Scrollbar(self.m_tkRoot, command = self.m_rightText.xview, orient = HORIZONTAL)
        right_hscroll.grid(row = 1, column = 3, sticky = W+E, columnspan = 3)
        self.m_rightText.configure(xscrollcommand = right_hscroll.set)

        self.m_rightText.config(state = DISABLED)


        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 2, column = 2)


        self.m_hdrText = Text(self.m_tkRoot, bg = "grey", height = 2, width = 80)
        self.m_hdrText.grid(row = 3, column = 0, columnspan = 7, sticky = E+W)
        self.__DrowDataHeader__(self.m_hdrText)

        # Data Text Window (DS Memory Window)
        self.m_dataText = Text(self.m_tkRoot, bg = "white",  height = 15, width = 80)
        self.m_dataText.grid(row = 4 ,  column = 0, columnspan = 7, sticky = N+E+S+W )

        data_vscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.yview, orient = VERTICAL)
        data_vscroll.grid(row = 4, column = 6, sticky = N+S)
        self.m_dataText.configure(yscrollcommand = data_vscroll.set, state = DISABLED, wrap = NONE)

        data_hscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.xview, orient = HORIZONTAL)
        data_hscroll.grid(row = 5, column = 0, columnspan = 7, sticky = W+E)
        self.m_dataText.configure(xscrollcommand = data_hscroll.set)

        self.m_dataText.config(state = DISABLED)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 2, column = 2)


        self.m_hdrText2 = Text(self.m_tkRoot, bg = "grey", height = 2, width = 80)
        self.m_hdrText2.grid(row = 6, column = 0, columnspan = 7, sticky = E+W)
        self.__DrowDataHeader2__(self.m_hdrText2)

        # Data Text Window (MFifo Window)
        self.m_dataText2 = Text(self.m_tkRoot, bg = "white",  height = 15, width = 80)
        self.m_dataText2.grid(row = 7 ,  column = 0, columnspan = 7, sticky = N+E+S+W )

        data2_vscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText2.yview, orient = VERTICAL)
        data2_vscroll.grid(row = 7, column = 6, sticky = N+S)
        self.m_dataText2.configure(yscrollcommand = data2_vscroll.set, state = DISABLED, wrap = NONE)

        data2_hscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText2.xview, orient = HORIZONTAL)
        data2_hscroll.grid(row = 8, column = 0, columnspan = 7, sticky = W+E)
        self.m_dataText2.configure(xscrollcommand = data2_hscroll.set)

        self.m_dataText2.config(state = DISABLED)


        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 9, column = 0, columnspan = 7)

        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 9, column = 0, columnspan = 5, sticky = E+W)

        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)

        Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand).grid(row = 9, column = 5, sticky=E)

        # Separator
        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 10, column = 0, columnspan = 4)

        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 11, column = 0, sticky=W)
        Button(self.m_tkRoot, text = "Slot", width = 6, command = self.SetSlot).grid(row = 11, column = 3, sticky = E)
        Button(self.m_tkRoot, text = "Refresh", width = 6, command = self.RefreshCommand).grid(row = 11, column = 4, sticky = E)
        #Label(self.m_tkRoot, width = 4, text = ' ').grid(row = 11, column = 4)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 11, column = 5, sticky=E)
        Button(self.m_tkRoot, text = "Load File", width = 6, command = self.LoadFile).grid(row = 11, column = 1, sticky=E)

        Label(self.m_tkRoot, width = 2, text = ' ').grid(row = 12, column = 0, columnspan = 7)

        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 14, column = 0, columnspan = 7, sticky = E+W)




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
