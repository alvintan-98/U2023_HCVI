#!/usr/bin/python3
################################################################################
# Including TK staff
from tkinter import *

################################################################################
# This is supported Python version to check for
PYTHON_VERSION_REQUIRED = 3.0

# The minimal size window can resized to
DEFAULT_MIN_W_SIZE = 170
DEFAULT_MIN_H_SIZE = 275

class SlotChooser (Toplevel):

    m_slotSel = None
    m_selSlot = ""

    def __init__(self, parent, slots = [], wind_shift_x = 50, wind_shift_y = 50):
        '''
        '''

        Toplevel.__init__(self, parent)
        self.transient(parent)

        self.title('Slot Selection Dialog')

        # Setting minimal allowable size for main window
        self.minsize(width = DEFAULT_MIN_W_SIZE, height = DEFAULT_MIN_H_SIZE)

        self.parent = parent
        self.result = None

        body = Frame(self)
        self.initial_focus = self.body(body)

        #self.setdata()
        self.controlset(slots)

        self.grab_set()
        if not self.initial_focus:
            self.initial_focus = self

        self.protocol("WM_DELETE_WINDOWS", self.cancel)

        #x = parent.winfo_screenwidth() / 2 - DEFAULT_MIN_W_SIZE / 2
        #y = parent.winfo_screenheight() / 2 - DEFAULT_MIN_H_SIZE / 2
        #self.geometry(parent.winfo_rootx() + x, parent.winfo_rooty() + y)
        self.geometry("+%d+%d" % (parent.winfo_rootx() + wind_shift_x,
                                  parent.winfo_rooty() + wind_shift_y))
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
    def controlset(self, slots):
        '''
        '''

        self.grid()

        self.rowconfigure(1, weight = 1)
        self.columnconfigure(0, weight = 1)

        # Labels
        Label(self, text = "Slot.Instrument").grid(row = 0, column = 0, columnspan=3)

        self.m_slotSel = Listbox(self, exportselection = 0)
        self.m_slotSel.grid(row =1, column = 0, columnspan=3, sticky=N+E+W+S)
        slot_vscroll = Scrollbar(self, command = self.m_slotSel.yview, orient = VERTICAL)
        slot_vscroll.grid(row = 1, column = 3,sticky = N+S)
        slot_hscroll = Scrollbar(self, command = self.m_slotSel.xview, orient = HORIZONTAL)
        slot_hscroll.grid(row = 2, column = 0, columnspan=3, sticky = E+W)

        slots.sort()

        for slot in slots:
            self.m_slotSel.insert(END, slot)

        self.m_slotSel.config(xscrollcommand = slot_hscroll.set)
        self.m_slotSel.config(yscrollcommand = slot_vscroll.set)

        Label(self, text = "").grid(row = 3, column = 0)

        Button(self, text = "OK", width=6, command = self.ok, default = ACTIVE).grid(row = 4, column = 1, sticky = E)

    # controlset()
    #===========================================================================

    def ok(self, event = None):
        '''
        '''
        cur_sel = self.m_slotSel.curselection()

        if len(cur_sel) != 0:
            sel_index = cur_sel[0]
            self.m_selSlot = self.m_slotSel.get(sel_index)

        self.withdraw()
        self.cancel()

    # ok()
    #===========================================================================
    def cancel(self, event = None):
        '''
        '''

        self.parent.focus_set()
        self.destroy()

    # cancel()
