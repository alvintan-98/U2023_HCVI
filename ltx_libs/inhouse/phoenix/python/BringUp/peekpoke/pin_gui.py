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

global grpname
grpname = ' '
global pinmode
pinmode =0
global unNameRscCount
unNameRscCount=0

cb =[]
cb_v=[]
rb =[]
rb_v=[]
#pin = arry_pin
#pindir = arry_pdir
global rsrc
class PinSelect (Toplevel):

    m_pinSel = None
    m_selPin = ""

    def __init__(self, parent, wind_shift_x = 50, wind_shift_y = 50):
        '''
        '''
    #global unNameRscCount
        Toplevel.__init__(self, parent)
        self.transient(parent)

        self.title('Resource Selection Dialog')

        # Setting minimal allowable size for main window
        self.minsize(width = DEFAULT_MIN_W_SIZE, height = DEFAULT_MIN_H_SIZE)

        self.parent = parent
        self.result = None

        body = Frame(self)
        self.initial_focus = self.body(body)

    #unNameRscCount=0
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
        n=0
        k=3

        global evenChGrp
        self.grid()

        self.rowconfigure(1, weight = 1)
        self.columnconfigure(0, weight = 1)

        #Text window
        self.text=Text(self, width=40, height=20)
        self.text.grid(row =1, column = 0, columnspan=3, sticky=N+E+W+S)

        # Labels
        Label(self, text = "Resource Select").grid(row = 0, column = 0, columnspan=3)
    
    
        cb_v.append(IntVar())
        self.c1=Checkbutton(self, text = "All Resource", variable = cb_v[0],command=self.checkboxstate, onvalue =1, offvalue =0, selectcolor="green")
        cb.append(self.c1)
        self.text.window_create("end", window=self.c1)
        self.text.insert("end", "   ")    
        arry_pin.append(0) #check box status = 0 by default
        cb[-1].deselect()  # uncheck check box initialy

    

        cb_v.append(IntVar())
        self.c1=Checkbutton(self, text = "Even Ch Resource", variable = cb_v[1],command=self.checkboxstate, onvalue =1, offvalue =0, selectcolor="yellow")
        cb.append(self.c1)
        self.text.window_create("end", window=self.c1)
        self.text.insert("end", "   ")    
        arry_pin.append(0) #check box status = 0 by default
        cb[-1].deselect()  # uncheck check box initialy



        cb_v.append(IntVar())
        self.c1=Checkbutton(self, text = "Odd Ch Resource", variable = cb_v[2],command=self.checkboxstate, onvalue =1, offvalue =0, selectcolor="red")
        cb.append(self.c1)
        self.text.window_create("end", window=self.c1)
        self.text.insert("end", "   ")    
        arry_pin.append(0) #check box status = 0 by default
        cb[-1].deselect()  # uncheck check box initialy
    
    


        m=len(rsrc)
        
        while (n < m):
            cb_v.append(IntVar())  
            #rb_v.append(IntVar())
        
            
        
            self.c1=Checkbutton(self, text = rsrc[n], variable = cb_v[k],command=self.checkboxstate, onvalue =1, offvalue =0, selectcolor="green")
            cb.append(self.c1)
            
                
            self.text.window_create("end", window=self.c1)
            self.text.insert("end", "   ")
            
            
            arry_pin.append(0) #check box status = 0 by default
            cb[-1].deselect()  # uncheck check box initialy
                
    
        
            n=n+1
            k=k+1
                

        slot_vscroll = Scrollbar(self, command = self.text.yview, orient = VERTICAL)
        slot_vscroll.grid(row = 1, column = 3,sticky = N+S)
        slot_hscroll = Scrollbar(self, command = self.text.xview, orient = HORIZONTAL)
        slot_hscroll.grid(row = 2, column = 0, columnspan=3, sticky = E+W)
    
        self.text.config(xscrollcommand = slot_hscroll.set)
        self.text.config(yscrollcommand = slot_vscroll.set)

        # Command input control
        self.m_cmdEntry = Entry(self,  bg = "white")
        self.m_cmdEntry.grid(row = 4, column = 0, columnspan = 5, sticky = E+W)
        #Return key needs a special binding to be handle correctly
        self.m_cmdEntry.bind('<Return>', self.EnterCommand)
        #self.m_cmdEntry.bind('<Up>', self.UpArrow)
        #self.m_cmdEntry.bind('<Down>', self.DownArrow)

    

        Label(self, text = "").grid(row = 3, column = 0)

        Button(self, text = "OK", width=6, command = self.ok, default = ACTIVE, bg='green').grid(row = 4, column = 5, sticky = E)    
        n=0
        k=3

    # pinset()

    #===========================================================================
    def GetCommand(self):
        '''
        '''

        return self.m_cmdEntry.get().lstrip(' ').rstrip(' ')

    # GetCommand()

   #===========================================================================
    def EnterCommand(self, ev):
        '''
            Handler for <ENTER> key pressed event
        '''
        global grpname
        grpname=self.GetCommand()
        self.CleanCommand()

    # EnterCommand()
    
    #===========================================================================
    def CleanCommand(self):
        '''
        '''

        self.m_cmdEntry.delete(0, END)

    # CleanCommand()
    #===========================================================================

    def checkboxstate(self):

        global pinmode
        for n, item in enumerate(cb):
            arry_pin[n]=(cb_v[n].get())


    
        if(arry_pin[0] == 1):
            m=1
            while(m < len(cb)):
                cb_v[m].set(0)
                #cb[m].deselect()
                m=m+1
        
            pinmode=1
                        
        elif(arry_pin[1] == 1):
            m=2
            cb_v[0].set(0)
            #cb[0].deselect()
            while(m < len(cb)):
                cb_v[m].set(0)
                #cb[m].deselect()
                m=m+1
    
            pinmode=2
            
        elif(arry_pin[2] == 1):
            m=3
            j=3
    
            cb_v[0].set(0)
            cb_v[1].set(0)
            #cb[0].deselect()
            #cb[1].deselect()
            while(m < len(cb)):
                cb_v[m].set(0)
                #cb[m].deselect()
                m=m+1
            pinmode=3        
    
        else:
            pinmode=0
    
        

    #print ("arry_pin: ", arry_pin)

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
        global grpname
        grpname=self.GetCommand()
    
    
        self.withdraw()
        self.cancel()
    # ok()  
    #===========================================================================
    '''    
    def ProcessCommand(self, cmd, add_to_stack = True):
        
        

        if cmd == '':
            return

        full_refresh = True

        status = sequencer_log_parser.parse(cmd)
        if status == False:
            err_line = sequencer_log_parser.getLastError()
            self.SetStatus(err_line, True)
            return False
        else:
            if add_to_stack:
                self.AddCommandToStack(cmd)
                self.SetStatus('Command OK', False)

            self.RefreshData(full_refresh)

    # ProcessCommand()
    '''

    #===========================================================================
    def cancel(self, event = None):
        '''
        '''

        self.parent.focus_set()
        self.destroy()

    # cancel()

#===================================================================================
def pinvalue():

    #arry_pin.pop(0)
    #arry_pin.pop(1)
    #arry_pin.pop(2)

    pin = arry_pin
    #print ("pin before pop: ",pin)

    #pin.pop(0)
    #pin.pop(1)
    #pin.pop(2)

    #cb=[]
    #cb_v=[]
    #arry_pin =[]
    #print ("pin after pop: ",pin)
    
    return pin
#====================================================================================
def pindirvalue():

    #arry_pin.pop(0)
    #arry_pin.pop(1)
    #arry_pin.pop(2)

        pindir = arry_pdir

        return pindir

def listrsrcs(rsrcs):
    global rsrc
    rsrc=[]
    rsrc = rsrcs

    return True
#============================================================================
def groupname():

    global unNameRscCount

    if(pinmode==1 and grpname ==''):
        group_name = 'ALL_Rsc'

    elif(pinmode==2 and grpname ==''):
        group_name = 'EVEN_Rsc'

    elif(pinmode==3 and grpname ==''):
        group_name = 'ODD_Rsc'
    elif(pinmode==0 and grpname ==''):
        group_name = 'UnNamedGroup_' + str(unNameRscCount)
        unNameRscCount = unNameRscCount+1
    else:
        group_name = grpname
        group_name = group_name.replace(" ","_")

    return group_name
       
#==pinmode=========================================================================

#============================================================================
def pinMode():
        
    pin_mode = pinmode

    return pin_mode
       
#==========================================================================
