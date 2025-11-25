#!/usr/bin/python3

# import the TK modules we need
import sys, os
import tkinter as tk
import tkinter.ttk as ttk
from datetime import datetime
from subprocess import PIPE,Popen
import re

pathname = os.path.dirname(os.path.abspath(sys.argv[0]))
failImage = pathname + "/images/fail.gif"
expiredImage = pathname + "/images/expired.gif"
unknownImage = pathname + "/images/unknown.gif"
statuspy = pathname + "/status.py"

class Application(tk.Frame):

# initialization of the main TK window
    def __init__(self, master=None):
        tk.Frame.__init__(self, master)
        #super().__init__(master)
        #self.master = master
        self.master.title( "SMC+ StatusTool")
        self.master.minsize(800, 400)
        self.pack()
        self.parsePDB()
        self.create_widgets()

# create the widgets in the main window
    def create_widgets(self):
        global slotName, slotIcon, slotIconText, slotPartNum, slotSerialNum, CalDate, slotInstrument, cages

# create a simple menu bar for saveing the data and exiting 
        menu = tk.Menu(self.master)
        self.master.configure(menu=menu)
        file = tk.Menu(menu)
        file.add_command(label = "Save Status", command = self.saveStatus)
        file.add_separator()
        file.add_command(label = "Exit", command=self.master.destroy)
        menu.add_cascade(label = "File", menu = file)

# help menu bar
        helpMenu = tk.Menu(self.master)
        helpMenu.add_command(label = "About...", command = self.displayHelp)
        menu.add_cascade(label = "Help", menu = helpMenu)

# add a scroll bar
        scrollbar = tk.Scrollbar( self.master, orient = "vertical")
        scrollbar.pack( side = "right", fill = "y" )

# create the tree for displaying the slot information
        tree = ttk.Treeview(self.master,columns=("Slot", "Instrument", "PartNumber", "SerialNumber", "CalDate"), yscrollcommand = scrollbar.set)
        tree.heading("Slot", text = "Slot", anchor = "w")
        tree.heading("Instrument", text = "Instrument", anchor = "w")
        tree.heading("PartNumber", text = "Part Number", anchor = "w")
        tree.heading("SerialNumber", text = "Serial Number", anchor = "w")
        tree.heading("CalDate", text = "CalDate", anchor = "w")
        tree.pack( side = "right", fill = "both", expand = "true")
        tree.column('#0', width=120, stretch=0)

# need to tell the scroll bar it is connected to the tree
        scrollbar.config ( command = tree.yview )

# populate the tree with the slot information from the PDB
        tree.insert( "", 1, "Configuration", text = "Configuration", open = "true")
        slot = 0
        
        for key in sorted(iter(cages.keys())):
            tree.insert( "Configuration", key + 1, "Cage" + str(key), text = "Cage " + str(key), open = "true")

            while slot <= int(cages[key]):
                tree.insert( "Cage" + str(key), slot,  image = slotIcon[slot], values = (slotName[slot], slotInstrument[slot], slotPartNum[slot], slotSerialNum[slot], slotCalDate[slot]) )
                slot += 1
  
#  THIS IS THE FUNCTION THAT WILL PARSE THE PDB AND LOAD THE VARIABLES FOR DISPLAYING
#  1.  need to find the right status to report and load icons for each one - see Ben White
#  2.  need to find out how to get the tester name for display
#  3.  need to find out how to determine if cage 1 (the second cage) is present
#  4.  need to load the data into the variables
    def parsePDB ( self ) :

# initialize all the slot information from the pdb for display
        global slotName, slotIcon, slotIconText, slotPartNum, slotSerialNum, slotCalDate, testerType, slotInstrument, hostName, cages
        passIcon = tk.PhotoImage()
        failIcon = tk.PhotoImage(file = failImage)
        expireIcon = tk.PhotoImage(file = expiredImage)
        unknownIcon = tk.PhotoImage(file = unknownImage)
        pid = os.getpid()
        tmpFile = "/tmp/un" + str(pid)
        cmd = statuspy + " > " + tmpFile
        retc = os.system(cmd)
        with open(tmpFile) as f:
            oss = f.read().rstrip()
        output = oss
        cmd = "rm -f  " + tmpFile
        os.system(cmd)
        #retc = os.system("statuspy")
        #proc = Popen([statuspy], stdout=PIPE)
        #print "LL"
        #output = proc.communicate()[0].rstrip()
        #print "output" + output
        #if proc.returncode: 
        #    sys.exit()
        retCode = int(retc)
        if retc > 0:
            print ("Exiting " + str(retCode))
            sys.exit()
        slot = 0
        cage1_present = True

        slotName = [ "" ]
        slotInstrument = [ "" ]
        slotIcon = [ "" ]
        slotIconText = [ "" ]
        slotPartNum = [ "" ]
        slotSerialNum = [ "" ]
        slotCalDate = [ "" ]
        
        cages = {} 

        testerType = "" 
        hostName = ""
         
        cageCnt = -1

        lines = output.split('\n')
        for line in lines:
            if not line:
                continue

            if 'Cage' in line:
                cageCnt += 1
                continue
            
            if  not testerType and 'Tester Type' in line:
                m = re.search('Tester Type: (.*)', line)
                testerType = m.group(1)
                continue

            if not hostName and 'Host' in line:
                m = re.search('Host: (.*)', line)
                hostName = m.group(1)
                continue

            else:
                cages[cageCnt] = slot;
                fields = line.split()
                slotName.insert(slot, "Slot " + fields[0])
                slotInstrument.insert(slot, fields[1])
                if fields[2] == 'pass':
                    slotIcon.insert(slot,  passIcon)
                    slotIconText.insert(slot, "pass")
                elif fields[2] == 'fail':
                    slotIcon.insert(slot,  failIcon)
                    slotIconText.insert(slot, "failed")
                elif fields[2] == 'expired':
                    slotIcon.insert(slot,  expireIcon)
                    slotIconText.insert(slot, "expired")
                else:
                    slotIcon.insert(slot,  unknownIcon)
                    slotIconText.insert(slot ,"unknown") 
                slotPartNum.insert(slot, fields[3])
                slotSerialNum.insert(slot, fields[4])
                slotCalDate.insert(slot, fields[5])
                slot += 1
     
    #  display help popup window
    def displayHelp(self):
        aboutWindow = tk.Toplevel()
        aboutWindow.title("About")
        aboutWindow.minsize(300, 150);
        tree = ttk.Treeview(aboutWindow, columns=( "Annotation"))
        tree.heading("#0", text="Symbol", anchor="w")
        tree.heading("Annotation", text = "Annotation", anchor = "w")
        tree.pack( side = "right", fill = "both", expand = "true")
        
        passIcon = tk.PhotoImage()
        failIcon = tk.PhotoImage(file = failImage)
        expireIcon = tk.PhotoImage(file = expiredImage)
        unknownIcon = tk.PhotoImage(file = unknownImage)
        
        tree.insert('', 0, text = "Blank", image = passIcon, values=("Pass") )
        tree.insert('', 1, image = failIcon, values=("Failed") )
        tree.insert('', 2, image = expireIcon, values=("Expired") )
        tree.insert('', 3, image = unknownIcon, values=("Unknown") )
        
        tree.configure(selectmode='none')
         
        aboutWindow.mainloop()

    #  this routine will save the data to a file
    def saveStatus(self):
        global slotName, slotIcon, slotIconText, slotPartNum, slotSerialNum, slotCalDate, testerType, slotInstrument, hostName, cages

        f = open( hostName + "-SMC+Status", "w")
	
        date = datetime.now()
        now = date.strftime("%c")
        f.writelines( now + "\n" )
        f.writelines( "Host: " + hostName + "\n" )
        f.writelines( "Tester : " + testerType + "\n" )
        f.writelines(    "    %-8s %-30s %-10s %-11s %-13s %-13s\n" % ("Slot", "Instrument", "Status", "Part Number", "Serial Number", "Cal Date"))
        
        slot = 0
        for key in sorted(cages.iterkeys()):
            f.writelines("Cage " + str(key) + "\n" )

            while slot <= cages[key] :   
                f.writelines("    %-8s %-30s %-10s %-11s %-13s %-13s\n" % (slotName[slot], slotInstrument[slot], slotIconText[slot], slotPartNum[slot], slotSerialNum[slot], slotCalDate[slot]))
                slot += 1
        
        f.close()

# main code that starts up TK and the root window
root = tk.Tk()
#root.tk.call('wm','iconphoto',root._w,tk.PhotoImage(file='pass.gif'))
app = Application(master=root)
app.mainloop()
