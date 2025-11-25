import os
import sys
import filecmp
import os.path

def are_dir_trees_equal(dir1, dir2):
        dirs_cmp = filecmp.dircmp(dir1, dir2)
        if len(dirs_cmp.left_only)>0 or len(dirs_cmp.right_only)>0 or \
                len(dirs_cmp.funny_files)>0:
                return False
        (_, mismatch, errors) =  filecmp.cmpfiles(
                dir1, dir2, dirs_cmp.common_files, shallow=False)
        if len(mismatch)>0 or len(errors)>0:
                return False
        for common_dir in dirs_cmp.common_dirs:
                new_dir1 = os.path.join(dir1, common_dir)
                new_dir2 = os.path.join(dir2, common_dir)
                if not are_dir_trees_equal(new_dir1, new_dir2):
                        return False
        return True


excludedPathsAndFiles = ("TI_SQA", "build", "allTests.csv", "buildTests.py", "copyTestCases.py", "rpm_files")
curiTestCaseSourceDir = '/vobs/lc-comp/csg_core/curi/sqa'
curiTestCaseDestDir = '/user/tools/sqa/CURI'
curiTestCases = os.listdir(curiTestCaseSourceDir)
expectedFiles = ["run.py", "helgrind_run.txt"]

def dirWalk(listOfFiles, path=curiTestCaseSourceDir, dest=curiTestCaseDestDir):
        # Loop through files and dirs inside of source directory
	for fileOrDir in listOfFiles:
                # Only find directories (not files) and exclude dirs from the excluded list
		if fileOrDir not in excludedPathsAndFiles and not os.path.isfile(path + "/" + fileOrDir):
                        expectedFiles.append(fileOrDir)
                        # If the test case is not yet in the destination dir, create its directory
			if not os.path.isdir(dest + "/" + fileOrDir):
				os.system("/bin/mkdir " + dest + "/" + fileOrDir)
                                
                        # If the test case is already in the destination but differs from the source, delete and recopy
                        if are_dir_trees_equal(dest + "/" + fileOrDir, path + "/" + fileOrDir) == False:
                                os.system("rm -rf " + dest + "/" + fileOrDir)
                                os.system("/bin/cp -arL " + path + "/" + fileOrDir + " " + dest)
                                os.system("/user/tools/bld_utils/bin/sendfile " + dest + "/" + fileOrDir)
        # Copy run.py and helgrind_run.txt separately (only copy these if they differ from their source
        if (not os.path.exists(dest + "/run.py")) or (filecmp.cmp(path + "/run.py", dest + "/run.py") == False):
                os.system("cp " + path + "/run.py " + dest)
                os.system("/user/tools/bld_utils/bin/sendfile " + dest + "/run.py")
        if (not os.path.exists(dest + "/helgrind_run.txt")) or (filecmp.cmp(path + "/helgrind_run.txt", dest + "/helgrind_run.txt") == False):
                os.system("cp " + path + "/helgrind_run.txt " + dest)
                os.system("/user/tools/bld_utils/bin/sendfile " + dest + "/helgrind_run.txt")

        # Remove any files or dirs from destination dir that are not expected
        currentTestCases = os.listdir(curiTestCaseDestDir)
        for appearingFileOrDir in currentTestCases:
                if appearingFileOrDir not in expectedFiles:
                        os.system("rm -rf " + dest + "/" + appearingFileOrDir)

dirWalk(curiTestCases)
