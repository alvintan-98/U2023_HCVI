#!/usr/bin/python3
#
# help('modules')
import tkinter as tk
import tkinter.messagebox as tkMessageBox
import argparse
import glob
import time


def rlyNumFormat(number):
    if number >= 1000 and number < 1000000:
        newFormat = str((number/1000)) + 'K'
    elif number >= 1000000:
        newFormat = str((number/1000000)) + 'M'
    else:
        newFormat = str(number)
    return newFormat

def GUIRlyCnt(inputFilePath, outputFilePath):

    f = open(inputFilePath, 'r')
    lines = f.readlines()
    f.close()

    # Use <list> to save the relay inforamtion
    # relayList include Name+Number
    relayList = []
    titleInfo = ''
    for line in lines:
        index = lines.index(line)
        # index==0. Ex: title FPVI Slot 12 SN1234444
        if (index == 0):
            # split(): seperate by space
            lineList = line.split()
            titleInfo = lineList[1]+' '+lineList[2]+' '+lineList[3]+' '+lineList[4]+' '+lineList[5]
        # index!=0. Ex: K2000 20k
        else:
            relayList.append(line)
            
    #print(titleInfo)
    #print(relayList)
    #print(len(relayList))
    
    num_columns = 10  # Fixed number of columns
    num_relay = len(relayList)
    num_rows = (num_relay + num_columns - 1) // num_columns  # Calculate number of rows
    
    dimension = int(len(relayList) ** 0.5) + 1
    # window size for UI control
    if dimension < 5:
        dimension = 5



    # chkBtnSize: width & height of checkBtn
    chkBtnSizeW = 150
    chkBtnSizeH = 35
    #print(dimension)

    # Create GUI
    window = tk.Tk()
    window.title(titleInfo)
    width = num_columns * chkBtnSizeW
    height = (num_rows + 2) * chkBtnSizeH
    window.geometry("")
    window.resizable(True, True)

    # Create checkbutton base on relayList
    for i in range(0,len(relayList)):
        #print(i):0,1..7
        lineList = relayList[i].split()
        btnInfo = lineList[0]+'\n'+rlyNumFormat(int(lineList[1]))

        globals()['var'+str(i)] = tk.IntVar()
        globals()['chkBtn'+str(i)] = tk.Checkbutton(window, text=btnInfo, justify='left',
                                                    variable=globals()['var'+str(i)],
                                                    onvalue=1, offvalue=0)
                                                    
        # Calculate row and column positions
        row = i // num_columns
        column = i % num_columns
        globals()['chkBtn' + str(i)].grid(row=row, column=column, sticky='w')  # Use grid instead of place
        globals()['chkBtn' + str(i)].deselect()
        

    # <SelectAll> checkButton : Select all the relay checkbutton
    varSelectAll = tk.IntVar()
    window.update_idletasks()
    
    # Filter check button when 'Entry' is matching and filter out those nonmatching
    def filterChkBtn():
        filterName = filterEntry.get()
        for i in range(num_relay):
            if filterName not in relayList[i]:
                globals()['chkBtn' + str(i)].grid_forget()  # Hide the button
        window.update_idletasks()

    def showAllChkBtn():
        #filterName = filterEntry.get()
        for i in range(num_relay):
            row = i // num_columns
            column = i % num_columns
            globals()['chkBtn' + str(i)].grid(row=row, column=column, sticky='w')  # Show the button again
        window.update_idletasks()


    def selectAllChkBtn():
        showAllChkBtn()
        for i in range(num_relay):
            if varSelectAll.get() == 1:
                globals()['chkBtn' + str(i)].select()
            else:
                globals()['chkBtn' + str(i)].deselect()
        window.update_idletasks()

    # Filter function: Entry+FilterBtn+ShowAllBtn
    filterEntry = tk.Entry(window, width=7)
    filterEntry.grid(row=num_rows, column=8)

    btnFilter = tk.Button(window, text='Filter', command=filterChkBtn)
    btnFilter.grid(row=num_rows, column=9)

    btnShowAll = tk.Button(window, text='ShowAll', command=showAllChkBtn)
    btnShowAll.grid(row=num_rows, column=10)

    chkBtnSelectAll = tk.Checkbutton(window, text='SelectAll', justify='left',
                                      variable=varSelectAll, onvalue=1, offvalue=0, command=selectAllChkBtn)
    chkBtnSelectAll.grid(row=num_rows, column=7)

    # <Submit> Botton command: Write those selected checkbutton into the reset file and unselect checkbutton
    def rstRlyCnt():
        rstRlyList = []
        for i in range(0,len(relayList)):
            if globals()['var'+str(i)].get()==1:
                rstRlyInfo = relayList[i].split()
                rstRlyList.append(rstRlyInfo[0])
        #print(rstRlyList)

        if len(rstRlyList) == 0:
            tkMessageBox.showinfo('Submit', 'No Seleted Relay')
            return False

        message = 'Are you sure to reset relay counter:'
        confirm = False
        if len(rstRlyList) == len(relayList):
            message += "All relay"
            confirm = tkMessageBox.askyesno('Submit', message)
        else:
            for i in range(0,len(rstRlyList)):
                if i==0:
                    message += rstRlyList[i]
                else:
                    message += (','+rstRlyList[i])
            confirm = tkMessageBox.askyesno('Submit', message)

        if confirm == True:
            f = open(outputFilePath, 'w')
            f.write('title '+titleInfo+'\n')
            for i in range(0,len(rstRlyList)):
                f.write(rstRlyList[i]+'\n')
            # Toggle the selected check button
            for i in range(0,len(relayList)):
                if globals()['var'+str(i)].get()==1:
                    globals()['chkBtn'+str(i)].toggle()
            f.close()
            window.destroy()
    
    btnSubmit = tk.Button(window, text='Submit', command= rstRlyCnt)
    btnSubmit.grid(row=num_rows + 1, column=0, columnspan=num_columns)
    
    window.mainloop()

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument("-rd", "--inputFilePath", help="Relay counter input file")
    parser.add_argument("-wr", "--outputFilePath", help="Relay reset output file")
    args =parser.parse_args()

    if args.inputFilePath and args.outputFilePath:
        GUIRlyCnt(args.inputFilePath, args.outputFilePath)
    else:
        print('Please input correct argument')
