#!/usr/bin/python3
################################################################################
import sys
import os
import re
import platform
import string



################################################################################
PROGNAME = os.path.basename(sys.argv[0])
PROGVER = "0.1"
PROGTITLE = "BringUp Text Viewer" + ' ' + PROGVER
PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
GENERAL_COL_SEP = 4
################################################################################
from tkinter import *
################################################################################
class TextViewer():
    
    m_dtText = None
    m_tkRoot = None
    
    def __init__(self, data = {}, read_only = False, min_hsize = 640, min_vsize = 480):
        '''
        '''
        
        self.m_tkRoot = Tk()
        assert(self.m_tkRoot is not None)
        
        self.m_tkRoot.title(PROGTITLE)
        
        self.m_tkRoot.minsize(width = min_hsize, height = min_hsize)
        
        self.__draw_controls__()
        
        self.__draw_data__(data, read_only)
        
        self.m_tkRoot.mainloop()
        
    # __init__
################################################################################
    def __draw_controls__(self):
        '''
        '''
        
        top = self.m_tkRoot.winfo_toplevel()
        top.columnconfigure(0, weight=1)
        top.rowconfigure(0, weight=1)
        
        self.m_tkRoot.columnconfigure(0, weight=1)
        self.m_tkRoot.rowconfigure(0, weight=1)
        
        self.m_dtText = Text(self.m_tkRoot, bg = "white")
        assert(self.m_dtText is not None)
        
        self.m_dtText.grid(row = 0, column = 0, sticky = N+E+S+W)
        
        switch_vscroll = Scrollbar(self.m_tkRoot, command = self.m_dtText.yview, orient = VERTICAL)
        switch_vscroll.grid(row = 0, column=1, sticky = N+S)
        self.m_dtText.configure(yscrollcommand = switch_vscroll.set, state = DISABLED, wrap = NONE)
        #
        switch_hscroll = Scrollbar(self.m_tkRoot, command = self.m_dtText.xview, orient = HORIZONTAL)        
        switch_hscroll.grid(row = 1, column=0, sticky = W+E)
        self.m_dtText.configure(xscrollcommand = switch_hscroll.set)
        #

        Button(self.m_tkRoot, text = "Close", width = 6, command = self.m_tkRoot.destroy).grid(row = 2, column=0, columnspan = 2)
        
        
    # __draw_controls__
################################################################################
    def __draw_data__(self, data = {}, read_only = False):
        '''
        '''
    
        strdata = self.__format_data__(data)
    
        self.m_dtText.config(state = NORMAL)
        self.m_dtText.delete(1.0, END)
        self.m_dtText.insert(END, str.join("\n", strdata))
        if read_only:
            self.m_dtText.config(state = DISABLED)
                             
    
    
    # __draw_data__()
################################################################################
    def __format_data__(self, data = {}):
        '''
        '''

        maxlen = len("Alias")
        alist = list(data.keys())
                
        alist.sort()
        
        for a in alist:
            alen = len(a)
            if alen > maxlen:
                maxlen = alen

        strlist = list()
        
        
        maxstrlen = 0
        
        for a in alist:
            name = a
            val = data[a]
            
            alen = len(a)
            seplen = GENERAL_COL_SEP + maxlen - alen
            sep = str.center("", seplen, " ")
            
            str_out = name + sep + val
            mlen = len(str_out)
            if (mlen > maxstrlen):
                maxstrlen = mlen

            strlist.append(str_out)

        title_sep_len = GENERAL_COL_SEP + maxlen - len("Alias")
        title_sep_str = str.center("", title_sep_len, " ")
        title_str_out = "Alias" + title_sep_str + "Description"
        title_str_len = len(title_str_out)
        title_delimiter = str.center("", title_str_len, "=")
    
        strlist.insert(0, title_delimiter)
        strlist.insert(0, title_str_out)
    

        return strlist
        
    # __format_data__()
################################################################################
    
    
    
    
    
# End of class TextViewer
if __name__ == "__main__":
    
    
    tkApp =TextViewer()
    assert(tkApp is not None)
    
    sys.exit(0)

