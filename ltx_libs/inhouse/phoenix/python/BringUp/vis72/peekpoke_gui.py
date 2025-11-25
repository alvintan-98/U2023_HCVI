#!/user/tools/Linux/bin/python
################################################################################
# Including TK staff
from Tkinter import *

import tkMessageBox
################################################################################
# Other staff to import
import sys
import os.path
import string
import re
import platform
import threading
import ctypes
import time
#import CAP
################################################################################

################################################################################
# This is supported Python version to check for
PYTHON_VERSION_REQUIRED = 3.0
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
################################################################################
# Global variables
PROGNAME = os.path.basename(sys.argv[0])
PROGVER = "0.1"
PROGTITLE = "Peek-Poke Tool" + ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
################################################################################
UTIL_PATH = os.path.abspath(PROGPATH + "/../utils")
sys.path.append(UTIL_PATH)
#import show_text_dlg
################################################################################
# Initial window setup
DEFAULT_MIN_H_SIZE = 800
DEFAULT_MIN_V_SIZE = 600

################################################################################
# Peek Poke back end module
print (PROGNAME + ": Info: Activating CAP server. Please wait.")
import pp
print (PROGNAME + ": Info: CAP server is activated.")
################################################################################
global tkApp, outWin, statBar, isLoop, loopObj
tkApp = None
inLoop = False
loopObj = None


################################################################################
# I am not sure this will ever work on windows however I am defining both
# help structures for 
if platform.system().lower() in ('windows', 'cygwin', 'nt'):   
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDITOR',  'C:/Windows/notepad.exe',              '', os.path.join(PROGPATH, 'aliases.txt')),
        'help':     ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'peekpoke.html')),
        'ref':      ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'peekpoke.html')),
        '?':        ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'peekpoke.html')),
        # Instead of digging registry to find adobe executable, we just run iexplore, it will call PDF viewer as needed
        'block':    ('BROWSER', 'C:/Progra~1/"Intern~1"/IEXPLORE.EXE', '', os.path.join(PROGPATH, 'block.pdf'))}  
else:
    HELP_INFO_TABLE = {
        # command   # Variable  # Default  # Args   #Document
        'A':        ('EDIT',  '/usr/bin/X11/nedit', '', os.path.join(PROGPATH, 'aliases.txt')),        
        'help':     ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'peekpoke.html')),
        'ref':      ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'peekpoke.html')),
        '?':        ('BROWSER', 'firefox', '',      os.path.join(PROGPATH, 'peekpoke.html')),
        'block':    ('ACROBAT', '/usr/bin/ggv', '',      os.path.join(PROGPATH, 'block.pdf'))}  
################################################################################
class Looper(threading.Thread):
    
    m_cmd = None
    m_tkApp = None
    
    def __init__(self, cmd, tkapp):
        '''
        '''
        self.m_cmd = cmd
        self.m_tkApp = tkapp
        
        threading.Thread.__init__(self)
        
        
    # __init__()
    def stop(self):
        '''
        '''
        
        pp.loopStop = True
        
    # stop

#===============================================================================    
    def run(self):
        '''
        '''
        
        globals()["inLoop"] = True
        pp.getStrGUI(self.m_cmd)
        #self.m_tkApp.LoopMode(False)
        globals()["inLoop"] = False              
        
    # run()
# end of class Looper()
################################################################################
class BringUpApp:

    m_tkRoot = None         # Pointer to root window
    m_cmdEntry = None       # Member variable for command entry dialog
    m_dataText = None       # Output text control
    m_statBar = None      # Status bar (actually a static text control)
    
    m_cmdIdx = 0
    m_cmdStack = dict()
    
    m_stopBtn = None
    m_accBtn = None
    m_runBtn = None
    
    m_thread = None

    m_looper = None
    m_loopPid = None
    
    m_currCmd = -1
    
    def __init__(self):
        '''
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
        
        # Setting initial status in label which serves as status bar
        self.SetStatus('Ready', False)

        
        pp.tkApp = self


        #self.CleanCommandStack()

        # Entering main loop
        self.m_tkRoot.mainloop()
        
        
    # __init__()
    #===========================================================================
    def LoopMode(self, mode = True):
        '''
        '''
               
        if mode == True:
            self.m_stopBtn.config(state = NORMAL)
            self.m_cmdEntry.config(state = DISABLED)
            self.m_accBtn.config(state = DISABLED)
            self.m_runBtn.config(state = DISABLED)
            
        else:
            self.m_stopBtn.config(state = DISABLED)
            self.m_cmdEntry.config(state = NORMAL)
            self.m_accBtn.config(state = NORMAL)
            self.m_runBtn.config(state = NORMAL)
            
        
    # LoopMode()
    #===========================================================================
    def __CreateControls__(self):
        '''
        '''
        
        top = self.m_tkRoot.winfo_toplevel()
        top.rowconfigure(1, weight=1)
        top.columnconfigure(1, weight=1)
        top.columnconfigure(7, weight=1)
        
        self.m_tkRoot.grid()
        self.m_tkRoot.rowconfigure(1, weight=1)
        self.m_tkRoot.columnconfigure(1, weight=1)
        self.m_tkRoot.columnconfigure(7, weight=1)        


        #self.m_tkRoot.grid_slaves(row = 1, column = 1)

        #abel(self.m_tkRoot, width = 4).grid(row = 0, column = 1, columnspan = 6)
        
        self.m_dataText = Text(self.m_tkRoot, bg = "white",  height = 20)
        self.m_dataText.grid(row = 1 ,  column = 1, columnspan = 7, rowspan = 1, sticky = N+E+S+W )

        switch_vscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.yview, orient = VERTICAL)
        switch_vscroll.grid(row = 1, column = 8, sticky = N+S)        
        self.m_dataText.configure(yscrollcommand = switch_vscroll.set, state = DISABLED, wrap = NONE)

        switch_hscroll = Scrollbar(self.m_tkRoot, command = self.m_dataText.xview, orient = HORIZONTAL)        
        switch_hscroll.grid(row = 2, column = 1, columnspan = 7, sticky = W+E+N)
        self.m_dataText.configure(xscrollcommand = switch_hscroll.set)
        
        
        # Separator line
        Label(self.m_tkRoot, width = 4).grid(row = 3, column = 0, columnspan = 6)
        
        #Label(self.m_tkRoot, width = 4, text = ' ').grid(row=3, column = 0, sticky = E)
        #Label(self.m_tkRoot, width = 4, text = '').grid(row=3, column = 9, sticky = W)
        
        # Command input control
        self.m_cmdEntry = Entry(self.m_tkRoot,  bg = "white")
        self.m_cmdEntry.grid(row = 4, column = 1, columnspan = 7, sticky = E+W)
        # Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        self.m_cmdEntry.bind('<Up>', self.UpArrow)
        self.m_cmdEntry.bind('<Down>', self.DownArrow)
        
        self.m_runBtn = Button(self.m_tkRoot, text = "Run", width = 6, command = self.RunCommand)
        self.m_runBtn.grid(row = 4, column =7, sticky=E)
        self.m_runBtn.config(state = NORMAL)
        
        # Separator line
        Label(self.m_tkRoot, width = 4).grid(row = 5, column = 0, columnspan = 6)


        Button(self.m_tkRoot, text = "Help", width = 6, command = self.HelpCommand).grid(row = 6, column = 1, sticky=W)              
        Label(self.m_tkRoot, width = 4, text = '  ').grid(row = 6, column = 2)
        
        self.m_accBtn = Button(self.m_tkRoot, text = "Access", width = 6, command = self.AccessCommand)
        self.m_accBtn.grid(row = 6, column = 3, sticky=W)
        self.m_accBtn.config(state = NORMAL)
        
        Label(self.m_tkRoot, width = 4, text = '  ').grid(row = 6, column = 4)
        self.m_stopBtn = Button(self.m_tkRoot, text = "Stop", width = 6, command = self.StopCommand)
        self.m_stopBtn.grid(row = 6, column = 5, sticky=E)
        self.m_stopBtn.config(state = DISABLED)
        
        Label(self.m_tkRoot, width = 4, text = '  ').grid(row = 6, column = 6)
        Button(self.m_tkRoot, text = "Exit", width = 6, command = self.ExitCommand).grid(row = 6, column = 7, sticky=E)        
        
        #Label(self.m_tkRoot, width = 4).grid(row = 5, column = 1)
        
        # Separator line
        Label(self.m_tkRoot, width = 4).grid(row = 7, column = 1, columnspan = 6)
        

        #Label(self.m_tkRoot, width = 4).grid(row = 7, column = 1)
        
        # Separator line
        
        # Label which serves as a status bar
        self.m_statBar = Label(self.m_tkRoot)
        self.m_statBar.configure(anchor = W)
        self.m_statBar.grid(row = 8, column = 1, sticky=E+W, columnspan=7)
        
    # __CreateControls__()    
    #===========================================================================
    def AccessCommand(self):
        '''
        '''
        
        d = RegChooser(self.m_tkRoot)
        if d.result is None:
            return
        
        str_val = d.m_retStr
        if str_val is None:
            return
        
        self.m_cmdEntry.delete(0, END)
        self.m_cmdEntry.insert(0, str_val)
        
    # AccessCommand()
    #===========================================================================    
    def StopCommand(self):
        '''
        '''
           
        self.StopLoop()   
        

                
    # StopCommand()
    #===========================================================================        
    def CleanOutput(self):
        '''
        '''
        
        self.m_dataText.config(state = NORMAL)
        self.m_dataText.delete(1.0, END)
        self.m_dataText.config(state = DISABLED)
        
        
    # CleanOutput()
    #===========================================================================        
    def CallExternalBrowser(self, cmd):
        '''
            Call external browser, on given file
        '''

        if HELP_INFO_TABLE.has_key(cmd) == False:
            tkMessageBox.showerror('Data Error', "No info is associated with command " + cmd)
            return False
        
        browser = HELP_INFO_TABLE[cmd][1]
        env_var = HELP_INFO_TABLE[cmd][0]
        if os.environ.has_key(env_var):
            browser = os.environ[env_var]

        args = HELP_INFO_TABLE[cmd][2]
        doc =  HELP_INFO_TABLE[cmd][3]
        
        if not os.path.exists(doc):
            tkMessageBox.showerror('Data Error', "File " + doc + " does not exist.")
            return False

        cmd_str = "%(b)s %(a)s %(d)s" % {'b':browser, 'a':args, 'd':doc}
        
        
        try:
            #pid = os.spawnlp(os.P_NOWAIT, browser, args, doc)
            pid = subprocess.Popen([cmd_str], shell = True).pid
        except OSError, e:
            tkMessageBox.showerror('OS Error', "Executing command:\n" + cmd_str + "\n" + str(e))
            return False
            
        return True
        
    # CallExternalBrowser
    #===========================================================================        
    def HelpCommand(self):
        '''
        '''
        
        status = self.CallExternalBrowser('help')
        if status == False:
            self.SetStatus('Error: failed to show help data.', False)
        else:
            self.SetStatus('Command OK')
        
    # HelpCommand()
    #===========================================================================        
    def ExitCommand(self):
        '''
        '''
        
        self.StopLoop()
        self.m_tkRoot.destroy()
        
    # ExitCommand()
    #===========================================================================    
    def RunCommand(self):
        '''
        '''
        
        cmd = self.m_cmdEntry.get()        
        self.ExecuteCommand(cmd)
        self.m_currCmd = -1
        
        
    # RunCommand()
    #===========================================================================
    def CleanCommandEntry(self):
        '''
        '''
        
        was_disabled = False
        if self.m_cmdEntry['state'] == DISABLED:
            was_disabled = True
            self.m_cmdEntry.config(state = NORMAL)
        
        self.m_cmdEntry.delete(0, END)
        
        if was_disabled == True and pp.loopRun == True and pp.loopStop == False:
            self.m_cmdEntry.config(state = DISABLED)
            
        
        
    # CleanCommandEntry()    
    #===========================================================================    
    def EnterCommand(self, ev):
        '''
        '''
        cmd = self.m_cmdEntry.get()        
        self.ExecuteCommand(cmd)
        
        
        
        self.CleanCommandEntry()
        
        
        self.m_currCmd = -1
        #self.m_cmdEntry.insert(0, str_val)

        
    # EnterCommand()
    #===========================================================================
    def ExecuteCommand(self, cmd):
        '''
        '''
    
        cmd.lstrip(' ').rstrip(' ')
        if cmd == '':
            return
        
        if re.match('^\d+$', cmd):
            cmd_key = int(cmd)
            if pp.commandLines.has_key(cmd_key):
                cmd = pp.commandLines[cmd_key]
            else:
                self.SetStatus("Error: no command with number " + cmd, True)
                return False                
        
        cmdtype = GetCommandType(cmd)
        
        if cmdtype is None:
            self.SetStatus('Invalid command: ' + cmd, True)
            return False                            
        
        if cmdtype == 'HELP':
            self.HelpCommand()
            self.SetStatus("Command OK", False)    
            return True        
        
        
        if cmdtype == 'CLEAN':
            self.CleanOutput()
            self.CleanCommandStack()
            self.SetStatus("Command OK", False)    
            return True        
            
        
        
        if cmdtype == 'LOOP':
            pp.loopStop = False
            status, retv = pp.checkLOOP(re.split('\s+', cmd))
            if status == False:
                self.SetStatus(pp.errorLst[0], True)
                return False
            pos = len(pp.commandStack)
            #pp.commandStack[pos] = retv
            self.OutputCommandLine('LOOP', cmd, pos, False, None)
            RunLoop(cmd, self)
            self.SetStatus("Command OK", False)    
            return True

            
        status = pp.getStrGUI(cmd)
        if status == False:
            self.SetStatus(pp.errorLst[0], True)
            return False        

    #    pos = len(pp.commandStack)
    #    self.OutputCommandLine(cmd, str(pos), pp.readVal)

        self.SetStatus("Command OK", False)
        return True
        
    # ExecuteCommand()
    #===========================================================================
    def CleanCommandStack(self):
        '''
        '''
        
        pp.commandStack.clear()
      
        pp.commandLines.clear()
        self.m_currCmd = -1

    # CleanCommandStack()
    #===========================================================================
    def UpArrow(self, ev):
        '''
        '''
        
        cmd_cnt = len(pp.commandLines.keys())
        if cmd_cnt == 0:
            return 
        
        if self.m_currCmd == -1:
            self.m_currCmd = cmd_cnt
        
        if self.m_currCmd == 0:
            return
        
        self.m_currCmd -= 1
        
        cmd_str = pp.commandLines[self.m_currCmd]
        
        self.m_cmdEntry.delete(0, END)
        self.m_cmdEntry.insert(0, cmd_str)

        
        
    # UpArrow()
    #===========================================================================
    def DownArrow(self, ev):
        '''
        '''
        
        cmd_cnt = len(pp.commandLines.keys())
        if cmd_cnt == 0:
            return 
        
        cmd_cnt -= 1
        
        if self.m_currCmd == -1:
            return
        
        if self.m_currCmd == cmd_cnt:
            self.m_cmdEntry.delete(0, END)
            return
               
        self.m_currCmd += 1
        
        cmd_str = pp.commandLines[self.m_currCmd]
        
        self.m_cmdEntry.delete(0, END)
        self.m_cmdEntry.insert(0, cmd_str)
        
        
        
        
        
    # DownArrow()    
    #===========================================================================
    #===========================================================================
    #===========================================================================
    #===========================================================================
    #===========================================================================
    #===========================================================================
    #===========================================================================
    def OutputCommandLineA(self, cmdtype, args, numstr, isLoop, readval = None):
        '''
        '''
        
        return self.OutputCommandLine(cmdtype, ArgToString(cmdtype, args, isLoop), numstr, isLoop, readval)
        
    # OutputCommandLineA()
    
    
    def OutputCommandLine(self, cmdtype, cmd, numstr, isLoop, readval = None):
        '''
        '''
        

        outstr = self.FormatCommandReplyString(cmdtype, cmd, numstr, isLoop, readval)
        self.AppendText(outstr, True)


    # OutputCommandLine()
    #===========================================================================

    #===========================================================================
    def FormatCommandReplyString(self, cmdtype, cmd, numstr, isLoop, readval = None):
        '''
        '''
        
       
        #cmdtype = GetCommandType(cmd)
        
        if isLoop == True:
            numpart = str.ljust('*', 8, ' ')
        else:
            numpart = str.ljust(str(numstr), 8, ' ')
        
        if cmdtype == 'LOOP':
            return numpart + re.sub('\s+', ' ', cmd)
        else:
            slot, instr, seg, reg, slot_id, val = GetCommandOperands(re.split('\s+', cmd.lstrip().rstrip()))
            
            regpath = slot + '.' + instr + '.' + seg + '.' + reg
            regpart = str.ljust(regpath, 48, ' ')
            
            sep = str.ljust('', 2, ' ')
            
            if cmdtype == 'WRITE':
                writepart = str.ljust(str(readval), 12, ' ')
                writepartdec = writepart
                writeparthex = "%#x" %(int(writepart))

                writeparthex = str.ljust(writeparthex, 12, ' ')
                writepartdec = str.ljust(writepartdec, 12, ' ')
                
                return numpart + regpart + '  w  ' + writeparthex + sep + writepartdec
            elif cmdtype == 'READ':
                writepart = str.center('', 26, ' ')
                
                if (readval == None):
                    readparthex = "noValue"
                else:
                    readparthex = CAP.phex(readval)
                    if readparthex[-1] in ('l', 'L'):
                        readparthex = readparthex[:-1]

                readpartdec = str(readval)

                readparthex = str.ljust(readparthex, 12, ' ')
                readpartdec = str.ljust(readpartdec, 12, ' ')

                return numpart + regpart + '  r  ' + writepart + readparthex + sep + readpartdec
            else:
                return numpart + cmd

    # FormatCommandString()
    def StopLoop(self):
        '''
        '''
        
        if globals()["loopObj"] is None:
            return
        
        pp.loopStop = True
        
        globals()["loopObj"].join(pp.loopDelay * 2)
    
        #self.LoopMode(False)
        globals()["loopObj"] = None
    
    # StopLoop()

#===========================================================================
    def SetStatus(self, line = '', is_error = False):
        '''
            Set value to status string
        '''
                
        # Common messages are shown in black, error messages are shown in red
        fgcolor = 'black'        
        if is_error == True:
            fgcolor = 'red'
        
        # Setting text color to label control
        self.m_statBar.configure(fg = fgcolor)
        
        # Setting text for label control
        self.m_statBar[
            'text'] = line
    
    # SetStatus()
    #===========================================================================    
    def AppendText(self, txt = '', newline = False):
        '''
        '''
    
        if newline:
            txt = txt + '\n'
    
        
        self.m_dataText.config(state = NORMAL)
        self.m_dataText.insert(END, txt)
        self.m_dataText.config(state = DISABLED)
        
        # Make sure that the screen is scrolled as needed
        self.m_dataText.see(END)
        
        
    # AppendText()


    # End of BringUp class implementation
################################################################################
class RegChooser (Toplevel):
    
    m_slotSel = None
    m_devSel = None
    m_segSel = None
    m_regSel = None
    m_mode = None
    m_valEntry = None
    m_val = None
    
    m_devInfo = None
    m_is_ok = None
   
    m_retStr = None
   
    def __init__(self, parent):
        '''
        '''
        
        self.m_is_ok = False
        
        Toplevel.__init__(self, parent)
        self.transient(parent)
        
        self.title('Register Selection Dialog')
        
        self.parent = parent
        self.result = None
        
        body = Frame(self)
        self.initial_focus = self.body(body)
        
        self.setdata()
        self.controlset()
        
        self.grab_set()
        if not self.initial_focus:
            self.initial_focus = self
            
        self.protocol("WM_DELETE_WINDOWS", self.cancel)
        self.geometry("+%d+%d" % (parent.winfo_rootx() + 50, parent.winfo_rooty() + 50))
        self.initial_focus.focus_set()




        self.wait_window(self)
        
    # __init__()
    #===========================================================================
    def body(self, master):
        '''
        '''
        
        pass
        
    # body()
    #===========================================================================
    def checkreg(self):
        '''
        '''

        slot_sel = self.m_slotSel.curselection()
        if len(slot_sel) == 0:
            tkMessageBox.showerror('Data Error', "Slot.Instrument is not selected.")
            return False
        
        seg_sel = self.m_segSel.curselection()
        if len(seg_sel) == 0:
            tkMessageBox.showerror('Data Error', "Segment is not selected.")
            return False            

        reg_sel = self.m_regSel.curselection()
        if len(reg_sel) == 0:
            tkMessageBox.showerror('Data Error', "FPGA.Register is not selected.")
            return False            
        
        if self.m_mode.get() == 'w':
            
            v = self.m_val.get()
            
            if v == '':
                tkMessageBox.showerror('Data Error', "Write value is not set.")
                return False
            
            status, value = StrIntValidate(v)
            if not status:
                tkMessageBox.showerror('Data Error', "Write value is neither decimal nor hexadecimal.")
                return False                
        
        
        
        
        return True
        
        
    # checkreg()
    #===========================================================================
    def controlset(self):
        '''
        '''

        self.grid()
        
        self.rowconfigure(1, weight = 1)
        self.columnconfigure(0, weight = 1)
        self.columnconfigure(2, weight = 1)
        self.columnconfigure(4, weight = 1)
        
        # Labels
        Label(self, text = "Slot.Instrument").grid(row = 0, column = 0, columnspan=1)        
        Label(self, text = "Segment").grid(row = 0, column = 2, columnspan=1)
        Label(self, text = "FPGA.Register").grid(row = 0, column = 4, columnspan=1)
       
        self.m_slotSel = Listbox(self, exportselection = 0)
        self.m_slotSel.grid(row =1, column = 0, sticky=N+E+W+S)
        slot_vscroll = Scrollbar(self, command = self.m_slotSel.yview, orient = VERTICAL)
        slot_vscroll.grid(row = 1, column = 1,sticky = N+S)
        slot_hscroll = Scrollbar(self, command = self.m_slotSel.xview, orient = HORIZONTAL)
        slot_hscroll.grid(row = 2, column = 0,sticky = E+W)

        available_slots = self.m_devInfo.keys()
        available_slots.sort()
        
        for slot in available_slots:
            self.m_slotSel.insert(END, slot)

        self.m_slotSel.config(xscrollcommand = slot_hscroll.set)
        self.m_slotSel.config(yscrollcommand = slot_vscroll.set)

        self.m_slotSel.bind('<<ListboxSelect>>', self.onslotchange)
        
       
        self.m_segSel = Listbox(self, exportselection = 0)
        self.m_segSel.grid(row =1, column = 2, sticky=N+E+W+S)               
        seg_vscroll = Scrollbar(self, command = self.m_segSel.yview, orient = VERTICAL)
        seg_vscroll.grid(row = 1, column = 3,sticky = N+S)
        seg_hscroll = Scrollbar(self, command = self.m_segSel.xview, orient = HORIZONTAL)
        seg_hscroll.grid(row = 2, column = 2,sticky = E+W)
        self.m_segSel.config(xscrollcommand = seg_hscroll.set)
        self.m_segSel.config(yscrollcommand = seg_vscroll.set)
        self.m_segSel.bind('<<ListboxSelect>>', self.onsegchange)


        self.m_regSel = Listbox(self, exportselection = 0)
        self.m_regSel.grid(row =1, column = 4, sticky=N+E+W+S)              
        reg_vscroll = Scrollbar(self, command = self.m_regSel.yview, orient = VERTICAL)
        reg_vscroll.grid(row = 1, column = 5,sticky = N+S)
        reg_hscroll = Scrollbar(self, command = self.m_regSel.xview, orient = HORIZONTAL)
        reg_hscroll.grid(row = 2, column = 4,sticky = E+W)
        self.m_regSel.config(xscrollcommand = reg_hscroll.set)
        self.m_regSel.config(yscrollcommand = reg_vscroll.set)
       
        # Placeholder
        Label(self, text = "").grid(row = 3, column = 0)        
       
        self.m_mode = StringVar()
        self.m_mode.set('r')
        
        w = Radiobutton(self, text = "Read", variable = self.m_mode, value = 'r', command = self.oncheck)
        w.grid(row = 4, column = 0, sticky = E)
        w.select()
        
        w = Radiobutton(self, text = "Write", variable = self.m_mode, value = 'w', command = self.oncheck)
        w.grid(row = 4, column = 2, sticky = E)
        w.deselect()
       
        self.m_val = StringVar()
        self.m_val.set('')
        
        self.m_valEntry = Entry(self,  bg = "white", textvariable = self.m_val)
        self.m_valEntry.grid(row = 4, column = 4, sticky = W+E)
        self.m_valEntry.config(state = DISABLED)
       
        # Placeholder
        Label(self, text = "").grid(row = 5, column = 0)
        
        Button(self, text = "Cancel", width=6, command = self.cancel).grid(row = 6, column = 0, sticky = E)
        Button(self, text = "OK", width=6, command = self.ok, default = ACTIVE).grid(row = 6, column = 4, sticky = W)

        Label(self, text = "").grid(row = 7, column = 0)


        
    # controlset()
    #===========================================================================   
    def onsegchange(self, ev = None):
        '''
        '''

       
        slot_sel = self.m_slotSel.curselection()
                
        if len(slot_sel) == 0:
            return
        
        slot_index = slot_sel[0]
        slot = self.m_slotSel.get(slot_index)


        seg_sel = self.m_segSel.curselection()
        if len(seg_sel) == 0:
            return


        seg_index = seg_sel[0]
        seg = self.m_segSel.get(seg_index)

       
        self.m_regSel.delete(0, END)        
        
        regs = self.m_devInfo[slot][seg]
        regs.sort()
        
        for reg in regs:
            self.m_regSel.insert(END, reg)        
        
    # onsegchange()
    #===========================================================================   
    def onslotchange(self, ev = None):
        '''
        '''
        
        cur_sel = self.m_slotSel.curselection()
        
        if len(cur_sel) == 0:
            return
        
        sel_index = cur_sel[0]
        slot = self.m_slotSel.get(sel_index)
        
        self.m_segSel.delete(0, END)
        self.m_regSel.delete(0, END)
        
        segments = self.m_devInfo[slot].keys()
        segments.sort()
        
        for seg in segments:
            self.m_segSel.insert(END, seg)

        
    # onslotchange()
    #===========================================================================   
    def setdata(self):
        '''
        '''

        self.m_devInfo = dict()
        
        for slot_id in pp.slotIdName.keys():
            slot,instr = pp.slotIdName[slot_id]
            #print ("* " + slot + '.' + instr)
            
            slot_key = slot + '.' + instr
            self.m_devInfo[slot_key] = dict()
            
            if instr != 'NotPresent':            
                if pp.slotIdSeg.has_key(slot_id):# and len(pp.slotIdSeg[slot_id]) > 0:
                    
                    for segment_id in pp.slotIdSeg[slot_id]:
                        segment = pp.segIdName[segment_id]
                        
                        #print ("\t\t" + segment)
                
                        if pp.segIdFuncName.has_key(segment_id):# and len(pp.segIdFuncName[segment_id]) > 0:                
                            self.m_devInfo[slot_key][segment] = pp.segIdFuncName[segment_id]
                            
                            #for reg in pp.segIdFuncName[segment_id]:
                            #    print ("\t\t\t" + reg)
                
                
                #if len(self.m_devInfo[slot_key].keys()) == 0:
                #    del self.m_devInfo[slot_key]

 
    # setdata()
    #===========================================================================
    def getvalues(self):
        '''
        '''
        
        slot_sel = self.m_slotSel.curselection()
        slot = self.m_slotSel.get(slot_sel[0])

        seg_sel = self.m_segSel.curselection()
        seg = self.m_segSel.get(seg_sel[0])        
        
        reg_sel = self.m_regSel.curselection()
        reg = self.m_regSel.get(reg_sel[0])   
        
        mode = self.m_mode.get()
        
        ret_line = slot + '.' + seg + '.' + reg + '  ' + mode
        
        if mode == 'w':
            ret_line = ret_line + '  ' + self.m_val.get()
            
        return ret_line
        
    # getvalues()    
    #===========================================================================
    def oncheck(self):
        '''
        '''
        
        if (self.m_mode.get() == 'w'):
            self.m_valEntry.config(state = NORMAL)
        else:
            self.m_valEntry.config(state = DISABLED)
        
    # oncheck()
    #===========================================================================
    def ok(self, event = None):
        '''
        '''
    
        if not self.checkreg():
            return
    
        if not self.validate():
            self.initial_focus.focus_set()
            return
            
         
        self.m_is_ok = True
        self.m_retStr = self.getvalues()
            
        self.withdraw()
        
        self.update_idletasks()
        self.apply()
        self.cancel()
            
    
    
    # ok()
    #===========================================================================    
    def is_ok(self):
        '''
        '''
        
        return self.m_is_ok
        
    # is_ok()
    #===========================================================================    
    def cancel(self, event = None):
        '''
        '''
        
        self.m_is_ok = False
        
        self.parent.focus_set()
        self.destroy()
        
    # cancel()
    #===========================================================================
    def validate(self):
        '''
        '''
        
        return 1
        
    # validate()
    #===========================================================================    
    def apply(self):
        '''
        '''
        
        self.m_is_ok = True
        self.result = 1
        
        pass
        
    # apply()

    # End of RegChooser class implementation

################################################################################
# Misc. utilities
def FindSlotIdByName(name):
    '''
    '''
    
    for id in pp.slotIdName.keys():
        if pp.slotIdName[id][0] == name:
            return id
    
    return None
    

    
# FindSlotIdByName
################################################################################
def StrIntValidate(val):
    '''
    '''
    
    val = val.upper()
    isHex = False
    
    oX = val[:2]
    
    if oX == '0X' :
        isHex = True
        val = val[2:]
    
    for c in val:
        if c not in string.hexdigits :
            return False, None

    for c in val:
        if c.lower() in ('a', 'b', 'c', 'd', 'e', 'f'):
            isHex = True
            break
            

    vval = None
    try:
        if isHex:
            vval = int(val, 16)
        else:
            vval = int(val, 10)
    except TypeError:
        return False, None
    
    return True, vval
    
    
# IntValidate()
################################################################################
def GetCommandType(cmd):
    '''
    '''
    
    ncmd = cmd.upper().lstrip(' ').rstrip(' ')
    
    if ncmd.find('HELP') == 0:
        return 'HELP'
    
    if ncmd.find('CLEAN') == 0:
        return 'CLEAN'
    
    if ncmd.find('LOOP') == 0:
        return 'LOOP'
    
    tmp = re.split('\s+', ncmd)
    
    if len(tmp) < 2:
        return None
    
    if tmp[1] == 'R':
        return 'READ'
    elif tmp[1] == 'W':
        return 'WRITE'
    else:
        return None
    
    
    
# GetCommandType()

def ArgToString(cmdtype, args, isLoop):
    '''
    '''
    
    if cmdtype == 'READ':
        #return args[1] + ' r '
        
        if isLoop:    
            return args[0] + ' r '
        else:
            return args[1] + ' r '
    elif cmdtype == 'WRITE':        
        if isLoop:
            return args[-3] + ' w ' + str(args[0])
        else:
            return args[-3] + ' w ' + str(args[1])
    
    
    
    
    
# ArgToString()


################################################################################
def GetCommandOperands(tcmd):
    '''
    '''

    
    rpath = tcmd[0]
    rmode = tcmd[1]
    
    if rpath == 'LOOP':
        return None, None, None, None, None, None
    
    slot, instr, seg, fpga, reg = re.split('\.', rpath)
    
    
    reg = fpga + '.' + reg
    
    val = None
    
    if rmode.upper() == 'W':
        val = tcmd[2]
        
    
    slot_id = FindSlotIdByName(slot)
    
    return slot, instr, seg, reg, slot_id, val
        
    
# GetCommandOperands()
################################################################################
################################################################################
################################################################################
################################################################################
################################################################################
###############################################################################

def RunLoop(cmd, tkapp):
    '''
    '''
    
    globals()["loopObj"] = Looper(cmd, tkapp)

    pp.loopStop = False
    pp.loopRun = False    
    
    globals()["loopObj"].start()
    
# RunLoop()
################################################################################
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
    globals()["tkApp"] = BringUpApp()


    # No exit code is needed, since exit will be called from mainloop when
    # window is closed. However just to keep the style:    
    sys.exit(0)
################################################################################
