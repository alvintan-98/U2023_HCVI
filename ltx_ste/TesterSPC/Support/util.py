import re
import sys
import os
import commands
import getopt
import copy
import gzip
import string

'''util-> python module that contains the following classes and functions:
m_grep -> 
    intent is to grep a regexp pattern from a text_window dump, list of strings, or single string, this class is used in many other classes 

Strip_C_Comments -> 
    To counter cases such as an object defined with comments and/or cases of redundancy and unused code, strip out all C like comments,
    C++ comments, and #if 0 blocks.  Might have to add #if False blocks to list.

CaptureBlocks ->
    Tag the start and stop of a block, such as a C function, enVision Object, vector field of a Catalyst IMAGE test pattern, etc.

Join_M_Lines ->
    In order to speed up analysis of multi-line statements that terminate with a character such as a semicolon (think tl, c, c++, etc), this
    class joins statements that contain multiple lines into 1.  This is especially handy with digital pattern files, where op-codes and labels
    on one line are followed by analog hdw calls, ac microcodes and channel data on 1 or more lines.

FileUtils(FileStats) -> FileUtils inherits FileStats, functions based on os module for miscellaneous things like determining and resolving 
    absolute path of a file, evaluating it's timestamp, boolean functions such as is_file, is_path_relative, and append_to_file.

find_index, sort_numbers, my_sort, sort_unique, split_list, _list_copy, _list_reduce, _dictionary_copy, _dictionary_reduce, 
PrettyPrint''' 

#functions
#
def int2bin(n, count=24):
    '''returns the binary of integer n, using count number of digits'''
    return "".join([str((n >> y) & 1) for y in range(count-1, -1, -1)])

def utp_average(inAry,utps):
    '''utp_average(inAry, num_utps)
pass in a list of floats and the number of utps to average into 1 utp cycle.'''
    effective_N = len(inAry)/utps
    utpRange, elementRange = range(utps), range(effective_N)
    outAry = inAry[:effective_N]
    for i in utpRange: outAry = [ (outAry[j]+inAry[i*effective_N+j])/2.0 for j in elementRange ]
    return(outAry)

def my_split(a_string,delim='\s*', include_empties=False):
    search_pattern = re.compile(delim)
    m = re.split(search_pattern,a_string)
    if len(m)>0:
        if not include_empties: a_list = [ a_string for a_string in m if len(a_string)>0 ]
        else: a_list = [ a_string for a_string in m ]
        return(a_list)
    else:
        return(a_string)

def pretty_format(a_list, delimeter=':', joint='', do_left_just=True):
    '''pretty_format(a_list[, delimeter=':', joint=''])
pass in a list of strings with each string consisting of sub strings seperated
by a delimeter such as ':', a friendlier to the eyes list is returned, i.e.
a_list=['PinName:Direction:ChainName:ChainLength',
        'EXT_DATA0:scan_in_pin:ChainLength1:2141', 
        'EXT_ADR0:scan_out_pin:ChainLength1:2141',
        'EXT_DATA1:scan_in_pin:ChainLength2:2141',
        'EXT_ADR1:scan_out_pin:ChainLength2:2141', 
        'EXT_DATA2:scan_in_pin:ChainLength3:2141', 
        'EXT_ADR2:scan_out_pin:ChainLength3:2141', 
        'EXT_DATA3:scan_in_pin:ChainLength4:2141', 
        'EXT_ADR3:scan_out_pin:ChainLength4:2141', 
        'EXT_DATA4:scan_in_pin:ChainLength5:2141', 
        'EXT_ADR4:scan_out_pin:ChainLength5:2141', 
        'EXT_DATA5:scan_in_pin:ChainLength6:2141', 
        'EXT_ADR5:scan_out_pin:ChainLength6:2141', 
        'EXT_DATA6:scan_in_pin:ChainLength7:2141', 
        'EXT_ADR6:scan_out_pin:ChainLength7:2141', 
        'EXT_DATA7:scan_in_pin:ChainLength8:2141', 
        'EXT_ADR7:scan_out_pin:ChainLength8:2141']
would return a list:
['PinName  : Direction   : ChainName   : ChainLength', 
 'EXT_DATA0: scan_in_pin : ChainLength1: 2141       ', 
 'EXT_ADR0 : scan_out_pin: ChainLength1: 2141       ', 
 'EXT_DATA1: scan_in_pin : ChainLength2: 2141       ', 
 'EXT_ADR1 : scan_out_pin: ChainLength2: 2141       ', 
 'EXT_DATA2: scan_in_pin : ChainLength3: 2141       ', 
 'EXT_ADR2 : scan_out_pin: ChainLength3: 2141       ', 
 'EXT_DATA3: scan_in_pin : ChainLength4: 2141       ', 
 'EXT_ADR3 : scan_out_pin: ChainLength4: 2141       ', 
 'EXT_DATA4: scan_in_pin : ChainLength5: 2141       ', 
 'EXT_ADR4 : scan_out_pin: ChainLength5: 2141       ', 
 'EXT_DATA5: scan_in_pin : ChainLength6: 2141       ', 
 'EXT_ADR5 : scan_out_pin: ChainLength6: 2141       ', 
 'EXT_DATA6: scan_in_pin : ChainLength7: 2141       ', 
 'EXT_ADR6 : scan_out_pin: ChainLength7: 2141       ', 
 'EXT_DATA7: scan_in_pin : ChainLength8: 2141       ', 
 'EXT_ADR7 : scan_out_pin: ChainLength8: 2141       ']
 '''
    if joint == '': joint = delimeter+' ' 
    #delimeterRange = range(len(a_list[0].split(delimeter)))
    c_list =[]
    # determine number of columns, pad the lines with fewer columns
    b_list, col_list = [ my_split(a_line,delimeter) for a_line in a_list ], [ len(my_split(a_line,delimeter)) for a_line in a_list ]
    aRange, num_cols = range(len(a_list)), max(col_list)
    cRange = range(num_cols)
    pad_size = [ 0 for i in cRange ]
    for i in aRange:
        if col_list[i] < num_cols:
           a_list[i]+= joint*(num_cols-col_list[i])
           b_list[i] += [ '' for i in range(col_list[i]-1,num_cols) ]
        # get max length for each column
        for j in cRange:
            if len(b_list[i][j])> pad_size[j]: pad_size[j] = len(b_list[i][j])
    for i in aRange:
        for j in cRange:
            if do_left_just: b_list[i][j] = b_list[i][j].ljust(pad_size[j])
            else: b_list[i][j] = b_list[i][j].rjust(pad_size[j])
        c_list.append(joint.join(b_list[i]))
    return c_list

def mk_vertical(a_list, seperator=''):
    '''mk_vertical(a_list[, seperator=''])
pass in a_list of strings, seperator is optional, defaults to '', and return a
formatted list which is transposed by 90 degrees of the list passed in, hence 'vertical', for 
example, a_list = ['CLKIN27', 'CLKINEXT', 'CLKINEXTSEL', 'MULCTRL1', 'MULCTRL0', 'CLKIN25', 
    'CLKIN25SEL', 'CLKSEL', 'DDR_32', 'VCXO_CTRL', 'RESETN', 'TRSTN', 'TCK', 'RTCK', 'TDI', 
    'TMS', 'TDO', 'TEST3', 'TEST2', 'TEST1', 'TEST0', 'DCLK', 'BYTE_START', 'PACCLK', 'DERROR',
    'DATAIN7', 'DATAIN6', 'DATAIN5', 'DATAIN4', 'DATAIN3', 'DATAIN2', 'DATAIN1', 'DATAIN0', 
    'EXT_CS0', 'EXT_CS1', 'EXT_CS2', 'EXT_CS3', 'EXT_CS4', 'EXT_CS5', 'EXT_OE', 'EXT_WE0', 
    'EXT_WE1', 'EXT_WAIT', 'EXT_DATA15', 'EXT_DATA14']
passed in would return a list:
['  C                                          ',
 '  L   C               B                    EE', 
 '  K   L  V            Y                    XX', 
 ' CIMM K  C            T                   ETT', 
 'CLNUUCI  X            E  DDDDDDDDEEEEEE EEX__', 
 'LKELLLNCDOR           _PDAAAAAAAAXXXXXXEXXTDD', 
 'KIXCCK2LD_ET     TTTT SAETTTTTTTTTTTTTTXTT_AA', 
 'INTTTI5KRCSR R   EEEEDTCRAAAAAAAA______T__WTT', 
 'NESRRNSS_TESTTTTTSSSSCACRIIIIIIIICCCCCC_WWAAA', 
 '2XELL2EE3RTTCCDMDTTTTLRLONNNNNNNNSSSSSSOEEI11', 
 '7TL105LL2LNNKKISO3210KTKR76543210012345E01T54']
'''
    max_length = 0
    for item in a_list:
        if len(item) > max_length: max_length= len(item)
    rows = range(max_length)
    b_list = [item.rjust(max_length) for item in a_list]
    v_list=[]
    for x in rows:
        line = ''
        for item in b_list:
            line += item[x]+seperator
        v_list.append(line)
    return v_list
    
def find_index(aList,search_param):
    '''usage: index = find_index(aList,search_param) 
    where: aList is a list and search_param is a string expression
           index is the first occurrence of the search_param found in the list
           starting from left to right'''
    str_type = type('a_str')
    for a_value in aList:
        if type(a_value) == str_type:
            m = re.search(search_param,a_value)
            if m != None:
                return(aList.index(a_value))
    return(-1)

def sort_numbers(inp,dir=1):
    '''usage: sort_numbers(aList[,direction]) sort list from min to max, unless direction=-1, then reversed'''
    length = len(inp)-1
    i = 0
    j = 1
    while i < length:
        for currValue in inp[i+1:]:
            if inp[i]>currValue:
               my_swap(inp,i,j)
            j+=1
        i=i+1
        j=i+1
    if dir == -1:
        inp.reverse()
            
def my_sort(inp,dir=1):
    '''usage: my_sort(aList[,direction]) sort list from min to max, unless direction=-1'''
    length = len(inp)-1
    i = 0
    j = 1
    
    while i < length:
        for currValue in inp[i+1:]:
            if cmp(inp[i],currValue)==1:
               my_swap(inp,i,j)
            j+=1
            
        i=i+1
        j=i+1
    if dir == -1:
        inp.reverse()
            
def my_swap(myList,index_1,index_2):
    myList[index_2],myList[index_1] = myList[index_1],myList[index_2]

def calc_average(myList):
    totalSum=0
    count = len(myList)
    for sum in myList:
        totalSum += sum
    return ( totalSum/len(myList) )
    
def sort_unique(a_list):
    out=[]
    for a_value in a_list:
        if a_value not in out:
            out.append(a_value)
    my_sort(out)
    return(out)
    
def split_list(a_list,delimeter='\s',field=0):
    '''usage: split_list(aList[,delimeter,field]) where: delimeter defaults to '\s' and field = 0'''
    out = []
    for a_value in a_list:
        out.append(a_value.split(delimeter)[field])
    return(out)

def grep_list(a_list,search_param):
    '''Only grep on string types, will handle a list of multitype, but
    only operate on indices of string type'''
    out=[]
    str_type = type("a_str")
    if type(a_list) == str_type: a_list = [a_list]
    for a_value in a_list:
        if type(a_value) == str_type:
            m = re.search(search_param,a_value)
            if m != None: out.append(a_value)
    return(out)
        
def in_list(a_list,search_param):
    '''usage: in_list(aList,regexp) "is regexp in list" is more flexible than "is obj in list"'''
    pattern = re.compile(search_param)
    str_type = type("a_str")
    if type(a_list) == str_type: a_list = [a_list]
    for a_value in a_list:
        if type(a_value) == str_type:
            m = re.search(search_param,a_value)
            if m != None: return True
    return False

def _list_copy(srcList,destList, overwrite=0):
    '''usage: _list_copy(srcList,destList[,overwrite] where: overwrite defaults to 0, append items from srcList to destList if not 
already in destList'''
    try:
        type(destList)
    except NameError:
        destList = []
    for item in srcList:
        if item not in destList and not overwrite: 
            destList.append(item)
        elif item in destList and overwrite:
            insert_here = destList.index(item)
            Null = destList.pop(insert_here)
            destList.insert(insert_here,item)

def _list_reduce(srcList, destList):
    '''usage: _list_reduce(srcList, destList) Remove items (all occurences) from destList that are in srcList'''
    for item in srcList:
        aRange = range(len(destList))
        aRange.reverse()
        for i in aRange:
            if item == destList[i]: 
                destList.pop(i)

def _dictionary_copy(srcDict, destDict):
    '''usage: _dictionary_copy(srcDict, destDict) add dictionary key:value pairs that aren't present in destDict from srcDict'''
    for aKey in srcDict:
        if not destDict.has_key(aKey):
            destDict[aKey]=srcDict[aKey]
        else: #has key, but may not have the same value set
            if cmp(destDict[aKey],srcDict[aKey]) != 0:
                for obj in srcDict[aKey]:
                    if obj not in destDict[aKey]:
                        destDict[aKey].append(obj)
    
def _dictionary_reduce(srcDict, destDict):
    '''usage: _dictionary_reduce(srcDict, destDict) reduce key value list from destDict that are in srcDict'''
    list_type = type([1,2,34])
    for aKey in srcDict:
        if destDict.has_key(aKey):
            _list_reduce(srcDict[aKey],destDict[aKey])
            if type(destDict[aKey]) == list_type and destDict[aKey] == []: 
                destDict.__delitem__(aKey)

def PrettyPrint(aList,add_cr=1):
    '''usage: PrettyPrint(aList[,add_cr=1]) print out list, item by item, to stdout'''
    if type(aList) == type(''): aList = [aList]
    for line in aList:
        if add_cr: print line
        else: print line,
    pass

def list_dimensions(a_list):
    var_type,dim_list,count = type(a_list),[],0
    b_list = a_list
    while var_type == type([]) and count < 4:
        dim_list.append(len(b_list))
        b_list = b_list[0]
        var_type = type(b_list)
        count += 1
    return(dim_list)

class m_grep(object):
    '''usage: 
        g = m_grep(<str|array of strings>)
        g.grep(<regexp>)
    intent is to grep a regexp pattern from a text_window dump, list of strings, or single string and
    return:
        m_groups: list of matches
        coordinates: location of each match in array/string passed in and referenced in m_groups
        lines: the whole line for each match found
        m: last list of matches found for last query
        pattern_count: number of matches for last query
    some helpful flags (do help(re) for more info)
        (?i) ignore case, i.e. 'pattern(?i)' would return Pattern, pattern, PATTERN, etc.
    Note: back-slashes need to be doubled for compiled expresion, i.e \b -> \\b '''
    
    def __init__(self,a_list):
        self.allLines = []
        if type(a_list) == type([]):
            self.allLines = a_list
        elif type(a_list) == type(""):
            self.allLines.append(a_list)
        self.aRange = range(len(self.allLines))
        self.pattern_count = 0
        self.coordinates=[]
        self.lines=[]
        self.m=[]
        self.m_groups=[]
    
    def grep(self,pattern):
        self.pattern_count=0
        self.coordinates=[]
        self.lines=[]
        self.search_pattern=re.compile(pattern)
        row=0
        for eachLine in self.allLines:
            row += 1
            self.m = re.findall(self.search_pattern,eachLine)
            if self.m != []:
                self.expand_tuple(self.m)
                self.lines.append(eachLine)
                column=0
                for m_str in self.m:
                    self.m_groups.append(m_str)
                    column = eachLine.find(self.m_groups[-1],column) 
                    if column>-1: 
                        self.coordinates.append(str(row)+"."+str(column) )
                    column += 1 
                self.pattern_count += len(self.m)

    def expand_tuple(self,a_list):
        '''Pass in a list which may consist of strings and/or tuples.  Expand out each tuple to list element members. '''
        num_elements = len(a_list) # this is variable, depending on how many times a tuple is expanded into more list elements and/or tuples.....
        i = 0
        while i < num_elements:
            if type(a_list[i]) == type(()):
                a_tuple = a_list.pop(i)
                a_tuple_range=range(len(a_tuple))
                a_tuple_range.reverse()
                for member in a_tuple_range:
                    if a_tuple[member] != '':
                        a_list.insert(i,a_tuple[member])
                num_elements = len(a_list)
            else: i += 1
                
    def clear_cache(self):
        '''clear all grep results for this instance of my_grep'''
        self.m,self.coordinates,self.m_groups,self.lines,self.pattern_count=[],[],[],[],0
        
class m_re(m_grep):
    '''wrapper class for re, some useful functions like replacing a pattern
       with a replacement, i.e. "_C84" -> "_relay", i.e. a_string = "NSTANDBY_C91+NSTANDBY_C92+A_BYP_C4+PVDD_CAP_C26", so,
       the search_pattern=re.compile('(?P<id>\w+)C\d+') and replacement string would be '\g<id>relay', thus the
       result would be "NSTANDBY_relay+NSTANDBY_relay+A_BYP_relay+PVDD_CAP_relay"
       or change upper case to lower case
    '''
    def sub(self,pattern,replc):
        self.grep(pattern)
        self.search_pattern = re.compile(pattern)
        for i in self.aRange:
            self.m = re.sub(self.search_pattern,replc,self.allLines[i])
            if self.m != self.allLines[i]: self.allLines[i] = self.m

    def lower(self,pattern):
        self.grep(pattern)
        self.search_pattern = re.compile(pattern)
        for i in self.aRange:
            self.m = re.findall(self.search_pattern,self.allLines[i])
            if self.m != []:
               for a_word in self.m:
                   self.allLines[i] = re.sub(a_word,a_word.lower(),self.allLines[i])
    def upper(self,pattern):
        self.grep(pattern)
        self.search_pattern = re.compile(pattern)
        for i in self.aRange:
            self.m = re.findall(self.search_pattern,self.allLines[i])
            if self.m != []:
                for a_word in self.m:
                   self.allLines[i] = re.sub(a_word,a_word.upper(),self.allLines[i])
class Strip_C_Comments:
    '''Strip out:
    All C like comments, to counter cases such as an object defined within comments 
    All #if 0 blocks, to counter cases of redundancy and unused code'''
    def __init__(self,all_lines):
        self.all_lines = all_lines
        self.grep_comments = m_grep(self.all_lines)
        self.grep_comments.grep('(//|/\*|\*/)')
        self.change_list=[] #{}
        if self.grep_comments.pattern_count > 0: self.strip_comments(self.grep_comments, self.change_list, self.all_lines)
        self.grep_cpp = m_grep(self.all_lines)
        self.grep_cpp.grep('//')
        if self.grep_cpp.pattern_count > 0: self.strip_cpp(self.grep_cpp,self.all_lines)
        self.grep_if_0 = m_grep(self.all_lines)
        self.grep_if_0.grep('(#if\s*0?\s*)')
        if self.grep_if_0.pattern_count > 0: self.strip_if_0(self.grep_if_0, self.all_lines)

    def strip_comments(self,g,change_list,all_lines):
        '''strip out all c-type comment blocks'''
        self.partials=[]
        self.comment_blocks = CaptureBlocks(all_lines,'/\*','\*/')
        self.block_sizes = []
        aRange = range(len(self.comment_blocks.start_pts))
        self.block_sizes = [self.comment_blocks.end_pts[i] - self.comment_blocks.start_pts[i] for i in aRange]
        aRange = range(len(self.block_sizes))
        for i in aRange:
            if self.block_sizes[i] > 1: self.change_list.append((self.comment_blocks.start_pts[i], self.comment_blocks.end_pts[i]) )
            else: # comment block is on same line, check to see if any of line is "uncommented"
                index = self.comment_blocks.start_pts[i]
                if len(all_lines[index].strip('\n')) - (all_lines[index].find('/*')+all_lines[index].find('*/') + 2) == 0: #whole line is comment
                    self.change_list.append((self.comment_blocks.start_pts[i], self.comment_blocks.end_pts[i]) )
                else: # part of line uncommented
                    aList = all_lines[index].split('/')
                    bRange = range(len(aList))
                    bRange.reverse()
                    for k in bRange:
                        m = re.search('\*.*\*',aList[k])
                        if m != None: 
                            aList.pop(k)
                        all_lines[index] = ' '.join(aList)
                    self.partials.append((index, all_lines[index], ' '.join(aList)))
        aRange = range(len(change_list))
        aRange.reverse()
        for i in aRange:
            all_lines.__delslice__(change_list[i][0],change_list[i][1])

    def strip_cpp(self,g,all_lines):
        '''strip out c++ style comments'''
        indices = [ int(float(coordinate))-1 for coordinate in g.coordinates ]
        for index in indices:
            all_lines[index] = all_lines[index][:all_lines[index].find('//')]

    def strip_if_0(self,g,all_lines):
        '''strip out #if 0 blocks'''
        self.start_pts, self.end_pts = [], []
        g.clear_cache()
        g.grep('(#if\s*0?\s*|#endif)')
        gs = m_grep(g.m_groups)
        gs.grep('\s*#if\s*(0)')
        aRange = range(gs.pattern_count)
        for i in aRange:
            self.start_pts.append( int(float(g.coordinates[int(float(gs.coordinates[i]))-1]))-1 )
        i = 0
        while i < g.pattern_count:
            if g.m_groups[i].find('#if') > -1 and g.m_groups[i].find('0') > -1: 
                closed = g.m_groups[i].count('#if')
                while closed != 0:
                    i += 1
                    closed += g.m_groups[i].count('#if') - g.m_groups[i].count('#endif')
                self.end_pts.append(int(float(g.coordinates[i])) )
            i += 1
        self.start_pts.reverse()
        self.end_pts.reverse()
        aRange = range(len(self.start_pts))
        for i in aRange:
            all_lines.__delslice__(self.start_pts[i],self.end_pts[i])

class CaptureBlocks:
    '''usage: c = CaptureBlocks(all_lines,block_start_string,block_stop_string,start_phrase)
Use escape character \ for special characters, like *, (, and ), when doing this,
set start_phrase to appropriate value, such as ( or if blocking out preproccessor statements, like
#if 0, then 0, or in the case of a field entry, like vector (...., then set start_phrase to vector.
start_phrase should be a substring of block_start'''
    def __init__(self,all_lines, block_start='{', block_stop = '}', start_phrase=''):
        self.all_lines = all_lines
        if start_phrase == '': start_phrase = block_start.replace('\\','')
        self.block_start, self.block_stop, self.start_phrase = block_start, block_stop, start_phrase
        self.g = m_grep(self.all_lines)
        if block_start == '/\*':
            self.comment_block(self.all_lines, self.block_start,self.block_stop)
        else:
            self.capture_block(self.all_lines, self.block_start, self.block_stop, start_phrase)

    def comment_block(self,all_lines,block_start='/\*', block_stop='\*/',start_phrase='/*'):
        self.g.clear_cache()
        self.start_pts, self.end_pts = [], []
        self.g.grep('('+block_start+'|//|'+block_stop+')')
        index, indices = find_index(self.g.m_groups,'//'), []
        while index > -1:
            indices.append(index)
            current_index = find_index(self.g.m_groups[index+1:],'//')
            if current_index > -1: index = current_index + index + 1
            else: index = -1
        if len(indices) > 0:
            indices.reverse()
            Null = [ (self.g.m_groups.pop(index),self.g.coordinates.pop(index)) for index in indices ]
            self.g.pattern_count -= len(indices)
        count = self.g.pattern_count 
        i=0
        while i<count-1:
            if self.g.m_groups[i] == self.g.m_groups[i+1]:
                self.g.m_groups.pop(i+1)
                self.g.coordinates.pop(i+1)
                count -= 1
            i += 1
        self.g.pattern_count = count
        i = 0
        while i < self.g.pattern_count:
            if self.g.m_groups[i].find(start_phrase) > -1: 
                closed = self.g.m_groups[i].count(start_phrase)
                self.start_pts.append(int(float(self.g.coordinates[i]))-1 )
                while closed != 0:
                    i += 1
                    try:
                        closed += self.g.m_groups[i].count(start_phrase) - self.g.m_groups[i].count(block_stop.replace('\\',''))
                    except IndexError:
                        print "g.pattern_count: ",self.g.pattern_count," i: ",i," closed: ", closed," start_phrase: ", start_phrase
                        print "last start_pt: ",self.start_pts[-2]," and stop_pt: ",self.end_pts[-1]
                        print "current start_pt: ",self.start_pts[-1]
                        print self.g.coordinates[i-1],': ',self.g.m_groups[i-1]
                        raise
                        # index -1, skips escape character, \, needed for grep function
                self.end_pts.append(int(float(self.g.coordinates[i])) )
            i += 1

    def specific_block(self,block_start,block_stop,start_phrase):
        self.g.clear_cache()
        self.g.grep(block_start)
        self.end_pts, self.start_pts = [], [ int(float(i))-1 for i in self.g.coordinates ]
        for start_pt in self.start_pts:
            closed,i = self.all_lines[start_pt].count(start_phrase), start_pt
            while closed != 0:
                i += 1
                try:
                    closed += self.all_lines[i].count(start_phrase) - self.all_lines[i].count(block_stop)
                except IndexError:
                    print "Exceeded last line of file"
                    raise
            self.end_pts.append(i+1)

    def capture_block(self,all_lines,block_start='{', block_stop='}',start_phrase='{'):
        self.g.clear_cache()
        self.start_pts, self.end_pts = [], []
        self.g.grep('('+block_start+'|'+block_stop+'|'+start_phrase+')')
        search_start_pattern = re.compile(block_start)
        search_stop_pattern = re.compile(block_stop)
        i = 0
        while i < self.g.pattern_count:
            m = re.search(search_start_pattern,self.g.m_groups[i])
            if m != None: 
                closed = self.g.m_groups[i].count(m.group())
                self.start_pts.append(int(float(self.g.coordinates[i]))-1 )
                while closed != 0:
                    i += 1  # what happens if block_start and block_stop are on the same line?
                    try:
                        m_stop = re.search(search_stop_pattern,self.g.m_groups[i])
                        #closed += self.g.m_groups[i].count(start_phrase) - self.g.m_groups[i].count(block_stop.replace('\\',''))
                        closed += self.g.m_groups[i].count(start_phrase)
                        if m_stop != None: closed -= self.g.m_groups[i].count(m_stop.group())
                    except IndexError:
                        print "g.pattern_count: ",self.g.pattern_count," i: ",i," closed: ", closed," start_phrase: ", start_phrase
                        print "last start_pt: ",self.start_pts[-2]," and stop_pt: ",self.end_pts[-1]
                        print "current start_pt: ",self.start_pts[-1]
                        print self.g.coordinates[i-1],': ',self.g.m_groups[i-1]
                        raise
                        # index -1, skips escape character, \, needed for grep function
                self.end_pts.append(int(float(self.g.coordinates[i])) )
            i += 1

    def old_capture_block(self,all_lines,block_start='{', block_stop='}',start_phrase=''):
        self.g.clear_cache()
        self.start_pts, self.end_pts = [], []
        self.g.grep('('+block_start+'|'+block_stop+'|'+start_phrase+')')
        i = 0
        while i < self.g.pattern_count:
            if self.g.m_groups[i].find(block_start) > -1: 
                closed = self.g.m_groups[i].count(block_start)
                self.start_pts.append(int(float(self.g.coordinates[i]))-1 )
                while closed != 0:
                    i += 1
                    try:
                        closed += self.g.m_groups[i].count(start_phrase) - self.g.m_groups[i].count(block_stop.replace('\\',''))
                    except IndexError:
                        print "g.pattern_count: ",self.g.pattern_count," i: ",i," closed: ", closed," start_phrase: ", start_phrase
                        print "last start_pt: ",self.start_pts[-2]," and stop_pt: ",self.end_pts[-1]
                        print "current start_pt: ",self.start_pts[-1]
                        print self.g.coordinates[i-1],': ',self.g.m_groups[i-1]
                        raise
                        # index -1, skips escape character, \, needed for grep function
                self.end_pts.append(int(float(self.g.coordinates[i])) )
            i += 1

class Join_M_Lines:
    '''Join statements of multiple lines into 1 line.  i.e. a vector terminates with a ;, but the microcodes, label, and tset arguements
could be on 1 line and the channel data could be on the next line.'''
    def __init__(self,all_lines,termination_char=';', joint=' '):
        self.all_lines=all_lines
        self.termination = termination_char
        self.joint = joint
        self.g = m_grep(self.all_lines)
        self.g.grep(self.termination)
        self.join_lines(self.all_lines,self.g)

    def join_lines(self,all_lines,g):
        aRange = range(g.pattern_count)
        bList,start_line = [],0
        for i in aRange:
            end_line = int(float(g.coordinates[i]))
            bList.append(self.joint.join(all_lines[start_line:end_line]))
            start_line = end_line
        all_lines.__delslice__(0,len(all_lines))
        for line in bList:
            all_lines.append(line)
           
class FileStats:
    '''Determine if namespace passed in is a file or directory.
    TimeStamp(): return time stamp of namespace creation
    self.dir: directory path of namespace
    self.file: leaf name with directory path removed'''
    
    month_lookup_table = {'Jan':1, 'Feb':2, 'Mar':3, 'Apr':4, 'May':5, 'Jun':6,
     'Jul':7, 'Aug':8, 'Sep':9, 'Oct':10, 'Nov':11, 'Dec':12}

    def __init__(self,namespace,ref_path=''):
        self.nm = namespace
        self.nm_stats = commands.getoutput('ls -ld --time-style=long-iso '+self.nm).split()
        self.file = os.path.basename(self.nm)
        self.dir = os.path.dirname(self.nm)
        if self.dir == '': self.dir = '.' #same directory as python shell instance
        self.file_exists = os.path.exists(self.nm)
        if len(ref_path)>0 and self.is_path_relative():
           self.make_absolute_path(ref_path) 

    def make_absolute_path(self,ref_path):
        self.dir = os.path.join(ref_path,self.dir)
        self.dir = os.path.normpath(self.dir)

    def is_path_relative(self):
        if os.path.isabs(self.dir):
            self.path_is_relative=False
        else:
            self.path_is_relative=True

    def _Month2Number(self,month_key):
        return(self.month_lookup_table[month_key])

    def TimeStamp(self):
        if not self.file_exists:
            return(-99990101.120090001)
        year,month,day = self.nm_stats[5].split('-')
        year,month,day = int(year),int(month),int(day)
        time = int(self.nm_stats[6].replace(':',''))
        if 100*month+day > 100*self._Month2Number(commands.getoutput('date +"%b"'))+int(commands.getoutput('date +"%d"')):
                year = year-1
        timestamp = float(10000.*year+100.*month+1.*day+time/10000.)
        return(timestamp)

class FileUtils(FileStats):
    '''a_file = FileUtils(file_name)
    File operations such as is_file, is_path_relative, make_absolute_path, append_to_file
    File info such as timestamps, dir path and filename'''
    
    def __init__(self,file_name):
        FileStats.__init__(self,file_name)

    def make_absolute_path(self,ref_path='./'):
        self.dir = os.path.abspath(ref_path)
        return(self.dir)

    def is_path_relative(self):
        if os.path.isabs(self.dir):
            self.path_is_relative=False
        else:
            self.path_is_relative=True
        return(self.path_is_relative)

    def is_file(self):
        if os.path.isfile(self.dir+os.sep+self.file):
            return True
        else:
            return False

    def _open_file(self,file_name,file_mode):
        #if commands.getoutput('file '+file_name).find('gzip') == -1 or self.file.find('gz') == -1:
        if self.file.find('gz') == -1:
            return(open(file_name, mode=file_mode))
        else:
            if file_mode == 'r': file_mode = 'rb'
            elif file_mode == 'w': file_mode = 'wb'
            else: file_mode == 'ab'
            return(gzip.open(file_name, mode=file_mode))

    def append_to_file(self,aList):
        try:
            fh = self._open_file(self.nm,'a') #open(self.nm, mode='a')
            self.add_cr(aList)  #checking first, then adding if necessary per list element
            fh.writelines(aList) #each member in aList must have <CR> on the end
            fh.close()
            return(0)
        except IOError:
            print self.nm, ":", sys.exc_info() [1]
            return(-1)

    def write_to_file(self,aList):
        try:
            fh = self._open_file(self.nm,'w') #open(self.nm, mode='w')
            self.add_cr(aList)  #checking first, then adding if necessary per list element
            fh.writelines(aList) #each member in aList must have <CR> on the end
            fh.close()
            return(0)
        except IOError:
            print self.nm, ":", sys.exc_info() [1]
            return(-1)

    def read_from_file(self,is_binary=False):
        try:
            mode = 'r'
            if is_binary: mode = 'rb'
            fh = self._open_file(self.nm,mode) #open(self.nm, mode='r')
            self.contents =fh.readlines() #each member in aList must have <CR> on the end
            fh.close()
            return(0)
        except IOError:
            print self.nm, ":", sys.exc_info() [1]
            return(-1)

    def add_cr(self,aList):
        if type(aList) == type('a_string'):
            if aList[-1] != '\n': aList = aList+'\n'
        else:
            aRange = range(len(aList))
            for i in aRange:
                try:
                    if aList[i] == '': aList[i]='\n'
                    elif aList[i][-1] != '\n': aList[i] += '\n'
                except IndexError: # might be a blank line, ''
                    print 'index is: ',i
                    print 'aList[i]: ',aList[i]
                    raise

class m_sort:
    '''m_sort: init with a list of strings where fields are seperated by some delimeter.
use sort_by to sort by one or more fields, specify fields in array, delim defaults to space and joint defaults to ":"
look at sorted for results
usage:
   u = m_sort(a_list)
   u.sort_by(fields=[0],delim=' ',joint=':')
u.sortList is the sorted list'''
    def __init__(self,a_list):
        self.List = a_list

    def sort_by(self,fields=[0],delim='\s+',joint=':',do_reverse=[False]):
        self.sortList = [ my_split(aRow,delim) for aRow in self.List ]
        self.unSorted = copy.deepcopy(self.sortList)
        self.sortList = [ [aMember.strip() for aMember in aRow] for aRow in self.sortList ]
        self.fields = fields
        if len(self.fields)!= len(do_reverse): self.do_reverse = [ False for a_field in self.fields ]
        else: self.do_reverse = do_reverse
        self.fields.reverse()
        self.do_reverse.reverse()
        a_field = self.fields[0]
        a_reverse = self.do_reverse[0]
        self.sortList.sort(lambda x,y: cmp(x[a_field],y[a_field]),reverse=a_reverse)
        fRange = range(len(self.fields)-1)
        for index in fRange:
            a_field,next_field,a_reverse,next_reverse = self.fields[index], self.fields[index+1],self.do_reverse[index],self.do_reverse[index+1]
            colList = [ aRow[a_field] for aRow in self.sortList ] 
            self.sortDict = dict([(aRow,[]) for aRow in sort_unique(colList)])
            aRange = range(len(colList))
            NullThis = [ self.sortDict[colList[i]].append(i) for i in aRange ]
            for aKey in self.sortDict:
                start_index,stop_index = self.sortDict[aKey][0],self.sortDict[aKey][-1]+1
                if stop_index-start_index>1:
                    self.sortList.sort(lambda x,y: cmp(x[next_field],y[next_field]),reverse=next_reverse)
        self.sortList = [ joint.join(aRow) for aRow in self.sortList ]

class Scramble:
    '''Pass in a list like: aList = ['Vil', 'Vih', 'Vol', 'Voh', 'Iol', 'Ioh', 'Vref', 'ClampLo', 'ClampHi']
and a sequence like: aSeq = [0, 1, 2, 3, 7, 8, 6, 4, 5]
and scramble the list to get: ['Vil', 'Vih', 'Vol', 'Voh', 'ClampLo', 'ClampHi', 'Vref', 'Iol', 'Ioh']
Handy for things like resorting a list of lists... see m_sort
usage: s = Scramble(aList,aSeq) -> s.scrambled
'''
    def __init__(self,a_list,list_sequence):
        if type(a_list) == type([]):
            self.a_list = a_list
        elif type(a_list) == type(""):
            self.a_list = [a_list]
        self.list_seq = list_sequence
        self.map_dict = dict([ (i,self.list_seq[i]) for i in range(len(self.list_seq))])
        self.reSort()

    def reSort(self):
        aRange = range(len(self.list_seq))
        for i in aRange:
            assert len(self.a_list[i]) >= len(self.list_seq),'index: '+str(i)+': a_list length:'+str(len(self.a_list))+' and list_seq:'+str(len(self.list_seq))+' must be lists of same size'
        self.scrambled = [ [a_line[self.map_dict[i]] for i in aRange] for a_line in self.a_list ]
        
class DeScramble(object):
    '''Pass in a jumbled list, like: aList = ['Vil', 'Vih', 'Vol', 'Voh', 'ClampLo', 'ClampHi', 'Vref', 'Iol', 'Ioh'], with a
sequence like: aSeq = [0, 1, 2, 3, 7, 8, 6, 4, 5]
that would corrspond to the new list order: ['Vil', 'Vih', 'Vol', 'Voh', 'Iol', 'Ioh', 'Vref', 'ClampLo', 'ClampHi']
usage: d = DeScramble(aList,aSeq) -> d.unscrambled is resorted sequence of aList
'''
    def __init__(self,scrambled_list,list_sequence):
        self.s_list = scrambled_list
        self.list_seq = list_sequence
        self.map_dict = {}
        self.descramble()

    def descramble(self):
        for i,j in enumerate(self.list_seq):
            self.map_dict[i] = j
        self.unscrambled = [self.s_list[self.map_dict[i]] for i in xrange(len(self.list_seq)) ]

class ManipulateList(DeScramble):
    '''Set of routines to manipulate a list object, such as changing the list sequence, i.e.
A=[[1,2,3,4],[4,5,6,7],['Boo'],[8,9,10]]
aSeq = [2,3,0,1]
m = ManipulateList(A,aSeq)
The resorted list is m.new_list = [['Boo'], [8, 9, 10], [1, 2, 3, 4], [4, 5, 6, 7]]
'''
    def __init__(self,original_list,new_list_sequence):
        super(ManipulateList,self).__init__(original_list,new_list_sequence)
        self.new_list = self.unscrambled

class FractionalApproximation:
    '''Use method of continued fractions to arrive at a ratio of two integers that arrives at a very close approximation.
For example, pi can be represented as 22/7, with an error of -.00126 or 355/113, with an error of -.266e-6.
In short, pass in the value to be approximated and the number of iterations, typically, 3 is a good place to start.
The current error, numerator and denominator, and the approximated value can be accessed in the class.'''
    def __init__(self,a_value,iterations=3):
        self.value, self.iterations = a_value,iterations
        self.eval_integers(a_value,iterations)
        self.eval_fraction()
        self.approx_value = self.numerator/float(self.denominator)
        self.error = a_value - self.approx_value
    def display(self):
        PrettyPrint('%d/%d at approx value %f with error %f'%(self.numerator,self.denominator,self.approx_value,self.error))

    def eval_integers(self,a_value,iterations):
        aRange,self.n,self.r = range(iterations),[],[a_value]
        for i in aRange:
            self.n.append(round(self.r[-1]))
            error = self.r[-1] - self.n[-1]
            try:
                self.r.append(1/error)
            except ZeroDivisionError:
                #print "error: %f r: %d n: %d i: %d"%(error, self.r[-1], self.n[-1], i)
                break

    def eval_fraction(self):
        aRange, self.numerator, self.denominator = range(len(self.n)-1), 1, self.n[-1]
        aRange.reverse()
        for i in aRange:
            prev_numerator = self.numerator 
            self.numerator = self.denominator
            self.denominator = self.n[i]*self.denominator + prev_numerator
        self.numerator, self.denominator = int(abs(self.denominator)), int(abs(self.numerator))

class SpecialFormat:
    '''specify specific breaks for formatting tables, such as one copied from a
pdf file, i.e.:
ADDRESS R/W REGISTER DESCRIPTION
0x00 R Latched fault register 1, global and channel fault
0x01 R Latched fault register 2, dc offset and overcurrent detect
0x02 R Latched fault register 3, load diagnostics
0x03 R Latched fault register 4, load diagnostics
0x04 R External status register 1, temperature and voltage detect
0x05 R External status register 2, Hi-Z and low-low state
0x06 R External status register 3, mute and play modes
0x07 R External status register 4, load diagnostics
0x08 R/W External control register 1, channel gain select
0x09 R/W External control register 2, dc offset reduction and current-limit select
0x0A R/W External control register 3, switching frequency and clip pin select
0x0B R/W External control register 4, load diagnostic, master mode select
0x0C R/W External control register 5, output state control
0x0D R/W External control register 6, output state control
0x0E R/W External control register 7, dc detect level select
0x0F R/W External control register 8, dc detect level select
turns into,
ADDRESS:R/W:REGISTER DESCRIPTION
0x00:R:Latched fault register 1, global and channel fault
0x01:R:Latched fault register 2, dc offset and overcurrent detect
0x02:R:Latched fault register 3, load diagnostics
0x03:R:Latched fault register 4, load diagnostics
0x04:R:External status register 1, temperature and voltage detect
0x05:R:External status register 2, Hi-Z and low-low state
0x06:R:External status register 3, mute and play modes
0x07:R:External status register 4, load diagnostics
0x08:R/W:External control register 1, channel gain select
0x09:R/W:External control register 2, dc offset reduction and current-limit select
0x0A:R/W:External control register 3, switching frequency and clip pin select
0x0B:R/W:External control register 4, load diagnostic, master mode select
0x0C:R/W:External control register 5, output state control
0x0D:R/W:External control register 6, output state control
0x0E:R/W:External control register 7, dc detect level select
0x0F:R/W:External control register 8, dc detect level select

Syntax:
SpecialFormat(a_list,column_list,split_on=None,joint_char=':',a_pattern='')'''
    def __init__(self,a_list,column_list,split_on=None,joint_char=':',a_pattern=''):
        if type(a_list) == type('a_string'):
            self.a_list = [a_list]
        else:
            self.a_list = a_list
        self.column_list = column_list
        self.formatted_list = self.split_a_list(split_on)
        self.formatted_list = self.break_out_columns(self.formatted_list,column_list,joint_char)
        if len(a_pattern)>0: self.formatted_list = self.break_on_pattern(self.formatted_list,a_pattern,joint_char)

    def split_a_list(self,split_on):
        if type(split_on) == None:
            b_list = [ a_line.split() for a_line in self.a_list ]
        else:
            #b_list = self.my_split(self.a_list)
            b_list = [ my_split(a_line,split_on) for a_line in self.a_list ]
        return(b_list)

    def my_split(self,a_string,delim='\s*'):
        search_pattern = re.compile(delim)
        m = re.split(search_pattern,a_string)
        if len(m)>0:
            a_list = [ a_string for a_string in m if len(a_string)>0 ]
            return(a_list)
        else:
            return(a_string)

    def break_out_columns(self,a_list,column_list,joint_char):
        columnRange = range(len(column_list))
        listRange = range(len(a_list))
        c_list = [[] for a_line in a_list]
        last_split = 0
        for i in columnRange:
            for j in listRange:
                sub_list = ' '.join(a_list[j][last_split:column_list[i]]) #for a_line in a_list[j][:column_list[i]]]
                c_list[j] += [sub_list]
            last_split = column_list[i] #+1
        if column_list[-1] < len(a_list[0]):
            for j in listRange:
                c_list[j] += [' '.join(a_list[j][column_list[-1]:])]
        c_list = [ joint_char.join(a_line) for a_line in c_list ]
        return(c_list)

    def break_on_pattern(self,a_list,a_pattern,joint=':'):
        g = m_grep(a_list)
        g.grep(a_pattern)
        aRange = range(g.pattern_count)
        b_list = [ a_list[i].replace(g.m_groups[i],g.m_groups[i]+joint) for i in aRange ]
        return(b_list)

class CollapseBlocks(CaptureBlocks):
    '''CollapseBlocks is a better (hopefully) utility than Join_M_Lines, it inherits CaptureBlocks, so the init is the same.
       Think of the start_block, end_block, and start_phrase to divide up the blocks: i.e.
       Pin { Name = OUT3_P; XCoord=(0,0); Shape = 0; PinType = IOType; 
           Connection[0]; { TestCh[1] = 78; TesterCh[2] = 79; TesterCh[3] = 80; TesterCh[4]=81; }
       }
       so, block_start = "Pin {", block_stop = "}", start_phrase = "{"
       After the init, invoke self.join_lines(joint="") to get:
       Pin { Name = OUT3_P; XCoord = (0,0); Shape = 0; PinType = IOType;Connection[0] { TesterCh[1] = 78; TesterCh[2] = 79; TesterCh[3] = 80; TesterCh[4] = 81; }}
       '''
    def join_lines(self,joint=""):
        aRange = range(len(self.start_pts))
        self.a_list = [ joint.join(self.all_lines[self.start_pts[i]:self.end_pts[i]]) for i in aRange ]
        aRange.reverse()
        for i in aRange:
            self.all_lines.__delslice__(self.start_pts[i],self.end_pts[i])
            try:
                self.all_lines.insert(self.start_pts[i],self.a_list[i])
            except IndexError:
                if self.start_pts[i]>=len(self.all_lines): self.append(a_list[i])
                else: raise

class FileEdit:
    '''Need to make an edit or two to one or more files?  a = FileEdit(file_list) then a.sub('OldPattern','NewPattern')
    do help on re module for more info on regexp and sub functionality.
    '''
    def __init__(self,file_list):
        if type(file_list) == type("a_string"): self.file_list = [file_list]
        else: self.file_list = file_list
        self.file_index_list = range(len(self.file_list))
        self.file_utils = []
        self.m_re = []
        for a_file in self.file_list:
            self.file_utils.append(FileUtils(a_file))
            self.file_utils[-1].read_from_file()
            self.m_re.append(m_re(self.file_utils[-1].contents))

    def initialize(self):
        for i in self.file_index_list: 
            self.file_utils[i].read_from_file()
            self.m_re[i].clear_cache()
        
    def display_pattern_count(self):
        self._pattern_count()
        PrettyPrint(self.stats_list)

    def _pattern_count(self):
        self.stats_list = [ "index: %d, file: %s, pattern_count: %d"%(i, self.file_utils[i].nm, self.m_re[i].pattern_count) \
        for i in self.file_index_list if self.m_re[i].pattern_count>0 ]

    def _coordinates(self):
        self.stats_dict = dict( [ (self.file_utils[i].nm, self.m_re[i].coordinates) for i in self.file_index_list ])

    def _lines(self):
        self.stats_dict = dict( [ (self.file_utils[i].nm, self.m_re[i].lines) for i in self.file_index_list ])

    def sub(self,pattern_list,replc_list):
        '''Pass in a list of patterns to search for and change to the list of repacement text.  i.e. ['foo','ocho'] for pattern and 
           ['bar','cinco'] for replc, does the following substitutions:
                  foo -> bar
                  ocho -> cinco
        '''
        if type(pattern_list) == type("a_string"): pattern_list = [pattern_list]
        if type(replc_list) == type("a_string"): replc_list = [replc_list]
        assert len(pattern_list) == len(replc_list), 'number of elements in pattern_list (%d) and replc_list (%d) must be the same.\n'%(len(pattern_list),len(replc_list))
        aRange = range(len(pattern_list))
        for j in aRange:
            a_pattern, a_replc = pattern_list[j], replc_list[j]
            self.grep(a_pattern)
            for i in self.file_index_list:
                if self.m_re[i].pattern_count>0:
                    self.m_re[i].sub(a_pattern,a_replc)
                    self.file_utils[i].write_to_file(self.file_utils[i].contents)

    def grep(self,pattern):
        for i in self.file_index_list:
            self.m_re[i].clear_cache()
            self.m_re[i].grep(pattern)

class TableManipulation:
    '''TableManipulation, add/remove columns and/or rows from an array that would represent a table grid, or a 2 dimensional
       array.
       t = TableManipulation(a_list, a_delimeter)'''
    def __init__(self,a_list, a_delim=','):
        self.table_array = a_list
        self.delimeter = a_delim
        self.set_params()

    def set_params(self):
        self.num_rows, self.num_cols = len(self.table_array),0
        if type(self.table_array[0]) != type([]):
            self.table_array = [ a_line.split(self.delimeter) for a_line in self.table_array ]
        self.num_cols = len(self.table_array[0])

    def add_column(self,a_list,index=-1):
        aRange = range(self.num_rows)
        if index == -1:
            [ self.table_array[i].append(a_list[i]) for i in aRange ]
        else:
            [ self.table_array[i].insert(index,a_list[i]) for i in aRange ]
        self.set_params()

    def add_row(self,a_list,index=-1):
        if index == -1:
            self.table_array.append(a_list)
        else:
            self.table_array.insert(index,a_list)
        self.set_params()
        
class GetTimeStamp:
    def __init__(self,total_time):
        delta = total_time
        incr = [ 24*60*60, 60*60, 60, 1] 
        aRange = range(len(incr))
        days, hours, minutes, seconds = 0,0,0,0 
        self.time_stamp = [ days, hours, minutes, seconds ] 
        self.time_string = ['Days:','Hours:','Minutes:','Seconds:']
        for i in aRange:
            if int(delta/incr[i])>0: 
                self.time_stamp[i] = int(delta/incr[i])
                self.time_string[i] = '%s %d '%(self.time_string[i],self.time_stamp[i])
                delta -= self.time_stamp[i]*incr[i]
            else: 
                self.time_stamp[i]=0
                self.time_string[i]=''
        self.time_string = ''.join(self.time_string)

class SysCommand:
    def __init__(self,cmd=''):
        pipe = os.popen('{ '+cmd+';} 2>&1', 'r') 
        self.output = [ a_line.strip() for a_line in pipe.read().splitlines() ] 
        self.sts = pipe.close()

class GetFileListing:
    def __init__(self,file_pattern='', ls_opts=''): 
        self.cmd = ' '.join(['ls',ls_opts,file_pattern])
        self.sys_cmd = SysCommand(self.cmd)

class TranslateAliases:
    def __init__(self,input_codes,output_codes):
        self.input_codes = input_codes
        self.output_codes = output_codes
        self.trans_table = string.maketrans(self.input_codes,self.output_codes)

    def do_translation(self,channel_data):
        self.channel_data = channel_data
        if type(channel_data) == type('a_string'):
            self.channel_data = self.channel_data.translate(self.trans_table)
        else:    
            self.channel_data = [ line.translate(self.trans_table) \
              for line in self.channel_data ]
        return(self.channel_data)

