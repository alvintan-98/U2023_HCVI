#!/usr/bin/python3

""" Read register information from XML file and generate .xml and .htm files."""

#####################################################################
#
# HtmMerge - Scan all subdirectories of input directory.
#            Found Content.htm files are merged into new
#            Content.htm in the input directory. New index.htm
#            is also created in the input directory.
#
#
#####################################################################

# Import modules.

import sys, getopt, traceback, shutil, os
from stat import *


# Private names.
__version = "1.0b"
__date = "$Date:$"
__line = 0


#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"
__logFile = "HtmMergeLog.txt"


__isError = False
__isWarning = False


__htmDir      = ""


# Exception classes.
class InvalidValueError(ValueError):
    """Exception class for handling invalid values."""

    def __init__(self, reason):
        self.args = 'File "%s", line %d, %s' \
        %(__inputFile, __line, reason)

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
            argv, "hvi:",
            ["help", "version",  "input=", ])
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

    # Open input files.
    openFiles(inputFile)

def printHelp():
    """Print help message."""

    sys.stderr.write(
        """
        HtmDir [--help] [--version] --input <directory>

        [ -h | --help ]                  - Prints this help message
        [ -v | --version ]               - Prints the version number
        [ -i <directory> | --input <directory> ]   - Specifies input directory
""")

def printVersion():
    """Print version information."""

    sys.stderr.write(
        """
        regGen version: %s date: %s
        """ %(__version, __date))

def openFiles(inputFile):
    """Open input directory.

    Keyword arguments:
        inputFile  -- Name of input directory.
    """

    globals()["__htmDir"] = inputFile
        

    try:
        logFd = open(__logFile, 'w')
    except:
        sys.stderr.write("HtmDir log file open error.")
    
    # Process input and output files.
    try:        
        processFiles(inputFile)        
    except:
        writeError("Script error during generation.") 
        traceback.print_exc(file=open(__traceFile,"w"))
        sys.stdout.write("HTM files are not created.\n")
        sys.exit(1)

    sys.exit(0)
    

def processFiles(htmDir):
    
    file = htmDir + "/" +"index.htm"
    try:
        output = open(file, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %htmDir);
        sys.exit(1)
    
    writeDummy(htmDir)
    ltxcrdbCopy(htmDir)
    
    writeHtmIndex(output)
    
    
    file = htmDir + "/" +"Content.htm"
    try:
        output = open(file, "w")         
    except:
        sys.stderr.write("I/O error %s.\n" %file);
    
    htmContentHeader(output)
    
    nameLst = os.listdir(htmDir)
    
    isDir = False
    for name in nameLst:
        fullName = os.path.join(htmDir,name)
        if os.path.isdir(fullName) :
            conttentPath = os.getcwd() + "/" + fullName + "/Content.htm"
            print ("Processing subdirectory - %s" %fullName)
            htmContentCopy(conttentPath, name, output)
            isDir = True
    
    if not isDir :
        print ("Directory %s does not contain subdirectories for scanning htm files." %htmDir)
    
    htmContentFooter( output)
        


def htmContentCopy(fileName, name, output):

    try:
        contentFd = open(fileName, 'r')
    except:
        writeError("%s open error." %fileName)
    
    line = contentFd.readline()
    
    while line.find("START COPY") == -1 :
        line = contentFd.readline()
    
    str = line    
    while line.find("END COPY") == -1 :        
        line = contentFd.readline()
        
        pos = line.find('href="')
        if pos != -1 and  line[pos + 6] != "#" :
            tmp = line[:pos + 6] + name + "/" + line[pos + 6:]
            posL = tmp.find('location=')
            if posL != -1 :
                tmpLoc = tmp[:posL + 10] + name + "/" + tmp[posL + 10:]
                str += tmpLoc
            else :
                str += tmp
            
        else :
            str += line
    
    writeFile(0, output, str)


def ltxcrdbCopy(htmDir):    

    inpath = os.getcwd() + "/LTXCRDB.xsl"
    outpath = htmDir + "/LTXCRDB.xsl"
    try:
        shutil.copy(inpath , outpath)
        try:
            ## SPR 137045 need user+group write
            os.chmod(outpath, 0o664)
        except:
            sys.stderr.write("Error in chmod 664 %s.\n" %outpath);
            sys.exit(6)
    except:
        sys.stderr.write("Error copying LTXCRDB.xsl into %s.\n" %htmDir);
        sys.exit(1)


def writeDummy(htmDir):    

    output = open(htmDir + "/dummy.htm", "w")
    str = "<!-- Do not remove this file -->"
    writeFile(0, output, str)
    output.close()        
            
                

def writeHtmIndex(output):
    
    str = """<html>
  <FRAMESET cols="25%, 75%">    
    <FRAMESET rows="50%, 50%">"""
    writeFile(0, output, str)
    
    str = '<FRAME src="' +'Content.htm" name="HIERARCHICAL" >'
    writeFile(6, output, str)
    
    str = '<FRAME src="" name="INDEX" >'
    writeFile(6, output, str)
    
    str = """    </FRAMESET>
    <FRAME src="" name="MAIN" >
  </FRAMESET>

</html>
"""
    
    writeFile(0, output, str)
    output.close()
    

def htmContentHeader(output):
        
    str = """<style type="text/css">
  .treeview { padding: 0; clear: both; font-family: Arial, sans-serif; width: 100%; }
  .treeview * { font-size: 100.1%; }
  .treeview ul
  {
      overflow: visible; 
      //width: 100%; 
      margin: 0; padding: 0 0 1.5em 0;
      list-style-type: none;
  }
  .treeview ul ul { overflow: visible; width: auto; margin: 0 0 0 0; padding: 0 0 0 0.75em; }
  .treeview ul.l { border-left: 1px solid; margin-left: -1px; }
  .treeview li.hidden ul { display: none; }
  .treeview li { margin: 0; padding: 0; }
  .treeview li li { margin: 0 0 0 0.5em; 
      border-left: 1px dotted; 
      padding: 0; }
  .treeview li div { position: relative; height: 1.5em; min-height: 16px; //height: 1.3em; }
  .treeview li li div { 
      border-bottom: 
      1px dotted; }
  .treeview li p
  {
      position: absolute; z-index: 1; top: 0.8em; //top: 0.65em; left: 1.75em;
      width: 100%; margin: 0; 
      //border-bottom: 1px dashed; padding: 0;
  }
  .treeview a { padding: 0.1em 0.2em; white-space: nowrap; //height: 1px; }
  
  .treeview a.instLevel
  {
      position: absolute; top: 0.06em;
      margin-left: -1em; padding: 0; text-decoration: none;
  }
  .treeview a.segLevel
  {
      position: absolute; top: 0.06em;
      margin-left: -1em; padding: 0; text-decoration: none;
  }

  /* colors */
  .treeview li p,
  
  .treeview .instLevel
  { background: #ffffff; } <!-- items background  white    -->
  .treeview .segLevel
  { background: #ffffff; } <!-- items background  white    -->
  .treeview ul.l,
  .treeview li p,
  .treeview img.i
  { border-color: #ffffff; } <!-- underlines  white    -->
  .treeview ul li li,
  .treeview ul li li div
  { border-color: #000000; } <!-- tree lines items black    -->
  .treeview a,
  .treeview a.instLevel,
  .treeview a.instLevel:hover
  { color: #0000ff; } <!-- items blue    -->
  .treeview a:hover
  { color: #ff0000; } <!-- selected item red, 000000 - black-->
</style>
<script type="text/javascript">
  function UnHide( eThis ){
    if( eThis.innerHTML.charCodeAt(0) == 43 ){
      eThis.innerHTML = '&#45&#45;'
      eThis.parentNode.parentNode.parentNode.className = '';
    }else{
      eThis.innerHTML = '&#43;'
      eThis.parentNode.parentNode.parentNode.className = 'hidden';
    }
    return false;
  }
</script>
<div class="treeview">
  <font color=gray><h1 align=CENTER> HIERARCHICAL</h1></font>
""" 

    writeFile(0, output,str)   

def htmContentFooter( output):
        
    indent = 0
    writeFile(indent, output,'</div>')   
        



#################################################

def prtNode(node,txt) :
          
    print (txt)
    str = node.nodeName
    if node.nodeType == node.ELEMENT_NODE :
        print ("\tTag:",  str)
    elif node.nodeType == node.TEXT_NODE :
        str = node.data.strip()
        if str :
            print ("\tData:|", str, "|")
        else :
            print ("\tData:||")
    else :
        print ("\tType:",  node.nodeType)


def getTag(node) :
          
    if node.nodeType == node.ELEMENT_NODE :
        return node.nodeName
    else :
        return None


def getData(node) :
          
    if node.nodeType == node.TEXT_NODE :
        str = node.data.strip()
        if str :
            return str
        else :
            return None
    else :
        return None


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

#################################################

if __name__ == "__main__":
    """Main entry."""

    handleMain(sys.argv[1:])
