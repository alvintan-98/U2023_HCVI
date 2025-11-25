#!/usr/bin/python3

import sys
import os
import re
from os import environ
import json
import glob
import datetime, time
from time import localtime, strftime
from subprocess import PIPE,Popen
import socket
import platform
import xml.etree.ElementTree

# print (remaining meters)
def printRemain(sdb):
    for i in range(129, 300):
        slot = str(i)
        if slot in sdb:
            print (" %3s %-35s %-10s %-8s %-12s %-25s" % (slot, sdb[slot]['name'], sdb[slot]['pass'], sdb[slot]['partnum'], sdb[slot]['serialnum'], sdb[slot]['caldate']))

def printSingleCage(sdb):
    print ('Cage 0:')
    for slot in sorted(sdb.keys(), key=float):
        if int(slot) > 128:
            print (" %3s %-35s %-10s %-8s %-12s %-25s" % (slot, sdb[slot]['name'], 'pass', sdb[slot]['partnum'], sdb[slot]['serialnum'], sdb[slot]['caldate']))
        else:
            print (" %3s %-35s %-10s %-8s %-12s %-25s" % (slot, sdb[slot]['name'], sdb[slot]['pass'], sdb[slot]['partnum'], sdb[slot]['serialnum'], sdb[slot]['caldate']))

# DMDx, cage 0 owns slots 0 - 31, and cage 1 owns slots 32 - 63
def printDMDxType(sdb):
    print ('Cage 0:')
    for i in range(32):
        slot = str(i)
        if slot in sdb:
            print (" %3s %-35s %-10s %-8s %-12s %-25s" % (slot, sdb[slot]['name'], sdb[slot]['pass'], sdb[slot]['partnum'], sdb[slot]['serialnum'], sdb[slot]['caldate']))
    print ('Cage 1:')
    for i in range(32, 64):
        slot = str(i)
        if slot in sdb:
            print (" %3s %-35s %-10s %-8s %-12s %-25s" % (slot, sdb[slot]['name'], sdb[slot]['pass'], sdb[slot]['partnum'], sdb[slot]['serialnum'], sdb[slot]['caldate']))
    printRemain(sdb)

# Xseries, cage 0 owns slots 1-32, cage 1 owns slots 33-64, etc.  Slot 0 refers to the backplane.
def printXseries (sdb, cnt):
    backplaneSlot = ('32', '64', '96')
    for i in range(cnt):
        print ('Cage %d:' % i)
        if i == 0:
            slot = str(i)
            if slot in sdb:
                # ignore slot 0, always pass
                print (" %3s %-35s %-10s %-8s %-12s %-25s" % (slot, sdb[slot]['name'], 'pass', sdb[slot]['partnum'], sdb[slot]['serialnum'], sdb[slot]['caldate']))

        s = 32 * i + 1
        e = s + 32
        for i in range(s, e):
            slot = str(i)
            if slot in sdb:
                # ignore backpalane, always pass
                if slot in backplaneSlot:
                     print (" %3s %-35s %-10s %-8s %-12s %-25s" % (slot, sdb[slot]['name'], 'pass', sdb[slot]['partnum'], sdb[slot]['serialnum'], sdb[slot]['caldate']))
                else:
                    print (" %3s %-35s %-10s %-8s %-12s %-25s" % (slot, sdb[slot]['name'], sdb[slot]['pass'], sdb[slot]['partnum'], sdb[slot]['serialnum'], sdb[slot]['caldate']))
    printRemain(sdb)

calfiles = "/opt/ltx_nic/calfiles"
user_data = "/opt/ltx_nic/user_data"

mdelta = 120
FXdigSlot = 16
FXtmuSlot = 17

if environ.get('CALFILES') and os.path.isdir(environ.get('CALFILES')):
    calfiles = environ.get('CALFILES')

if environ.get('LTXC_USER_DATA_DIR') and os.path.isdir(environ.get('LTXC_USER_DATA_DIR')):
    user_data = environ.get('LTXC_USER_DATA_DIR')

me = os.path.basename(__file__)
me = re.sub(r'\..*', '', me)

utl_iu_data = user_data + "/utl_iu_data"

if not os.path.isfile(utl_iu_data):
    sys.exit("ERROR: Cannot find %s, cannot continue, exiting now." % utl_iu_data)

sdb = {}
with open(utl_iu_data, "r") as f:
    lines = f.read().split('\n')
    for line in lines:
        m = re.search("Testhead\s+(\d+)\s+(.*?)\s+(.*?)\s{1}(\d+)\s{1}(.*?)\s+(\S*)", line)
        if m:
            # Do not display any LTXC_DVM_CHCD
            if 'LTXC_DVM_CHCD' in line.upper():
                continue
            slot = m.group(1)
            board = m.group(2)
            partnum = m.group(3)
            serialnum = m.group(6)
            caldate = "-"
            sdb[slot] = {}
            sdb[slot]['name'] = board
            sdb[slot]['partnum'] = partnum
            sdb[slot]['serialnum'] = serialnum
            sdb[slot]['caldate'] = caldate
f.close()

#print(json.dumps(sdb, indent = 4))

if not sdb:
    with open(utl_iu_data, "r") as f:
        lines = f.read().split('\n')
        for line in lines:
            m = re.search("Testhead\s+(\d+)\s+(.*?)\s+", line)
            if m:
                slot = m.group(1)
                board = m.group(2)
                board = re.sub('\s.*', '', board)
                sdb[slot] = {}
                sdb[slot]['name'] = board
    f.close()

separator = '$$'

# determine tester type
testerType = "Unknown"
# DMDx
#If slot 30 == THCTL, tester type = DMDx.
#If slot 62 == THCTL, tester type = DMDx with cage 0 and cage 1 present.
if '62' in sdb and 'THCTL' in sdb['62']['name']:
    testerType = 'DMDx' + separator + '2'
elif '30' in sdb and 'THCTL' in sdb['30']['name']:
    testerType = 'DMDx' + separator + '1'

# Xseries
# If slot 1 == SSBA, tester type = Xseries.  Look for SSBA also in slots 33, 65, 97.
#Single SSBA means LX or Pax.
#Two SSBA means MX or MX20c
#Four SSBA means EX

if testerType == 'Unknown':
    SSBACnt = 0
    checkList = ('SSBA', 'LTXC_STEPBUSII_ADAP_NEW', 'LTXC_STEPBUSII_ADAP_TERM', 'LTXC_STEPBUSIII')

    if '1' in sdb and sdb['1']['name'].upper() in checkList:
        SSBACnt += 1;
    if '33' in sdb and sdb['33']['name'].upper() in checkList:
        SSBACnt += 1;
    if '65' in sdb and sdb['65']['name'].upper() in checkList:
        SSBACnt += 1;
    if '97' in sdb and sdb['97']['name'].upper() in checkList:
        SSBACnt += 1;

    if SSBACnt == 1:
        testerType = 'Xseries - LX/Pax' + separator + '1'
    elif SSBACnt == 2:
        testerType = 'Xseries - MX/MX20c' + separator + '2'
    elif SSBACnt == 4:
        testerType = 'Xseries - EX' + separator + '4'

# DxV
# If slot 30 == VBP (P/N == 974-1675), tester type = DxV
if testerType == 'Unknown':
    if '30' in sdb and 'VBP' in sdb['30']['name'].upper():
        testerType = 'DxV' + separator + '1'
        if '31' not in sdb:
            slot = '31'
            sdb[slot] = {}
            sdb[slot]['name'] = 'VTREF'
            sdb[slot]['partnum'] = '974-1676'
            sdb[slot]['serialnum'] = '11482324'
            sdb[slot]['caldate'] = "-"

# DMD
# If slot 9 == DIBU (P/N == 671-7045), tester type = DMD (D-10)
if testerType == 'Unknown':
    if '9' in sdb and 'DIBU' in sdb['9']['name'].upper():
        testerType = 'DMD (D-10)' + separator + '1'


filterList = [calfiles + "/[a-z]*-[0-9]",
              calfiles + "/[a-z]*-[0-9][0-9]",
              calfiles + "/[a-z]*-[0-9][0-9][0-9]",
              calfiles + "/CTMU_th1",
              calfiles + "/group_offsets_th1",
              calfiles + "/levels_PPMU",
              calfiles + "/sys_cal_th1"]

cflist = [j for i in [glob.glob(l) for l in filterList] for j in i]

fxtmu = calfiles + "/CTMU_th1"
ttmutime = 0

if os.path.isfile(fxtmu):
    ttmutime = os.stat(fxtmu).st_mtime

fxdigital = calfiles + "/group_offsets_th1"

tdigtime = 0
if os.path.isfile(fxdigital):
    tdigtime = os.stat(fxdigital).st_mtime

# Now
ltime = int(time.time())

for slot in sorted(iter(sdb.keys()), key=float):
    ppf = "pass"
    pf = "pass"
    sd = "%03d" % int(slot)
    pdbs = glob.glob(user_data + "/slot" + sd + "_*.xml")

    #this variable indicate whether or not DD1096 instrument contains SLOT_TO_SLOT_TIMING check
    D10SotToSlotCheck = False

    #Xseries TH_TMBDX_DIR_TMP require FXTMP_CALIBRATION.DC_CAL
    XFTMP_FXTMP_CALIBRATION = False
    ppfcaldate = "-"
    pfcaldate = "--"
    oldestCalTime = 0

    if pdbs:
        # Parse the xml file (as its content is xml indeed)
        root = xml.etree.ElementTree.parse(pdbs[0]).getroot()
        ptime = 0
        # For every task, get its Name, Calibration interval and Release if any
        for task in root.findall('Task'):
            taskname = task.attrib.get('Name')
            calint = task.attrib.get('CalInt')
            if not calint:
                calint = "0"
            trel = task.attrib.get('Release')
            if not trel:
                trel = "Unspecified"
            # Look for Results in every task, get the Time attribute
            for result in task.findall('Result'):
                timeattr = result.attrib.get('Time')
                if not timeattr:
                    continue
                m = re.search('(\d{4})(\d{2})(\d{2})_(\d{2})(\d{2})(\d{2})', timeattr)
                if not (m or trel):
                    continue
                t  = datetime.datetime(int(m.group(1)), int(m.group(2)), int(m.group(3)),
                                       int(m.group(4)), int(m.group(5)), int(m.group(6)))
                itime = int(time.mktime(t.timetuple()))
                # itime is read from the PDB. The time the diag was run in integer

                # Special cases
                # Xseries
                # LTXC_TH_TMBDFX_DIR_TMP_REFCLK and LTXC_TH_PECFX2 instruments ignore FACTORY_CHECKER
                if 'Xseries' in testerType:
                    if ('LTXC_TH_TMBDFX_DIR_TMP_REFCLK' in sdb[slot]['name'].upper() or 'LTXC_TH_PECFX2' in sdb[slot]['name'].upper()) and 'FACTORY_CHECKER' in taskname.upper():
                        continue
                    if 'LTXC_TH_TMBDFX_DIR_TMP' in sdb[slot]['name'].upper() and 'FXTMP_CALIBRATION.DC_CAL' in taskname.upper():
                        XFTMP_FXTMP_CALIBRATION = True
                # DMDx
                # Ignore all non SDU check
                if 'DMDx' in testerType:
                    if slot == '0' and 'SDU' in sdb[slot]['name'].upper() and 'SDU' not in taskname.upper():
                        continue
                # DxV
                # Ignore all non SDU3 and non VTHCTL tasks
                if 'DxV' in testerType:
                    if slot == '0' and 'SDU3' not in taskname.upper() and 'VTHCTL' not in taskname.upper():
                        continue
                # There is one Fail attribute, so flag the DCV as fail (globally)
                if result.attrib.get('Fail'):
                    pf = "fail"
                    if (int(calint) > 0) :
                        if (int(oldestCalTime) < int (itime) ) : 
                            oldestCalTime=itime
                            pfcaldate = datetime.datetime.fromtimestamp(itime)
                # Compute time diffs
                difftime = ltime - itime
                difftimemin = difftime / 60
                difftimehour = difftime / 3600
                # Special D10 slot2slot timing cal
                if 'DMD (D-10)' in testerType and 'D1096' in sdb[slot]['name'] and 'SLOT_TO_SLOT_TIMING' in taskname.upper():
                    D10SotToSlotCheck = True
                if pf == "pass" and itime > ptime:
                    ptime = itime
                    rel = trel
                # Handle the expired and fail status
                if ppf != "expired":
                    ppf = pf
                    if (int(calint) > 0) :
                        if (int (oldestCalTime) <itime) : 
                            oldestCalTime=itime
                            ppfcaldate = datetime.datetime.fromtimestamp(itime)
                if pf == "fail":
                    ppf = pf
                    if (int(calint) > 0) :
                        if (int (oldestCalTime) < int (itime) ) : 
                            oldestCalTime=itime
                            ppfcaldate = datetime.datetime.fromtimestamp(itime)

                # FX timing calibration stuff
                if taskname == "FXTMP_CALIBRATION.TIMING_CAL" and slot == FXtmuSlot:
                    dtime = abs(ttmutime - itime)
                    sdb[slot]['mtime'] = ttmutime
                    sdb[slot]['pass'] = '-'
                    sdb[slot]['caldate'] = '-'
                    if dtime < mdelta:
                        sdb[slot]['pass'] = pf
                        sdb[slot]['caldate'] = pfcaldate

                if taskname == "FXDIG_CAL.TIMING_2.STD_TIMECAL_TPCAL" and slot == FXdigSlot:
                    sdb[slot]['mtime'] = tdigtime
                    sdb[slot]['pass'] = '-'
                    sdb[slot]['caldate'] = '-'
                    dtime = abs(tdigtime - itime)
                    if dtime < mdelta:
                        sdb[slot]['pass'] = pf
                        sdb[slot]['caldate'] = pfcaldate
                # Instrument status is not fail, but calibration interval has exceeded
                # So set the instrument status as expired
                if pf != "fail" and m and int(calint) > 0 and difftimehour > int(calint):
                    ppf = "expired" # The calibration timestamp exceeds the last time cal was run.
                                    # The calibration is not valid and has expired.
                    if (int(calint) > 0) :
                        oldestCalTime=itime
                        ppfcaldate = datetime.datetime.fromtimestamp(itime)
                        
        # Push back results to slot dictionnary
        if 'mtime' in sdb[slot]:
            dtime = abs(int(sdb[slot]['mtime'] - ptime))
            if dtime < mdelta:
                sdb[slot]['pass'] = ppf
                sdb[slot]['caldate'] = ppfcaldate

        if 'name' in sdb[slot]:
            sdb[slot]['pass'] = ppf
            sdb[slot]['caldate'] = ppfcaldate

        if 'DMD (D-10)' in testerType and 'D1096' in sdb[slot]['name'].upper() and sdb[slot]['pass'] != "fail" and not D10SotToSlotCheck:
            sdb[slot]['pass'] = "expired"
            sdb[slot]['caldate'] = "-"

        if 'Xseries' in testerType and 'LTXC_TH_TMBDFX_DIR_TMP' in sdb[slot]['name'].upper() and sdb[slot]['pass'] != "fail" and not XFTMP_FXTMP_CALIBRATION:
            sdb[slot]['pass'] = "expired"
            sdb[slot]['caldate'] = "-"

    elif 'name' in sdb[slot]:
        sdb[slot]['pass'] = "unknown" #PDB file is not found. Status unknown
        sdb[slot]['caldate'] = "-"

# final pass on data and dump

for slot in sorted(iter(sdb.keys()), key=float):
    if sdb[slot]:
        if 'name' not in sdb[slot]:
            sdb[slot]['name'] = "Undefined"
        if 'pass' not in sdb[slot]:
            sdb[slot]['pass'] = "Unknown"
        if 'partnum' not in sdb[slot]:
            sdb[slot]['partnum'] = "Undefined"
        if 'serialnum' not in sdb[slot]:
            sdb[slot]['serialnum'] = "Undefined"
        if 'caldate' not in sdb[slot]:
            sdb[slot]['caldate'] = "Undefined"

# this doesn't work on C6 from optool.  OK on cmdline
#proc = Popen(['hostname'], stdout=PIPE)
#host = proc.communicate()[0].rstrip()
host = socket.gethostname().rstrip()

#proc = Popen(['uname', '-r'], stdout=PIPE)
# os = proc.communicate()[0].rstrip()
pid = os.getpid()
tmpFile = "/tmp/un" + str(pid)
cmd = "uname -r > " + tmpFile
os.system(cmd)
with open(tmpFile) as f:
  oss = f.readline().rstrip()
cmd = "rm -f  " + tmpFile
os.system(cmd)
os = oss

#proc = Popen(['date'], stdout=PIPE)
#ts = proc.communicate()[0].rstrip()
curDate = datetime.datetime.now()
ts = curDate.strftime("%a %b %d %H:%M:%S %z %Y")

print ("Host: %s" % host)
if testerType == 'Unknown':
    print ("Tester Type: %s" % testerType)
    printSingleCage(sdb)
else:
    tester = testerType.split(separator)[0]
    cageNum = int(testerType.split(separator)[1])
    print ("Tester Type: %s" % tester)

    if tester == 'DMDx':
        if cageNum == 1:
            printSingleCage(sdb)
        else:
            printDMDxType(sdb)
    elif 'Xseries' in tester:
        printXseries(sdb, SSBACnt)
    else:
        printSingleCage(sdb)

