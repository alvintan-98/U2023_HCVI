import test
import testData
import object
import objectMap
import os
import squishinfo
import squish
import sys
import string
import traceback

# we seem to lack access to Qt methods from here
class Qt:
    LeftButton = 1
    
toastMessageStr = str()

def callingFunction():
    backtrace_frames = traceback.extract_stack()
    filename, line_number, function, code = backtrace_frames[0]
    rval = ""
    rval = "called from " + filename + ":" + str(line_number)
    return rval
    
def handleToast(obj):
    if (not squish.isNull(obj)):
        # Make sure attribute exists before checking if it's a ToastLabel
        objName = getattr(obj, 'objectName', None)
        if (objName == "ToastLabel"):
            global toastMessageStr
            toastMessageStr = str(obj.text).translate(None, string.whitespace) # stripping all whitespace because toast can insert newlines for formatting purposes
            test.log(str(obj.text), "toast message received")

def checkToastMessage(message):
    global toastMessageStr
    expectMessage = message.translate(None, string.whitespace)
    test.verify(squish.waitFor('expectMessage == toastMessageStr', 20000), callingFunction())

    # wait for the toast message to go away before continuing
    toastWidget = squish.findObject("{name='ToastLabel' type='QLabel'}")
    test.verify(squish.waitFor("not toastWidget.isVisible()", 20000), callingFunction())

def clearToastMessage():
    global toastMessageStr
    toastMessageStr = str()
    
def installToastHandler():
    sys.modules['__main__'].handleToast = handleToast 
    squish.installEventHandler("QLabel", "QShowEvent", "handleToast")

# flag handler. The GUI can emit signals named "signalUnitTestFlag" and this will catch them
# this is useful for synchronization purposes

flags = [] # list of received flags

# add flag to the list
def handleFlag(obj, flag):
    global flags
    flags.append(flag)
    test.log('received flag signal ' + flag)

# remove flag from the list
def clearFlag(flag = ''):
    global flags
    if not flag:
        flags = []
    else:
        while flag in flags:
            flags.remove(flag)

# wait for flag to be received
def waitForFlag(flag, timeout):
    global flags
    test.verify(squish.waitFor('flag in flags', timeout), callingFunction())

# install the flag handler
def installFlagHandler(object):
    sys.modules['__main__'].handleFlag = handleFlag 
    squish.installSignalHandler(object, "signalUnitTestFlag(QString)", 'handleFlag')
    
# deprecated, use waitForProgressBar
def waitForBusy(tool):
    # give it 20 seconds to pop up, just in case we got here before it appeared
    squish.waitFor("object.exists('WorkspaceToolProgressBar') == True", 1000)
    test.verify(squish.waitFor("object.exists('WorkspaceToolProgressBar') == False", 300000), callingFunction())

# wait for the progress bar to finish
def waitForProgressBar():
    # give it time to pop up, just in case we got here before it appeared
    squish.waitFor("object.exists('WorkspaceToolProgressBar') == True", 5000)
    test.verify(squish.waitFor("object.exists('WorkspaceToolProgressBar') == False", 300000), callingFunction())

def activateMenuItem(menuButtonStr, menuItem):
    squish.clickButton(squish.waitForObject(menuButtonStr))
    squish.activateItem(squish.waitForObjectItem("{type='QMenu' visible='1'}", menuItem))

def checkComboBoxContents(comboBox, expectList, comment):
    actualList = []
    squish.waitFor("comboBox.count == len(expectList)", 20000)
    for i in range (0, comboBox.count):
        actualList.append(str(comboBox.itemText(i)))
    test.compare(sorted(actualList), sorted(expectList), comment + callingFunction())

def checkListModelContents(listModel, expectList, comment):
    actualList = []
    squish.waitFor("listModel.rowCount() == len(expectList)", 20000)
    for i in range (0, listModel.rowCount()):
        actualList.append(str(listModel.index(i, 0).data().toString()))

# This assumes there is only one QInputDialog on the screen
def enterInputDialog(text):
    inputDialog = squish.waitForObject("{type='QInputDialog' unnamed='1' visible='1'}")
    inputDialog.setTextValue(text)
    inputDialog.done(1) # QDialog.Accepted = 1

# This assumes there is only one QMessageBox on the screen
def enterMessageBox(buttonText):
    # Make sure that there's a message box on the screen
    messageBox = squish.waitForObject("{type='QMessageBox' unnamed='1' visible='1'}")
    # Note that I'm not actually checking to make sure that the pushbutton is on the dialog.
    # If you have multiple buttons with buttonText then this might not work
    squish.clickButton(squish.waitForObject("{text='" + buttonText + "' type='QPushButton' unnamed='1' visible='1'}"))

# select an item on a combo box. If the item is not available wait 20s for it to show up
def selectComboItemWait (comboBox, item):
    message = callingFunction() + " " + item
    test.verify(squish.waitFor("__selectComboItem(comboBox, item)", 20000), message)
    
def __selectComboItem (comboBox, item):
    comboBox.showPopup()
    try:
        squish.clickItem(comboBox, item, 10, 10, 0, Qt.LeftButton)
    except:
        comboBox.hidePopup()
        return False
    return (comboBox.currentText == item)

# Close WorkspaceTool, then wait to make sure tool is closed before squish terminates.
# This ensures that we don't have any threads terminated by squish.
def closeWorkspaceTool(exitClose=False):
    closeTool(exitClose=exitClose)

def closeTool(tool="{name='WorkspaceTool' type='WorkspaceTool' visible='1'}", exitClose=False):
    ctx = squish.currentApplicationContext()
    pid = ctx.pid
    squish.sendEvent("QCloseEvent", squish.waitForObject(tool))
    if (exitClose):
        msgBox = squish.waitForObject("{type='QMessageBox' unnamed='1' visible='1' windowTitle='Exit'}")
        closeButton = msgBox.button(0x00200000) # QMessageBox.Close
        test.verify(squish.waitFor("closeButton.visible", 30000), "close button")
        squish.clickButton(closeButton)
    safeToExit = False
    count = 0
    
    # We need to kill the tool using os.kill to ensure that utllauncher also gets killed. Otherwise squish will kill
    # the it and we will get valgrind errors
    while not safeToExit and pid > 0 and count < 60:
        try:
            os.kill(pid, 0)
            squish.snooze(1)
            count += 1
        except:
            safeToExit = True
            
    if not safeToExit:
        test.log("Timed out trying to close process " + str(ctx.pid))
        
def dumpConsoles(clear = True):
    # dump consoles
    console = squish.waitForObject("{name='WorkspaceToolConsole' type='LTXC::QT::Console'}")
    squish.clickTab(console, "I/O Console")
    consoleWidget = squish.waitForObject("{name='ConsolePanel' type='LTXC::QT::ConsoleWidget' visible='1'}")
    if str(consoleWidget.text):
        test.log(consoleWidget.text, "console " + callingFunction()) 
    if clear:
        consoleWidget.text = ""
    squish.clickTab(console, "Error Console")
    consoleWidget = squish.waitForObject("{name='ConsolePanel' type='LTXC::QT::ConsoleWidget' visible='1'}")
    if str(consoleWidget.text):
        test.log(consoleWidget.text, "error console " + callingFunction()) 
        if clear:
            consoleWidget.text = ""

# Load test program, the release is just defaulted, so it's important that you want to load on the same release
# and that there is no history entry that will choose a different release. For most of our unit tests this
# will not be an issue.
def loadProgram(program):
    testProgramUnoadTimeout = 120000
    testProgramLoadTimeout = 180000
    test.log("Loading " + program + callingFunction())
    tool = squish.waitForObject("{name='WorkspaceTool' type='WorkspaceTool' visible='1'}")
    programAlreadyLoaded = (str(tool.statusMessage) == 'Program loaded')
    squish.clickButton(squish.waitForObject("{text='Open' type='QToolButton'}"))

    testerConnectDialog = squish.waitForObject("{name='TesterConnectDialog' type='TesterConnectDialog'}")
    testProgramComboBox = squish.waitForObject("{name='m_testProgramComboBox' type='QComboBox' visible='1'}")
    okButton = squish.waitForObject("{text='Load' type='QPushButton' unnamed='1' visible='1'}")

    testProgramComboBox.currentText = program
    squish.clickButton(okButton)
    if programAlreadyLoaded:
        # click no on the do you want to save dialog
        squish.clickButton(squish.waitForObject("{text='No' type='QPushButton' unnamed='1' visible='1'}"))
        test.verify(squish.waitFor("str(tool.statusMessage) == 'Connected to tester'", testProgramUnoadTimeout))

    test.verify(squish.waitFor("str(tool.statusMessage) == 'Program loaded'", testProgramLoadTimeout))
    if str(tool.statusMessage) != 'Program loaded':
        dumpConsoles()

# Unload test program   
def unloadProgram():
    test.log("Unloading " + callingFunction())
    # unload program
    testProgramUnoadTimeout = 120000
    tool = squish.waitForObject("{name='WorkspaceTool' type='WorkspaceTool' visible='1'}")
    squish.clickButton(squish.waitForObject("{text='Unload' type='QToolButton'}"))
    squish.clickButton(squish.waitForObject("{text='No' type='QPushButton' unnamed='1' visible='1'}"))
    test.verify(squish.waitFor("str(tool.windowTitle) == 'Product Engineering Tool'", testProgramUnoadTimeout))
    test.verify(squish.waitFor("str(tool.statusMessage) == 'Connected to tester'", testProgramUnoadTimeout))
    if str(tool.statusMessage) != 'Connected to tester':
        dumpConsoles()
    