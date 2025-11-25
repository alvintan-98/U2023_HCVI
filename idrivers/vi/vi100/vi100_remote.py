#!/usr/bin/python3
import errno
import select
import socket
import os
import sys

ports = []
homeDir = os.getenv('HOME')
portFileIndex = 0
MAX_PORT_FILES = 4
while portFileIndex < MAX_PORT_FILES:
    try:
        portFileName = homeDir + '/vi100Port.' + socket.gethostname() + '.txt' + str(portFileIndex)
        portFile = open(portFileName, 'r')
    except IOError:
        portFileIndex += 1
        continue
    else:
        with portFile:
            port = int(portFile.read())
            ports.append(port)
        portFileIndex += 1

if len(ports) == 0:
    print("must run server first, exiting")
    exit()
# A - output All (Table and Plot)
# T - output Table only (not the Plot)
# P - output Plot only (not the Table)
# V - output Voltage only (not current(I))
# I - output current(I) only (not Voltage)
# B - output current(I) and Voltage
# S - Single shot
# H - Hold
# M - Multiple
# X - eXport CSV data
# C - Clear CSV data
# D - output differential voltage only
# J - output differential voltage and current
synopsis = 'usage: ' + sys.argv[0] + ' '
allowedCommands = ('a', 't', 'p', 'v', 'i', 'b', 's', 'h', 'm', 'x', 'c', 'd', 'j')
synopsis += '[ '
synopsis += ' | '.join(allowedCommands)
synopsis += ' | -h'
synopsis += ' ]'
def printUsage():
    print(synopsis)
    print('commands are case-insensitve')
    print(' A - output All (Table and Plot)')
    print(' T - output Table only (not the Plot)')
    print(' P - output Plot only (not the Table)')
    print(' V - output Voltage only (not current(I))')
    print(' I - output current(I) only (not Voltage)')
    print(' B - output current(I) and Voltage')
    print(' S - Single shot')
    print(' H - Hold')
    print(' M - Multiple')
    print(' X - eXport CSV data')
    print(' C - Clear CSV data')
    print(' D - output differential voltage only')
    print(' J - output differential voltage and current')
    print('-h - prints this help and exits')
    pass

if len(sys.argv) < 2:
    printUsage()
    exit()
command = sys.argv[1]
if (command.find('-h') != -1) or (command.find('-H') != -1):
    printUsage()
    exit()

command = command[0].lower()
if command not in allowedCommands:
    print("unknown command: " + sys.argv[1])
    printUsage()
    exit()

socks = []
for port in ports:
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.connect(('localhost', port))
    sock.setblocking(0)
    socks.append(sock)

for sock in socks:
    success = False
    while not success:
        try:
            sock.send(command)
        except socket.error as e:
            if e.errno != errno.EAGAIN:
                break
            select.select([], [sock], [])
        else:
            success = True
