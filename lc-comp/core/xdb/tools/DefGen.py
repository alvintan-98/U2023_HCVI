#!/usr/bin/python3

""" Read register information from XML file and generate .v file."""

#####################################################################
#
# defGen - Reads the register information found in the XML
#          register definition file and generate a verilog
#          defines file. This is expected to be used in
#          conjunction with RegGen.py so that the spec
#          which is written in .doc format can be the source
#          of both the XML file and the xx_defines.v file
#          used for simulation and synthesis
#
#
#####################################################################

# Import modules.

import sys, getopt, traceback
import os, xml.dom
from xml.dom import minidom
from xml.dom import Node

# Private names.
__version = "1.0b"
__date = "$Date:$"
__file = ""
__line = 0
__module = 0
__register = 0
__bitfield = 0
#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"

__logFile = "DefGenLog.txt"
__deviceName = ""
__registerName = ""

__isError = False
__isWarning = False

# Exception classes.
class InvalidValueError(ValueError):
    """Exception class for handling invalid values."""

    def __init__(self, reason):
        self.args = 'File "%s", line %d, %s' \
        %(__file, __line, reason)

def writelog(reason):

    logFd = open(__logFile, 'a')
    logFd.write(reason + "\n")
    
def writeError(reason):

    logFd = open(__logFile, 'a')
    logFd.write('Error: ' + reason + "\n")
    globals()["__isError"] = True

def writeWarning(reason):

    logFd = open(__logFile, 'a')
    logFd.write('Warning: ' + reason + "\n")
    globals()["__isWarning"] = True


def printlog():

    logFd = open(__logFile, 'r')
    print (logFd.read())
    logFd.close()


def handleMain(argv):
    """Handle main entry.

    Keyword arguments:
        argv -- Array of command line options.
    """

    # Handle command line options.
    handleOptions(argv)

def handleOptions(argv):
    """Handle command line options.

    Keyword arguments:
        argv -- Array of command line options.
    """

    # Get command line options using 'getopt' object.
    try:
        opts, args = getopt.getopt(
            argv, "hvri:o:",
            ["help", "version", "reset", "input=", "output="])
    except getopt.GetoptError:
        printHelp();
        sys.exit(2);

    # If no command line options specified, print help message.
    if not opts:
        printHelp()
        sys.exit(0)

    # Process command line options.
    inputFile = ""
    outputFile = ""
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            printHelp()
            sys.exit(0)
        elif opt in ("-v", "--version"):
            printVersion()
            sys.exit(0)
        elif opt in ("-i", "--input"):
            inputFile = arg
        elif opt in ("-o", "--output"):
            outputFile = arg

    # Open input and output files.
    openFiles(inputFile, outputFile)

def printHelp():
    """Print help message."""

    sys.stderr.write(
        """
        DefGen [--help] [--version] --input <file> --output <file>

        [ -h | --help ]                  - Prints this help message
        [ -v | --version ]               - Prints the version number
        [ -i <file> | --input <file> ]   - Specifies input filename
        [ -o <file> | --output <file> ]  - Specifies output filename
""")

def printVersion():
    """Print version information."""

    sys.stderr.write(
        """
        regGen version: %s date: %s
        """ %(__version, __date))

def openFiles(inputFile, outputFile):
    """Open input and output files.

    Keyword arguments:
        inputFile  -- Name of input file.
        outputFile -- Name of output file.
    """

    # use minidom to do xml parsing on the file from the command line
    if not inputFile:
        sys.stderr.write("""
        Input file not specified.
        \n""")
        sys.exit(1);
    try:
        input = minidom.parse(inputFile)
    except IOError:
        sys.stderr.write("""
        Input file "%s" cannot be opened for reading.
        \n""" %inputFile)
        sys.exit(1)

    # Try to open output file.
    if not outputFile:
        sys.stderr.write("""
        Output file not specified.
        \n""")
        sys.exit(1);
    try:
        output = open(outputFile, "w")
    except IOError:
        sys.stderr.write("""
        Output file "%s" cannot be opened for writing.
        \n""" %outputFile)
        sys.exit(1)

    try:
        logFd = open(__logFile, 'w')
    except:
        sys.stderr.write("DefGen log file open error.")
    
    # Process input and output files.
    #try:
    processFiles(input, output)
    #except:
    #    writeError("Script error during generation.") 
    #    traceback.print_exc(file=open(__traceFile,"w"))

    # Close input and output files.
    try:
        closeFiles(input, output)
    except:
        sys.stderr.write("Close files I/O error.\n") 
    
    size = os.path.getsize(__logFile)    
    if __isError or __isWarning:
        printlog()
        os.remove(outputFile)
        sys.stdout.write("Definition file is not created.\n")
        sys.exit(1)
    else :
        if size > 0 :
           printlog()
        os.remove(__logFile)
        sys.stdout.write("%s file is created.\n" %outputFile)
        sys.exit(0)

def closeFiles(input, output):
    """Close input and output files.

    Keyword arguments:
        input  -- Input file handle.
        output -- Output file handle.
    """

    output.close()

def processFiles(input, output):
    """Process input and output files.

    Keyword arguments:
        input  -- Input file handle.
        output -- Output file handle.
    """

    level = 1
    traverse(input, output, level, "no")

def traverse(node, output, level, dupAddr):
    """ Traverse the xml document tree looking for nodes named
    register and bit_field. When such nodes are found call the
    respective print routines. """
    
    if(node != None):
         for cnode in  node.childNodes:
             str = cnode.nodeName
             
             if str.find("fpga") != -1:
                 processFpga(cnode, output, level)
             if str.find("device") != -1:
                 processFpga(cnode, output, level)
             if str.find("module") != -1:
                 if str.find("module_") == -1:
                     processModule(cnode, output, level)
             if str.find("register") != -1:
                 if str.find("register_") == -1:
                    dupAddr = processRegister(cnode, output, level)
             elif(str == "bit_field"):                 
                 processBitField(cnode, output, level, dupAddr)
             
             if str.find("testable") != -1 :
                 passNode(cnode, "testable")
                 print (str)
             elif str.find("altfpga") != -1 :
                 passNode(cnode, "altfpga")
                 print (str)
                                 
             traverse(cnode, output, level+1, dupAddr)


def passNode(node, passTag) :
    
    node.getAttribute(passTag)

def processFpga(mod_node, output, level):
    """ Process the fpga definition. """
    
    module = mod_node.childNodes[1].firstChild.nodeValue.strip()
    globals()["__deviceName"] = mod_node.getAttribute("name")
    print ('Device "%s" processing:' %__deviceName)

def processModule(mod_node, output, level):
    """ Process the module definition. """        
    
    indent = 0
    
    str = "\n//--------------------------------------------------"
    writeFile(indent, output, str)   
    
    str = ""
    modName = ""
    attr = mod_node.attributes #NamedNodeMap
    for i in range(len(attr)) :
        item = attr.item(i)
        attrName =  item.name
        attrVal =  item.value
        str += " %s = %s" %(attrName, attrVal)
        if attrName == "name" :
            modName = attrVal
    
    print ('\tModule "%s" processing' %modName)
    writeFile(indent, output, "// Module" + str)
        
def processRegister(reg_node, output, level):
    """ Process the register definition. """
    indent = 0
    
    dupAddr = reg_node.getAttribute("dupaddr")
    
    if (dupAddr == "") :
        dupAddr = "no"
    
    if (dupAddr == "no") :
    
        addr = reg_node.childNodes[1].firstChild.nodeValue.strip()
        if addr.find("0x") != -1 :
            addr = addr[2:]
    
        addr = int(addr,16)
        name = reg_node.getAttribute("name")
        alt_fpga = reg_node.getAttribute("altfpga")
        globals()["__registerName"] = name
        writeFile(indent, output, "\n// Register definition")
        #writeFile(indent, output, "`define %s_%s 13'h%x" % (__deviceName, name, addr))
        writeFile(indent, output, "`define %s_%s 13'h%x" % (alt_fpga, name, addr))
        writeFile(indent, output, "\n// BitField definition")
    
    return dupAddr

def getOptionalField(node):
    """ Find optional colums tag and return their values. """
    
    mandatFiled = ["controlbits","bit_mask","bit_access","field_description"]
    optField = {} # [fieldName:value,...]
    for child in node.childNodes:
        if child.nodeType == child.ELEMENT_NODE :
            tagName = child.tagName
            if tagName == "controlbits" :
                continue
            found = 0
            for tmp in mandatFiled :
                if tmp == tagName :
                    found = 1
                    break
            if found == 0 :
                name = child.getAttribute("name")       
                rst = child.childNodes[0]
                if rst.nodeType == rst.TEXT_NODE :
                    val = rst.nodeValue.strip()
                    optField[name] = val                              
    return optField
     

def getBitMask(node):
    
    retStr = "   "
    for child in node.childNodes:
        if child.nodeType == child.ELEMENT_NODE :
            if child.nodeName == "bit_mask" :
                str = child.nodeValue
                mask = child.childNodes[0]
                if mask.nodeType == mask.TEXT_NODE :
                    retStr = mask.nodeValue.strip()
                            
    return retStr[2:]
     
def processBitField(field_node, output, level, dupAddr):
    """ Process the bit field definition. """
    indent = 0
    
    optField = {}
    optField = getOptionalField(field_node)
    
    name = field_node.getAttribute("name").strip(" ")    
    
    bit_field = getBitMask(field_node)
    
    if (dupAddr == "yes") :
        return
    
    state = 0
    low = 0
    high = 0
    position = 0
    # the next three line reverse the string so the "for" loop will
    # get the characters in the right order
    rchars = list(bit_field)
    rchars.reverse()
    rchars = ''.join(rchars)
    for c in rchars:
        n = int(c,16)
        for i in range(1,5):
            if ((n % 2) ^ state):
                if (not state):
                    low = position
                else:
                    high = position
                state = not state
            n = n >> 1
            position += 1
    if (high == 0):
        high = position
    
    high -= 1
    length = high - low + 1
    
    if (low == high):
        writeFile(indent, output, "`define %s_%s %d" % (__registerName,name,low))
    else:
        writeFile(indent, output, "`define %s_%s_LO %d" % (__registerName,name,low))
        writeFile(indent, output, "`define %s_%s_HI %d" % (__registerName,name,high))
        writeFile(indent, output, "`define %s_%s_SZ %d" % (__registerName,name,length))
    
    for key, val in optField.items() :    
        tmp = ""        
        if key != "RESET" :
            continue
        if val != "-" :        
            try:
                tmp = "`define %s_%s_%s " % ( __registerName,name, "RST")
                str = tmp + "%d'h%x" % (length, int(val,16) )
                #str = tmp + "%d'h0" % length
                writeFile(indent, output, str)
            except:
                try:
                    tmp = "`define %s_%s_%s " % (__registerName,name, "RST")
                    str = tmp + "%e" % float(val)
                    writeFile(indent, output, str)
                except:
                    tmp = "`define %s_%s_%s " % (__registerName,name, "RST")
                    str = tmp + '"%s"' %  val 
                    writeFile(indent, output, str)


def writeFile(indent, output, line):
    """Write one line to output file.

    Keyword arguments:
        indent -- Number of spaces to indent in output file.
        output -- Output file handle.
        line   -- Line to write to output file.
    """

    # Write one line to output file, but first indent by the
    # specified number of characters.
    output.write(" " * indent)
    output.write("%s\n" %line)


if __name__ == "__main__":
    """Main entry."""

    handleMain(sys.argv[1:])
