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
PROGVER = "0.2"
PROGTITLE = "CPI IPP OPA Tool" + ' ' + PROGVER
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
# CPI IPA OPA Parser
import cpi_ipp_opa_parser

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
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'block.pdf'))}
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'ipp_opa.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'ipp_opa.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'ipp_opa.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'block.pdf'))}
################################################################################
# Importing base class for dialog
sys.path.append(UTIL_PATH)
import slot_chooser_gui
import InstrSlot

# Delimiters and width data for fine printing the data
ARG_NUM_LEN = 6
DESC_LEN = 45
FIELD1_LEN = 10
FIELD2_LEN = 11
FIELD3_LEN = 11
FIELD4_LEN = 10

FIELD_SET = [ARG_NUM_LEN, DESC_LEN, FIELD1_LEN, FIELD2_LEN, FIELD3_LEN, FIELD4_LEN]

# RF - Row Format
RF_DATA_FIELD_LEFT_SHIFT = 10

RF_DATA_FIELD_SET = [

    10, 10, 10, 10, 10, 10, 12, 12, 12, 12, 10, 10

]

# RF/FD - Row Format for CPId
CPID_DATA_FIELD_SET = [

    10, 10, 10, 10, 12, 12, 12, 12, 10, 10

]

# FD - Formatted Display
FD_DATA_FIELD_LEFT_SHIFT = 10

FD_DATA_FIELD_SET = [

    10, 10, 10, 10, 10, 10, 10, 10, 12, 12, 10, 10, 7, 12

]


TITLE_LEN = ARG_NUM_LEN + DESC_LEN + FIELD1_LEN + FIELD2_LEN + FIELD3_LEN

TITLE_BGCOLOR = "grey"
TITLE_FGCOLOR = "black"

fnum_str = 'F#'
fnum_str_len = len(fnum_str)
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
        self._stopper = threading.Event()

        self.m_tkApp = tkApp

    # __init__()

    def stop(self):
        '''
        '''

        self._stopper.set()

    # stop()

    def is_stopped(self):
        '''
        '''

        return self._stopper.is_set()

    # stopped()

    def run(self):
        '''
        '''

        needs_refresh = False

        while True:
            time.sleep(ARM_MONITOR_TIMEOUT)

            if self.is_stopped(): # command
                break

            if cpi_ipp_opa_parser.cpi_ipp_opa.isArmed() == False:
                needs_refresh = True
                break




        # End of the loop

        if needs_refresh:
            self.m_tkApp.RefreshData(True)


    # run()
# End ArmMonitor class implementation
################################################################################



################################################################################
# Main Application class implementation
class BringUpApp:

    m_tkRoot = None         # Root Window variable

    m_leftText = None       # Member variable for left text window
    m_rightText = None      # Member variable for right text window

    m_mode = None

    m_hdrText = None        # Header part for the data
    m_dataText = None       # Member variable for data table
    m_dataVScroll = None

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
        cpi_ipp_opa_parser.GUImode = True
        cpi_ipp_opa_parser.cpi_ipp_opa.GUImode = True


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

        self.RefreshCommand()

        # Entering main loop
        self.m_tkRoot.mainloop()
    # __init__()
    #===========================================================================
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


        self.PrintInfoTitleLine('CPI Log Memory', TITLE_LEN, 'title1', self.m_leftText)
        slot_mem_data = cpi_ipp_opa_parser.cpi_ipp_opa.slot_mem_dict#getCpiLogMem()
        self.PrintTabData(self.m_leftText, slot_mem_data, True)
        self.AppendToScreen('\n', self.m_leftText, None)

        #self.PrintInfoTitleLine('Store Cycle Filter', TITLE_LEN, 'title2', self.m_leftText)
        capture_title = fnum_str + str.center('', ARG_NUM_LEN - fnum_str_len, ' ')
        capture_title = capture_title + str.center('Store Cycle Filter', DESC_LEN, ' ')
        capture_title = capture_title + str.rjust('bits', FIELD1_LEN, ' ')
        capture_title = capture_title + str.rjust('[TVAL]', FIELD2_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title2', self.m_leftText, FALSE)
        store_cycle_filter = cpi_ipp_opa_parser.cpi_ipp_opa.store_cycle_dict#getStoreCycleFilter()
        self.PrintTabData(self.m_leftText, store_cycle_filter, True)

        self.AppendToScreen('\n', self.m_leftText, None)

        # Capture Title formatting
        capture_title = fnum_str + str.center('', ARG_NUM_LEN - fnum_str_len, ' ')
        capture_title = capture_title + str.ljust('Capture Trigger Field (all packets)', DESC_LEN, ' ')
        capture_title = capture_title + str.rjust('# of', FIELD1_LEN, ' ')
        capture_title = capture_title + str.rjust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.rjust('', FIELD3_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_leftText, FALSE)

        capture_title = str.center('', ARG_NUM_LEN, ' ')
        capture_title = capture_title + str.ljust('', DESC_LEN, ' ')
        capture_title = capture_title + str.rjust('bits', FIELD1_LEN, ' ')
        capture_title = capture_title + str.rjust('[TVAL]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.rjust('[TENA]', FIELD3_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title4', self.m_leftText, FALSE)


        cap_trig = cpi_ipp_opa_parser.cpi_ipp_opa.capture_trig_dict#getCaptureTrgFld()
        self.PrintTabData(self.m_leftText, cap_trig, True)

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

        self.PrintInfoTitleLine('Trigger Control', TITLE_LEN, 'title1', self.m_rightText)
        trgc = cpi_ipp_opa_parser.cpi_ipp_opa.trigger_ctrl_dict#getTriggerControl()
        self.PrintTabData(self.m_rightText, trgc, True)

        self.AppendToScreen('\n', self.m_rightText, None)

        self.PrintInfoTitleLine('Log mem locations', TITLE_LEN, 'title2', self.m_rightText)
        logmem = cpi_ipp_opa_parser.cpi_ipp_opa.mem_location_dict#getMemLocation()
        self.PrintTabData(self.m_rightText, logmem, True)

        self.AppendToScreen('\n', self.m_rightText, None)

        # Capture Title formatting
        capture_title = fnum_str + str.center('', ARG_NUM_LEN - fnum_str_len, ' ')
        capture_title = capture_title + str.ljust('For W64,W32,R64,R32 pckts.', DESC_LEN, ' ')
        capture_title = capture_title + str.rjust('# of', FIELD1_LEN, ' ')
        capture_title = capture_title + str.rjust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.rjust('', FIELD3_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title3', self.m_rightText, FALSE)


        capture_title = str.center('', ARG_NUM_LEN, ' ')
        capture_title = capture_title + str.ljust('Share with fields 30-38.', DESC_LEN, ' ')
        capture_title = capture_title + str.rjust('bits', FIELD1_LEN, ' ')
        capture_title = capture_title + str.rjust('[TVAL]', FIELD2_LEN, ' ')
        capture_title = capture_title + str.rjust('[TENA]', FIELD3_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title4', self.m_rightText, FALSE)



        pckts = cpi_ipp_opa_parser.cpi_ipp_opa.wr_64_32_pckts_dict#getW6432Pckts()
        self.PrintTabData(self.m_rightText, pckts, True)
        self.AppendToScreen('\n', self.m_rightText, None)


        capture_title = fnum_str + str.center('', ARG_NUM_LEN - fnum_str_len, ' ')
        capture_title = capture_title + str.ljust('For CPLD/CPL packets. Share with fields 20-25', DESC_LEN, ' ')
        capture_title = capture_title + str.rjust('', FIELD1_LEN, ' ')
        capture_title = capture_title + str.rjust('', FIELD2_LEN, ' ')
        capture_title = capture_title + str.rjust('', FIELD3_LEN, ' ')
        self.PrintInfoTitleLine(capture_title, 0, 'title5', self.m_rightText, FALSE)

        pckts = cpi_ipp_opa_parser.cpi_ipp_opa.cpld_cpl_pckts_dict#getCPLDPckts()
        self.PrintTabData(self.m_rightText, pckts, True)
        self.AppendToScreen('\n', self.m_rightText, None)

        self.m_rightText.config(state = DISABLED)

    # UpdateRightScreen()
    #===========================================================================
    def UpdateDataTable(self, CurrPos = None):
        '''
        '''
        self.m_dataText.config(state = NORMAL)

        # Cleaning current content
        self.CleanScreen(self.m_hdrText)
        self.CleanScreen(self.m_dataText)
        
        if ("CPId" in cpi_ipp_opa_parser.cpi_ipp_opa.instrObj.listModules()):
            # --------- HEADER ----------
            if self.m_mode.get() == 'r':
                table_title = 'Raw Format'
                DATA_FIELD_LEFT_SHIFT = RF_DATA_FIELD_LEFT_SHIFT
                DATA_FIELD_SET = CPID_DATA_FIELD_SET
                title_templ = [
                    ['',     '',     '',        '',       '',    '',    '',    '',    '',      ''],
                    ['Log',  '',     'BAR',     'RTC',    '',    '',    '',    '',    '',      'Err'],
                    ['Addr', 'TPD',  '2 1 0',   '[19:0]', 'DW0', 'DW1', 'DW2', 'DW3', 'Trigd', 'Stat']
                    ]
            else:
                table_title = 'Formatted Display'
                DATA_FIELD_LEFT_SHIFT = FD_DATA_FIELD_LEFT_SHIFT
                DATA_FIELD_SET = CPID_DATA_FIELD_SET
                title_templ = [
                    ['',     '',     '',        '',       '',    '',    '',     '',       '',      ''],
                    ['Log',  '',     'BAR',     'RTC',    '',    '',    '',     '',       '',      'Err'],
                    ['Addr', 'TPD',  '2 1 0',   '[19:0]', 'Tag', 'Adr', 'Data', 'Length', 'Trigd', 'Stat']
                    ]
        else:
            # --------- HEADER ----------
            if self.m_mode.get() == 'r':
                table_title = 'Raw Format'
                DATA_FIELD_LEFT_SHIFT = RF_DATA_FIELD_LEFT_SHIFT
                DATA_FIELD_SET = RF_DATA_FIELD_SET
                title_templ = [
                    ['',     'TLP',  '',      '',    '',        '',       '',    '',    '',    '',    '',      ''],
                    ['Log',  'or',   'BAR',   '',    'RTC',     'RTC',    '',    '',    '',    '',    '',      'Err'],
                    ['Addr', 'CMPL', '2 1 0', 'ERR', '[19:11]', '[10:0]', 'DW0', 'DW1', 'DW2', 'DW3', 'Trigd', 'Stat']
                    ]
            else:
                table_title = 'Formatted Display'
                DATA_FIELD_LEFT_SHIFT = FD_DATA_FIELD_LEFT_SHIFT
                DATA_FIELD_SET = FD_DATA_FIELD_SET
                title_templ = [
                    ['',     'TLP',  '',      '',    '',        '',       '',    '',   '',      '',    '',       'ByteEn',  '',      'Err Stat'],
                    ['Log',  'or',   'BAR',   '',    'RTC',     'RTC',    '',    '',   'Upper', '',    '',       'ByteCnt', '',      'CPL Stat'],
                    ['Addr', 'CMPL', '2 1 0', 'ERR', '[19:11]', '[10:0]', 'Tag', 'EP', 'Adr',   'Adr', 'Length', 'MsgCode', 'Trigd', 'MSG Type']
                    ]
            
        rowSize = DATA_FIELD_LEFT_SHIFT
        for i in range(0, len(DATA_FIELD_SET)):
            rowSize = rowSize + DATA_FIELD_SET[i]
        str_out = str.center(table_title, rowSize, ' ')
        self.PrintInfoTitleLine(str_out, len(str_out), 'title0', self.m_hdrText, False)



        nlen = len(title_templ[0])
        title_tag = 1
        for title_line in title_templ:
            str_out = str.center('', DATA_FIELD_LEFT_SHIFT, ' ')
            for i in range(0, nlen):
                str_out = str_out + str.rjust(title_line[i], DATA_FIELD_SET[i], ' ')
            self.PrintInfoTitleLine(str_out, len(str_out), 'title' + str(title_tag), self.m_hdrText, False)
            title_tag = title_tag + 1

        # --------- HEADER ----------

        if self.m_mode.get() == 'r':
            memdata = cpi_ipp_opa_parser.cpi_ipp_opa.rf_mem_log_dict
        else:
            memdata = cpi_ipp_opa_parser.cpi_ipp_opa.fd_mem_log_dict

        datakeys = list(memdata.keys())
        datakeys.sort()

        for d in datakeys:
            va = memdata[d]

            ttype = va[1].upper()
            need_inverse = False
            if ttype == 'CMPL':
                need_inverse = True

            bar = va[2].lower()

            if bar == '0b0' or bar == '0b00':
                bar = '0b000'

            nbar = list(bar[bar.find('b') + 1:])
            bar = str.join(' ', nbar)

            bgcolor = "yellow"
            if need_inverse:
                bgcolor = "grey"

            ttag = str(d)

            out_str = str.rjust(va[0], 10, ' ')
            out_str = out_str + str.rjust(va[1], 10, ' ')
            out_str = out_str + str.rjust(bar, 10, ' ')

            vlen = len(va)
            for i in range(3, vlen):
                t = va[i]
                if type(t) is not str:
                    t = str(t)
                out_str = out_str + str.rjust(t, DATA_FIELD_SET[i], ' ')

            out_str = str.center('', DATA_FIELD_LEFT_SHIFT, ' ') + out_str + '\n'

            #out_str =

            if need_inverse:
                tagname = 'cmpl' + str(d)
                self.AppendToScreen(out_str, self.m_dataText, tagname)
                self.m_dataText.tag_config(tagname, background = TITLE_BGCOLOR, foreground = TITLE_FGCOLOR)
            else:
                self.AppendToScreen(out_str, self.m_dataText, None)

        if CurrPos == None:
            self.m_dataText.yview(cpi_ipp_opa_parser.cpi_ipp_opa.logMemDispStartPos)
        else:
            self.m_dataText.yview(CurrPos)

        self.m_dataText.config(state = DISABLED)

    # UpdateDataTable()
    #===========================================================================

    def changeDisplayFormat(self):
        currPos = 0
        if(self.m_dataVScroll.get()[0] > 0 and self.m_dataVScroll.get()[1] > 0):
            start = float()
            end = float()
            dispRowSize = float(DISPLAY_ROW_SIZE)
            pos = float()

            start = self.m_dataVScroll.get()[0]
            end = self.m_dataVScroll.get()[1]
            pos = (end - start) / dispRowSize
            pos = start / pos + 0.5
            currPos = int(pos)

        self.UpdateDataTable(currPos)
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

        cpi_ipp_opa_parser.cpi_ipp_opa.refresh()

        self.RefreshData(True)

        if (mon_status):
            self.StartMonitor()

    # RefreshCommand()
    #===========================================================================
    def RefreshData(self, full = False):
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

        init_status = cpi_ipp_opa_parser.cpi_ipp_opa.setSlot(slot)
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

        status = cpi_ipp_opa_parser.parse(cmd)
        if status == False:
            err_line = cpi_ipp_opa_parser.getLastError()
            self.SetStatus(err_line, True)
            return False
        else:
            if add_to_stack:
                self.AddCommandToStack(cmd)
                self.SetStatus('Command OK', False)

            self.RefreshData(full_refresh)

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
        self.m_leftText = Text(self.m_tkRoot, bg = "white",  height = 33,  width = 85)
        self.m_leftText.grid(row = 0 ,  column = 0, sticky = N+E+S+W, columnspan = 2)

        left_vscroll = Scrollbar(self.m_tkRoot, command = self.m_leftText.yview, orient = VERTICAL)
        left_vscroll.grid(row = 0, column = 2, sticky = N+S)
        self.m_leftText.configure(yscrollcommand = left_vscroll.set, state = DISABLED, wrap = NONE)

        left_hscroll = Scrollbar(self.m_tkRoot, command = self.m_leftText.xview, orient = HORIZONTAL)
        left_hscroll.grid(row = 1, column = 0, sticky = W+E, columnspan = 2)
        self.m_leftText.configure(xscrollcommand = left_hscroll.set)

        self.m_leftText.config(state = DISABLED)


        # Right Text Window
        self.m_rightText = Text(self.m_tkRoot, bg = "white",  height = 33, width = 85)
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


        self.m_hdrText = Text(self.m_tkRoot, bg = "grey", height = 4, width = 160)
        self.m_hdrText.grid(row = 3, column = 0, columnspan = 7, sticky = E+W)
        #self.__DrowDataHeader__(self.m_hdrText)

        # Data Text Window
        self.m_dataText = Text(self.m_tkRoot, bg = "white",  height = 16, width = 160)
        self.m_dataText.grid(row = 4 ,  column = 0, columnspan = 7, sticky = N+E+S+W )

        self.m_dataVScroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.yview, orient = VERTICAL)
        self.m_dataVScroll.grid(row = 4, column = 6, sticky = N+S)
        self.m_dataText.configure(yscrollcommand = self.m_dataVScroll.set, state = DISABLED, wrap = NONE)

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

        self.m_mode = StringVar()
        self.m_mode.set('r')

        w = Radiobutton(self.m_tkRoot, text = "Raw Format", variable = self.m_mode, value = 'r', command = self.changeDisplayFormat)
        w.grid(row = 9, column = 1, sticky = E, columnspan = 1)
        w.select()

        w = Radiobutton(self.m_tkRoot, text = "Formated Display", variable = self.m_mode, value = 'f', command = self.changeDisplayFormat)
        w.grid(row = 9, column = 2, sticky = W, columnspan = 2)
        w.deselect()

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

