# !/usr/bin/python
from datetime import date
import os
import sys
import glob
import getpass
import time
import subprocess
import pwd
import time
import threading
import argparse
import shutil
import datetime

release_folder      = '/opt/ltx/releases/'
bin_folder          = '/opt/ltx/bin/'
hut_automation_path = '/opt/ltx_nic/checker_data/hut_automation'


# find the files generated during this script execution
def FindLatestFiles(path, base_time):
    now = time.time()
    files= []
    for filename in os.listdir(path):
        filestamp = os.stat(os.path.join(path, filename)).st_mtime
        filecompare = now - filestamp
        if  filecompare < (now - base_time):
            files.append(filename)
    
    return files

def SendShellCommand(command , rw):
    os.popen(command, rw, 1)

# get the latest os name for the given branch
def GetLatestOsName(branch_name):
    start_date = date.today() 
    dateStr = start_date.strftime("%Y%m%d")
    end_date = date(2021, 9, 1)
    delta = datetime.timedelta(days=1)
    
    fileName =  branch_name + dateStr
    my_file = release_folder + fileName

    i = 0
    while not os.path.exists(my_file) and i < 21:
        start_date -= delta  
        dateStr = start_date.strftime("%Y%m%d")

        fileName =  branch_name + dateStr
        my_file =  release_folder + fileName
        i = i + 1   

    if i < 21:
        return fileName
    else:
        return ''

def check_if_string_in_file(file_name, string_to_search):
    """ Check if any line in the file contains given string """
    # Open the file in read only mode
    linesToSend = []
    with open(file_name, 'r') as read_obj:
        # Read all lines in the file one by one
        for line in read_obj:
            # For each line, check if line contains the string
            if string_to_search in line:
               linesToSend.append(line) 
 
    return linesToSend

def PrintResult(file_name, string_to_search):
    """ Check if any line in the file contains given string """
    # Open the file in read only mode
    fail = True
    i = 0
    with open(file_name, 'r') as read_obj:
        fail = False
        # Read all lines in the file one by one
        for line in read_obj:
            if string_to_search in line:
                if(i < 10): # only print first 10 failures
                    print(line)
                    i += 1              
                fail = True
    return fail

def KillUtlProcess():
    subpro = subprocess.Popen(['ps', '-A'], stdout=subprocess.PIPE)
    output, error = subpro.communicate()

    target_process = {'utlrt', 'utlmon', 'dataviewer', 'smcplus'}
    for line in output.splitlines():
        for proces in target_process:
            if proces in str(line):
                pid = int(line.split(None, 1)[0])
                os.kill(pid, 9)   

def ProcessExists(target_process):
    subpro = subprocess.Popen(['ps', '-A'], stdout=subprocess.PIPE)
    output, error = subpro.communicate()

    for line in output.splitlines():
        if target_process in str(line):
                return True

    return False

def GetUserName(currentuser):
    subpro = subprocess.Popen(['ps', '-A'], stdout=subprocess.PIPE)
    output, error = subpro.communicate()

    target_process = {'utlrt', 'dataviewer', 'smcplus'}
    for line in output.splitlines():
        for proces in target_process:
            if proces in str(line):
                pid = int(line.split(None, 1)[0])
                username = pwd.getpwuid(pid)   
                if not currentuser in username:
                    return username
    return ''

def GetTime():
    return time.strftime('%H:%M:%S')

def Restart_Tester(tester_name):
    command = bin_folder + 'restart_tester -k ' + tester_name
    SendShellCommand(command, 'r')
    time.sleep(30) #waiting for tester to restart
    
def main(branch_name, num_loops):   
    try:
        hut_str = 'HUT AUTOMATION: '
        event_object = threading.Event()
        print(GetTime() + ': '+ hut_str + 'start...')
        base_time = time.time()
        user = getpass.getuser()

        KillUtlProcess()

        print(GetTime() + ': '+ hut_str + 'User: ' + user)

        tester_name = os.uname()[1]
        print(GetTime() + ': '+ hut_str + 'Tester: ' + tester_name)
        
        if((branch_name[-2:] == 'WW') or (branch_name[-2:] == 'SJ')):
            latestOs = GetLatestOsName(branch_name)
        else:
            latestOs = branch_name

        print(GetTime() + ': '+ hut_str + 'OS: ' + latestOs)

        if latestOs == "" :
            print(GetTime() + ': ' + hut_str + 'Error: OS name shouldnot be empty!!!')
            exit()

        if  not os.path.exists(hut_automation_path):
            os.mkdir(hut_automation_path)

        today = date.today()    
        datestr =  today.strftime('%Y%m%d')

        result_path = hut_automation_path + '/' + datestr
        if  not os.path.exists(result_path):
            os.mkdir(result_path)        

        command = 'rm -rf ' + result_path + '/*.txt'
        SendShellCommand(command, 'r')

        filename = 'hut_datalog_output.txt'
        result_file = result_path + '/' + filename
        print(GetTime() + ': '+ hut_str + 'Result file: ' + result_file)

        if  not os.path.exists(result_file):
            open(result_file, 'a').close()      


        path = release_folder + latestOs + '/updates'
        listdir = os.listdir(path)
        latest_build = release_folder + latestOs + '/updates/' + listdir[0]
        unittest_path = latest_build + '/sqa_tests/x86_64_linux_3.10.0/unit_test/HUT/idrivers/rf/reddragon/ReddragonHUT'
        
        print(GetTime() + ': '+ hut_str + 'unittest_path: ' + unittest_path)
      
        if  not os.path.exists(unittest_path):
            print(GetTime() + ': '+ hut_str + 'Error: ' + unittest_path + ' not exist so cannot start the unit test...')
            exit()        

        command = bin_folder + 'set_os ' + latestOs
        SendShellCommand(command, 'r')  
        os.environ['TARGET_NAME'] = latestOs
        os.environ['ARCH_NAME'] = 'x86_64_linux_3.10.0'

        os.chdir(unittest_path)
        unittest_path = unittest_path + '/REDDRAGONTestHUT.ut'

        print(GetTime() + ': ' + hut_str + 'Starting unittest...')
        start_ut_command = unittest_path + ' > ' + result_file
        SendShellCommand(start_ut_command, 'r')
	
	waittime = 20
        while(ProcessExists('utlmon')):
            time.sleep(waittime)

        #KillUtlProcess()  
        #print(GetTime() + ': ' + hut_str + 'Send restart tester command...')
        #Restart_Tester(tester_name)   

        print(GetTime() + ': ' + hut_str + 'Analyzing datalog file...')
        print('')

        print('*******************************TEST STATUS***************************************')
        print('')

        fail = PrintResult(result_file, '*F*')
        fail += PrintResult(result_file, 'exception')


        if(fail == 0):
            print('*********TEST PASSED***********')
        else:
            print('*********TEST FAILED***********')    

        print('')
        print('********************************************************************************')
        print('')

        print(GetTime() + ': ' + hut_str + 'End of the script...')

        exit()

    except Exception as e:
        if 'Operation not permitted' in str(e):
            print(GetTime() + ': ' + hut_str + 'Error: utlrt is already running on this system so cannot start the DCV automation script')
        else:
            print(GetTime() + ': ' + hut_str + 'Exception: ' + str(e))

        exit()

if __name__ == "__main__":

    parser = argparse.ArgumentParser()
    parser.add_argument('-b', '--branch_name', type= str)    
    parser.add_argument('-n', '--num_loops', type= int, default= 1)

    args = parser.parse_args()

    branch_name = args.branch_name
    num_loops = args.num_loops 


    main(branch_name, num_loops)   

