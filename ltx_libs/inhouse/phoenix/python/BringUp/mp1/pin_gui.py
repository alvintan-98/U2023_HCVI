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

arry_pin = []
arry_pdir = []
cb =[]
cb_v=[]
rb =[]
rb_v=[]
#pin = arry_pin
#pindir = arry_pdir
class PinSelect (Toplevel):

    m_pinSel = None
    m_selPin = ""

    def __init__(self, parent, wind_shift_x = 50, wind_shift_y = 50):
        '''
        '''

        Toplevel.__init__(self, parent)
        self.transient(parent)

        self.title('PIN Selection Dialog')

        # Setting minimal allowable size for main window
        self.minsize(width = DEFAULT_MIN_W_SIZE, height = DEFAULT_MIN_H_SIZE)

        self.parent = parent
        self.result = None

        body = Frame(self)
        self.initial_focus = self.body(body)

        #self.setdata()
        self.pinset()

        self.grab_set()
        if not self.initial_focus:
            self.initial_focus = self

        self.protocol("WM_DELETE_WINDOWS", self.cancel)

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
    def pinset(self):
        '''
        '''

        self.grid()

        self.rowconfigure(1, weight = 1)
        self.columnconfigure(0, weight = 1)

        #Text window
        self.text=Text(self, width=40, height=20)
        self.text.grid(row =1, column = 0, columnspan=3, sticky=N+E+W+S)


        # Labels
        Label(self, text = "Pin Select").grid(row = 0, column = 0, columnspan=3)
    

        n=0
        while (n<32):
            cb_v.append(IntVar())  
            rb_v.append(IntVar())
        
            self.c1=Checkbutton(self, text ="Pin"  + str(n), variable = cb_v[n],command=self.checkboxstate, onvalue =1, offvalue =0, selectcolor="green")
            cb.append(self.c1)
        
    
                
            self.r1 = Radiobutton(self, text="IN", variable=rb_v[n], value=1,command=self.radiobuttonnstate, selectcolor="red")#, state=DISABLED)
            rb.append(self.r1)
            self.r1.deselect()
        
            self.r2 = Radiobutton(self, text="OUT", variable=rb_v[n], value=2,command=self.radiobuttonnstate, selectcolor="blue")#,state=DISABLED)
            rb.append(self.r2)
            self.r2.deselect()
            self.r3 = Radiobutton(self, text="bidir", variable=rb_v[n], value=3,command=self.radiobuttonnstate, selectcolor="yellow")#,state=DISABLED)
            rb.append(self.r3)
            self.r3.deselect()

            self.r4 = Radiobutton(self, text="FV", variable=rb_v[n], value=4,command=self.radiobuttonnstate, selectcolor="black")#, state=DISABLED)
            rb.append(self.r4)
            self.r4.deselect()

            self.r5 = Radiobutton(self, text="FI", variable=rb_v[n], value=5,command=self.radiobuttonnstate, selectcolor="orange")#, state=DISABLED)
            rb.append(self.r5)
            self.r5.deselect()



        
            self.text.window_create("end", window=self.c1)
            self.text.insert("end", "   ")
            self.text.window_create("end", window=self.r1)
            self.text.insert("end", "   ")
            #rb[-1].deselect() # uncheck radio button initialy
            self.text.window_create("end", window=self.r2)
            self.text.insert("end", "   ")
            #rb[-1].deselect() # uncheck radio button initialy
            self.text.window_create("end", window=self.r3) #placing in text window
            self.text.insert("end", "   ") #one check box and three radio buttons per line\

            self.text.window_create("end", window=self.r4) #placing in text window
            self.text.insert("end", "   ") #one check box and three radio buttons per line
            self.text.window_create("end", window=self.r5) #placing in text window
            self.text.insert("end", "\n") #one check box and three radio buttons per line


            rb[-1].deselect() # uncheck radio button initialy

            arry_pin.append(0) #check box status = 0 by default
            cb[-1].deselect()  # uncheck check box initialy
            arry_pdir.append(0) #radio button status =0 by defult
            #rb[-1].deselect() # uncheck radio button initialy
            #rb[-1].invoke()        

    
            n=n+1
        #if (c1.state()=='disabled'):
        #    r1 = Radiobutton(self, text="IN", variable=rb_v[n-1], value=1,command=self.radiobuttonnstate,state=NORMAL)
                #    r2 = Radiobutton(self, text="OUT", variable=rb_v[n-1], value=2,command=self.radiobuttonnstate,state=NORMAL)
                #    r3 = Radiobutton(self, text="bidir", variable=rb_v[n-1], value=3,command=self.radiobuttonnstate,state=NORMAL)
        

        slot_vscroll = Scrollbar(self, command = self.text.yview, orient = VERTICAL)
        slot_vscroll.grid(row = 1, column = 3,sticky = N+S)
        slot_hscroll = Scrollbar(self, command = self.text.xview, orient = HORIZONTAL)
        slot_hscroll.grid(row = 2, column = 0, columnspan=3, sticky = E+W)
    
        self.text.config(xscrollcommand = slot_hscroll.set)
        self.text.config(yscrollcommand = slot_vscroll.set)



        Label(self, text = "").grid(row = 3, column = 0)

        Button(self, text = "OK", width=6, command = self.ok, default = ACTIVE).grid(row = 4, column = 1, sticky = E)    

    # pinset()
    #===========================================================================
    def checkboxstate(self):
        #print ("Enableing radio buttons")
        #rb[4].config(state=NORMAL)
        #self.r1.config(state=NORMAL)
        #self.r2.config(state=NORMAL)
        #self.r3.config(state=NORMAL)
        for n, item in enumerate(cb):
            arry_pin[n]=(cb_v[n].get())
    #================================================================================    
    def radiobuttonnstate(self):
        for k, item in enumerate(rb_v):
            if(arry_pin[k] ==0):
                arry_pdir[k]=0
            else:
                arry_pdir[k]=(rb_v[k].get())
    #============================================================================
    def ok(self, event = None):
        '''
        '''
    
        #print ("rb_v: ", rb_v)
        #print ("==========================================================================")
        #print ("rb: ", rb)
        #print ("==========================================================================")
        #print ("arry_pdir: ", arry_pdir)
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

#===================================================================================
def pinvalue():
    pin = arry_pin
    
    return pin
#====================================================================================
def pindirvalue():
    pindir = arry_pdir

    return pindir



