import os
import sys
import run
##### first copy the tests from /vobs/lc-comp/csg_core/curi/sqa to /vobs/lc-comp/csg_core/curi/sqa/build/SOURCES #########
filesAndDirsToIgnore = ("build", "testScript.py", "buildTests.py", "run.pyc")
filesToCopy = ("run.py", "allTests.csv")
bufferOfPaths = []
bufferOfFiles = []
origPath = os.getcwd()
basePath = "/vobs/lc-comp/csg_core/curi/sqa"
os.system("/bin/rm -rf /vobs/lc-comp/csg_core/curi/sqa/build/BUILDROOT/* /vobs/lc-comp/csg_core/curi/sqa/build/SOURCES/*")
dirsToCopy = os.listdir(basePath)
for ignore in filesAndDirsToIgnore:
	if ignore in dirsToCopy:
		dirsToCopy.remove(ignore)
	
myOS = run.distribution()
releasesThisDistro = run.releasesToTest[myOS]
if bool(releasesThisDistro):
	for eachFile in filesToCopy:
		os.system("/bin/cp -aL /vobs/lc-comp/csg_core/curi/sqa/" + eachFile + " /vobs/lc-comp/csg_core/curi/sqa/build/SOURCES/")
		bufferOfFiles.append("/opt/ateTools/curi/testing/" + eachFile + "\n")

for release in releasesThisDistro:
	if len(release) == 0:
		continue
	myTestDict = run.getTests("allTests.csv", False, run.architecture(), [], myOS, release, True)
	if not bool(myTestDict):
		continue
	if os.path.isdir(os.getcwd() + "/build/SOURCES/" + release):
		os.system("/bin/rm -rf " + os.getcwd() + "/build/SOURCES/" + release)
	os.system("/bin/mkdir -p " + os.getcwd() + "/build/SOURCES/" + release)
	for entry in dirsToCopy:
		if entry in myTestDict:
			editedEntry = os.path.realpath(basePath + "/" + entry)
			os.system("/bin/cp -aL " + editedEntry + " /vobs/lc-comp/csg_core/curi/sqa/build/SOURCES/" + release + "/" + entry)
	os.chdir(os.getcwd() + "/build/SOURCES/" + release)
	os.system("set_os " + release)
	for value in myTestDict:
        	oldPath = os.getcwd()
        	foundMakefilePath = run.getMakefilePath(basePath + "/allTests.csv", value)
		if len(foundMakefilePath) == 0:
			continue
		foundPathIndex = foundMakefilePath.rfind("/")
		if foundPathIndex == -1:
			foundPath = ''
        		foundMakefile = foundMakefilePath
		else:
			foundPath = foundMakefilePath[0:foundPathIndex]
			foundMakefile = foundMakefilePath[foundPathIndex + 1:]
		foundPath = os.getcwd() + "/" + value + "/" + foundPath
		os.chdir(foundPath)
        	os.system("make -f " + foundMakefile)
        	os.chdir(oldPath)
	os.chdir(basePath)

rpmFileName = os.getcwd() + "/rpm_files"
if os.path.isfile(rpmFileName):
	os.remove(rpmFileName)
rpmFiles = open(rpmFileName, 'w+')
os.chdir(os.getcwd() + "/build/SOURCES")
startPath = os.getcwd()

def myWalk(pathOrFile, pathBuffer, fileBuffer, textToPrepend='/opt/ateTools/curi/testing'):
	toAdd = pathOrFile.replace(startPath, textToPrepend, 1) + '\n'
	if os.path.isdir(pathOrFile):
		if os.path.islink(pathOrFile):
			return			
		if not toAdd in pathBuffer:
			toAdd = "%dir  %attr(0777,root,root) " + toAdd
			pathBuffer.append(toAdd)
	else:
		if not toAdd in fileBuffer:
			fileBuffer.append(toAdd)
	if not os.path.isdir(pathOrFile):
		return
	dirList = os.listdir(pathOrFile)
	for entry in dirList:
		myWalk(pathOrFile + '/' + entry, pathBuffer, fileBuffer)
myWalk(startPath, bufferOfPaths, bufferOfFiles)
for line in bufferOfPaths:
	rpmFiles.write(line)
for line in bufferOfFiles:
	rpmFiles.write(line)
rpmFiles.close()


os.chdir("..")
currentPlatform = sys.argv[1]
os.system("/usr/bin/rpmbuild -bb SPECS/curi_sqa.spec --define '_topdir /vobs/lc-comp/csg_core/curi/sqa/build' --define 'osName " + currentPlatform + "'")
os.system("/bin/rm -rf SOURCES/* BUILDROOT/*")
os.chdir(origPath)
