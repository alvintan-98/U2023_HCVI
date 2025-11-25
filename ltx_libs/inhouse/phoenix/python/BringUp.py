#!/usr/bin/python3
################################################################################
import sys
import os
import re
import platform
import string
################################################################################
# Including TK staff
from tkinter import *
import tkinter.messagebox
################################################################################
# Global variables
PROGNAME = os.path.basename(sys.argv[0])
PROGVER = "0.1"
PROGTITLE = "Bring Up Tool" + ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
sys.path.append("/ltx/python")
################################################################################
PYTHON_VERSION_REQUIRED = 3.0
DEFAULT_MIN_H_SIZE = 320
DEFAULT_MIN_V_SIZE = 430
################################################################################
TOOL_PATHS = {
    # Name                      # Path                                                # Args
    "CPI_SEG_LOG":            ("BringUp/cpi/seg_log/cpi_seg_log_gui.py",                ''), 
    "CPI_IPP_OPA_LOG":      ("BringUp/cpi/ipp_opa/cpi_ipp_opa_gui.py",                ''),
    "CPIN_STATUS":          ("BringUp/cpin/status/cpin_status_gui.py",                ''), 
    "CPI_STATUS_POLLER":    ("BringUp/cpi/status_poller/cpi_stat_poller_gui.py",      ''), 
    "CPI_DATA_SEQUENCER":   ("BringUp/cpi/data_sequencer/cpi_data_seq_gui.py",        ''), 
    "PEEK POKE":            ("BringUp/peekpoke/peekpoke_gui.py",                      ''),
    "PLX_STATUS":           ("BringUp/plx/status/plx_status_gui.py",                  ''),
    "CPI EVENT LOG":        ("BringUp/cpi/cpi_ev_log/cpi_event_log_gui.py",           ''),
    "THCTL_DC":             ("BringUp/thctl/dc/thctl_dc_gui.py",                      ''),
    "THCTL_OVERALL":        ("BringUp/thctl/overall/thctl_overall_gui.py",            ''),
    "VTHBP_DC":             ("BringUp/vthctl/dc/vthctl_dc_gui.py",                    ''),
    "VTHBP_VSDU":           ("BringUp/vthctl/vsdu/vsdu_gui.py",                       ''),
    "SDU":                  ("BringUp/sdu/sdu_gui.py",                                ''),
    "SYSTEM_INFO":          ("BringUp/system/system_info_gui.py",                     ''),
    "EVENT_SWTTCH":         ("BringUp/cpi/event/event_gui.py",                        ''),
    "EVENT_LOG":            ("BringUp/cpi/ev_log/ev_log_gui.py",                      ''),
    "DEBUG_FIFO":           ("BringUp/cpi/dbg_fifo/fifo_panel_gui.py",                ''),
    "MAIN_STREET":          ("BringUp/mainstreet/mainstreet_gui.py",                  ''),
    "MP1":                  ("BringUp/mp1/mpt_levels_log_gui.py",                     ''),
    "MP1_SEQ_LOG":          ("BringUp/mp1_seq/sequencer_log_gui.py",                  ''),
}
################################################################################
class BringUpApp():
    
    m_tkRoot = None         # Application root
    m_selBox = None         # Selection box
    
    def __init__(self):
        '''
            Main constructor for BringUp application
        '''
        
        # Creating application
        self.m_tkRoot = Tk()
        assert(self.m_tkRoot is not None)
        
        # Setting up the title
        self.m_tkRoot.title(PROGTITLE)
        
        # Minimal size:
        self.m_tkRoot.minsize(width = DEFAULT_MIN_H_SIZE, height = DEFAULT_MIN_V_SIZE)
        
        # Initializing controls
        self.__DrawControls__()
        
        # Entering main loop
        self.m_tkRoot.mainloop()
        
    # __init__()
#===============================================================================
    def __DrawControls__(self):
        '''
            Draw the controls
        '''
        
        # Resize policy propagation
        top = self.m_tkRoot.winfo_toplevel()        
        top.columnconfigure(0, weight=1)        
        top.rowconfigure(1, weight=1)
        self.m_tkRoot.grid()
        self.m_tkRoot.columnconfigure(0, weight=1)        
        self.m_tkRoot.rowconfigure(1, weight=1)
        
        self.m_tkRoot.grid_slaves(row = 1, column = 0)
        
    
        # Label for dropdown list
        Label(self.m_tkRoot, text = "Available Tools").grid(column = 0, row = 0, columnspan=3)
    
        #self.m_selBox = 
        self.m_selBox = Listbox(self.m_tkRoot)
        assert(self.m_selBox is not None)
        self.m_selBox.grid(column = 0, row = 1, columnspan = 3, sticky=N+E+S+W)

    
        vscroll = Scrollbar(self.m_tkRoot, command = self.m_selBox.yview, orient = VERTICAL)
        vscroll.grid(row = 1, column = 3, sticky = N+S)
        self.m_selBox.configure(yscrollcommand = vscroll.set)
        #self.m_selBox.config(state = DISABLED)

        # Adding the paths
        tool_keys = list(TOOL_PATHS.keys())
        tool_keys.sort()
        for k in tool_keys:
            self.m_selBox.insert(END, k)

        # Placeholder
        Label(self.m_tkRoot, text = "").grid(column = 0, row = 2, sticky=E+W)        
        
        # Run Button
        Button(self.m_tkRoot, text = "Run", width = 4, command = self.RunCommand).grid(column = 0, row = 3, sticky=W)
        
        # Placeholder
        Label(self.m_tkRoot, text = "", width=10).grid(column = 1, row = 3)
        
        # Exit Button
        Button(self.m_tkRoot, text = "Exit", width = 4, command = self.ExitCommand).grid(column = 2, row = 3, sticky = E)
    
            # Placeholder
        Label(self.m_tkRoot, text = "").grid(column = 0, row = 4, sticky=E+W)        
    
    # __DrawControls__()
#===============================================================================    
    def RunCommand(self):
        '''
            Handler for Run button
        '''
        
        cur_sel = self.m_selBox.curselection()
        # Ignore if nothing is selected
        if len(cur_sel) == 0:
            tkinter.messagebox.showerror("Selection Error", "No tool is selected to run")
            return
        
        for i in cur_sel:
            val = self.m_selBox.get(i)
            exe = TOOL_PATHS[val][0]
            arg = TOOL_PATHS[val][1]
            
            if os.path.isabs(exe) == False:
                exe = os.path.join(PROGPATH, exe)

            if not os.path.exists(exe):
                tkinter.messagebox.showerror('Data Error', "File " + exe + " does not exist.")
                return
                        
            ptn = sys.executable            
            cmd = "%(p)s %(c)s %(a)s" % {'p':ptn, 'c':exe, 'a':arg}
            
            try:
                pid = subprocess.Popen([cmd], shell = True).pid
            except OSError as e:
                tkinter.messagebox.showerror('OS Error', "Executing command:\n" + cmd + "\n" + str(e))
        
    # RunCommand()   
#===============================================================================    
    def ExitCommand(self):
        '''
            Handler for Exit button
        '''
        
        self.m_tkRoot.destroy()
        
    # ExitCommand()
################################################################################
if __name__ == "__main__":       
    curr_python_ver_maj = float(re.search('^\s*(\d+\.\d+)', sys.version).group(0))
    if (curr_python_ver_maj < PYTHON_VERSION_REQUIRED):
        errmsg = "%(p)s: Error: Python version %(av).1f is older than required version %(pv).1f. Exiting.\n" % {'p':PROGNAME, 'av':curr_python_ver_maj, 'pv': PYTHON_VERSION_REQUIRED}
        sys.stdout.write(errmsg)
        sys.exit(1)    
    
    import subprocess
    tkApp = BringUpApp()
    assert(tkApp is not None)
################################################################################

