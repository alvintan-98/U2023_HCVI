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
dcv_automation_path = '/opt/ltx_nic/checker_data/dcv_automation/'

def GetSerialNumber(file_name, slot):
    serial_num = ''
    with open(file_name, 'r') as read_obj:
        for line in read_obj:
            if (slot in line and ('Created Instrument:' in line or 'RFDirectDock' in line)):
               x = line.split(',')
               str = x[2]
               serial_num = str[4:]
               return serial_num               

def UpdateSerialNumberInSmcPlusConfigFile(file_name, slot, serial_num):
    new_file_content  = ''
    slot_found = False
    with open(file_name, 'r') as read_obj:
        for line in read_obj:
            if(slot in line):
                slot_found = True
                new_file_content += line            
            elif('serial_nm=' in line and slot_found):
                x = line.split('=')				
                y = x[0]  + '=' + str(serial_num) + '\n'
                new_file_content += y
                slot_found = False
            else:
                new_file_content += line

    with open(file_name, "w") as f:
        f.write(new_file_content)

def UpdateALBSelectionInSmcPlusConfigFile(file_name, alb_name):
    new_file_content  = ''
    alb_found = False
    with open(file_name, 'r') as read_obj:
        for line in read_obj:
            if('Loadboard/' + alb_name in line):
                alb_found = True
                new_file_content += line            
            elif('selected=' in line and alb_found):
                x = line.split('=')				
                y = x[0]  + '=' + str(1) + '\n'
                new_file_content += y
                alb_found = False
            else:
                new_file_content += line

    with open(file_name, "w") as f:
        f.write(new_file_content)        
    
def UpdateSerialNumber(smc_config_file, slots):
    cmi_log_file = ''
    cmi_log_dir = '/opt/ltx_nic/log/'
    for file in os.listdir(cmi_log_dir):
        if file.startswith("cmiService"):
            cmi_log_file = file
            break

    for slot in slots:
        serial_num = GetSerialNumber(cmi_log_dir + cmi_log_file , slot)
        UpdateSerialNumberInSmcPlusConfigFile(smc_config_file, slot, serial_num)

def UpdateSmcPlusConfigFile(file_name, path_str, date_str, file_str, num_loops):
    new_file_content  = ''
    back_up_config = {}
    
    with open(file_name, 'r') as read_obj:
        for line in read_obj:
            if ('Datalog=' in line):
                x = line.split('=')
                back_up_config[x[0]] = x[1]
                y = x[0]  + '=' + 'DLOG_ON' + '\n'
                new_file_content += y
            elif ('OutputToFile=' in line):
                x = line.split('=')
                back_up_config[x[0]] = x[1]
                y = x[0]  + '=' + 'Yes' + '\n'
                new_file_content += y                            
            elif ('Runloops=' in line):
                x = line.split('=')
                back_up_config[x[0]] = x[1]
                y = x[0]  + '=' + str(num_loops) + '\n'
                new_file_content += y
            elif ('UseStdandardFile=' in line):
                x = line.split('=')
                back_up_config[x[0]] = x[1]
                y = x[0]  + '=' + 'no' + '\n'
                new_file_content += y
            elif ('CustomFileName=' in line):
                x = line.split('=')
                back_up_config[x[0]] = x[1]
                y = x[0]  + '=' + path_str + date_str + '/' + file_str + '\n'
                new_file_content += y 
            elif('PrintToDataviewer=' in line):
                x = line.split('=')
                back_up_config[x[0]] = x[1]
                y = x[0]  + '=' + str(1) + '\n'
                new_file_content += y             
            else:
                new_file_content += line

    with open(file_name, "w") as f:
        f.write(new_file_content)

    return back_up_config

def UpdateSmcPlusConfigFile_UpdateBackup(file_name, back_up_config):
    new_file_content  = ''
   
    with open(file_name, 'r') as read_obj:
        for line in read_obj:
            if ('Datalog=' in line):
                x = line.split('=')
                val = back_up_config[str(x[0])]
                y = x[0]  + '=' + val
                new_file_content += y
            elif ('OutputToFile=' in line):
                x = line.split('=')
                val = back_up_config[str(x[0])]
                y = x[0]  + '=' + val
                new_file_content += y                            
            elif ('Runloops=' in line):
                x = line.split('=')
                val = back_up_config[str(x[0])]
                y = x[0]  + '=' + val
                new_file_content += y
            elif ('UseStdandardFile=' in line):
                x = line.split('=')
                val = back_up_config[str(x[0])]
                y = x[0]  + '=' + val
                new_file_content += y
            elif ('CustomFileName=' in line):
                x = line.split('=')
                val = back_up_config[str(x[0])]
                y = x[0]  + '=' + val
                new_file_content += y 
            elif('PrintToDataviewer=' in line):
                x = line.split('=')
                val = back_up_config[str(x[0])]
                y = x[0]  + '=' + val
                new_file_content += y 
            else:
                new_file_content += line

    with open(file_name, "w") as f:
        f.write(new_file_content)


# find the files generated during this script execution
def FindLatestFiles(path, base_time):
    now = time.time()
    files= []
    for filename in os.listdir(path):
        if  os.path.exists(os.path.join(path, filename)):       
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
    while not os.path.exists(my_file) and i < 30:
        start_date -= delta  
        dateStr = start_date.strftime("%Y%m%d")

        fileName =  branch_name + dateStr
        my_file =  release_folder + fileName
        i = i + 1   

    if i < 30:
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
    if os.stat(file_name).st_size  == 0:
        return True;
            
    fail = True
    with open(file_name, 'r') as read_obj:
        fail = False
        # Read all lines in the file one by one
        for line in read_obj:
            if string_to_search in line:
                print(line)
                fail = True
    return fail

def KillUtlProcess():
    subpro = subprocess.Popen(['ps', '-A'], stdout=subprocess.PIPE)
    output, error = subpro.communicate()

    #target_process = {'utlrt', 'utlmon', 'dataviewer', 'smcplus'}
    target_process = {'utlrt', 'utlmon', 'smcplus'}    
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
    
def main(branch_name, num_loops, slots, alb_name, dcv_loop):   
    try:
        dcvstr = 'DCV AUTOMATION: '
        event_object = threading.Event()
        print(GetTime() + ': '+ dcvstr + 'start...')
        base_time = time.time()
        user = getpass.getuser()

        KillUtlProcess()

        print(GetTime() + ': '+ dcvstr + 'User: ' + user)

        tester_name = os.uname()[1]
        print(GetTime() + ': '+ dcvstr + 'Tester: ' + tester_name)

        latestOs = GetLatestOsName(branch_name)

        print(GetTime() + ': '+ dcvstr + 'OS: ' + latestOs)

        if latestOs == "" :
            print(GetTime() + ': ' + dcvstr + 'Error: OS name shouldnot be empty!!!')
            exit()

        datalogfile = dcv_automation_path
        if  not os.path.exists(datalogfile):
            os.mkdir(datalogfile)

        today = date.today()    
        datestr =  today.strftime('%Y%m%d')

        datalogfile = datalogfile + '/' + datestr
        datalog_path = datalogfile
        if  not os.path.exists(datalogfile):
            os.mkdir(datalogfile)        

        command = 'rm -rf ' + datalogfile + '/*.txt'
        SendShellCommand(command, 'r')

        setuplist_file = dcv_automation_path +'smcplus_BoardUser_setuplist_automation.xml'
        print(GetTime() + ': '+ dcvstr + 'Smcplus setuplist file: ' + setuplist_file)
        print('')

        fail = 0
        loop_count  = 1
        if not dcv_loop: 
            loop_count = num_loops
            num_loops = 1        

        loop_idx = 1
        while (loop_idx <= num_loops):
            print(GetTime() + ': '+ dcvstr + 'starting loop : ' + str(loop_idx))

            filename = 'smc_datalog_output.txt'
            if num_loops > 1:                
                filename = 'smc_datalog_output_loop_' + str(loop_idx) + '.txt'
            datalogfile = datalog_path + '/' + filename
            print(GetTime() + ': '+ dcvstr + 'Datalog file: ' + datalogfile)

            if  not os.path.exists(setuplist_file):
                print(GetTime() + ': ' + dcvstr + 'Error: Please check ' +  setuplist_file +' exist.')
                exit()

            if  not os.path.exists(datalogfile):
                open(datalogfile, 'a').close() 

            home = os.getenv('HOME', '/u/' + user) # default:  /u/username           
            config_file_path = home + '/.smcplus_config/'
            config_file_name = 'smcplus.conf'
            setup_list_file = config_file_path + 'smcplus_BoardUser_setuplist_automation.xml'

            shutil.copy(setuplist_file, setup_list_file)    
            shutil.copy(dcv_automation_path + config_file_name, config_file_path + config_file_name)    

            backup_config = UpdateSmcPlusConfigFile(config_file_path + config_file_name, dcv_automation_path, datestr, filename, loop_count)
            UpdateSerialNumber(config_file_path + config_file_name, slots)
            UpdateALBSelectionInSmcPlusConfigFile(config_file_path + config_file_name, alb_name)           

            path = release_folder + latestOs + '/updates'
            listdir = os.listdir(path)
            path = release_folder + latestOs + '/updates/' + listdir[0] + '/x86_64_linux_3.10.0/com'
            
            if  not os.path.exists(path):
                print(GetTime() + ': '+ dcvstr + 'Error: ' + path + ' not exist so cannot start the start_diags...')
                exit()        

            print(GetTime() + ': '+ dcvstr + 'Send restart tester command...')
            Restart_Tester(tester_name)

            command = bin_folder + 'set_os ' + latestOs
            SendShellCommand(command, 'r')  

            print(GetTime() + ': ' + dcvstr + 'Starting smcplus...')
            start_diags_command = path + '/start_diags -t ' + tester_name + ' -r BoardUser -x ' + setup_list_file + ' -a ON'
            SendShellCommand(start_diags_command, 'r')
            time.sleep(20)

            waittime = 20
            while(ProcessExists('utlmon')):
                time.sleep(waittime)

            print(GetTime() + ': ' + dcvstr + 'Backing up cal file and stdf files...')

            stdf_files = FindLatestFiles('/opt/ltx_nic/checker_dlog', base_time)
            for file_name in stdf_files:
                if num_loops > 1: 
                    temp = file_name.split('.')
                    file_name2 = temp[0] + '_loop_' + str(loop_idx) + "." + temp[1]
                    shutil.copy('/opt/ltx_nic/checker_dlog/' + file_name, datalog_path + '/' + file_name2)
                else:
                    shutil.copy('/opt/ltx_nic/checker_dlog/' + file_name, datalog_path + '/' + file_name)

            KillUtlProcess()  
            print(GetTime() + ': ' + dcvstr + 'Send restart tester command...')
            Restart_Tester(tester_name)   

            UpdateSmcPlusConfigFile_UpdateBackup('/u/' + user + '/.smcplus_config/smcplus.conf', backup_config);      

            print(GetTime() + ': ' + dcvstr + 'Analyzing datalog file...')

            fail = PrintResult(datalogfile, '  F  ')
            fail += PrintResult(datalogfile, '  A  ')  

            print(GetTime() + ': ' + dcvstr + 'Stopping smcplus...')
            print(GetTime() + ': '+ dcvstr + 'end of loop : ' + str(loop_idx))

            loop_idx += 1

            print('')

        print('')
        print('*******************************TEST STATUS***************************************')
        print('')
        if(fail == 0):
            print('*********TEST PASSED***********')
        else:
            print('*********TEST FAILED***********')    

        print('')
        print('********************************************************************************')
        print('')

        cal_files = FindLatestFiles('/opt/ltx_nic/calfiles', base_time)
        for file_name in cal_files:
            shutil.copy('/opt/ltx_nic/calfiles/' + file_name, datalog_path + '/' + file_name)

        #mmWaveDir = '/opt/ltx_nic/calfiles/mmWave/'
        #if  os.path.exists(mmWaveDir):
		#	cal_files = FindLatestFiles(mmWaveDir, base_time)
		#	for file_name in cal_files:
		#		shutil.copy(mmWaveDir + file_name, datalog_path + '/' + file_name)  
            
        print(GetTime() + ': ' + dcvstr + 'End of the script...')

        exit()

    except Exception as e:
        os.environ['SMC_AUTOMATION_START'] = ''
        if 'Operation not permitted' in str(e):
            print(GetTime() + ': ' + dcvstr + 'Error: utlrt is already running on this system so cannot start the DCV automation script')
        else:
            print(GetTime() + ': ' + dcvstr + 'Exception: ' + str(e))

        exit()

if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument('-b', '--branch_name', type= str)    
    parser.add_argument('-l', '--num_loops', type= str, default= 1)
    parser.add_argument('-s','--slots', type= str)
    parser.add_argument('-a','--alb_name', type= str)
    parser.add_argument('-d','--dcv_loop', type= bool, default= False)


    args = parser.parse_args()

    branch_name = args.branch_name
    num_loops = args.num_loops 
    slot_str = args.slots
    slots = slot_str.split(',')
    alb_name = args.alb_name
    dcv_loop = args.dcv_loop

    main(branch_name, num_loops, slots, alb_name, dcv_loop)        
