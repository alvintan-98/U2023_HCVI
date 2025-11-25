#**************************************************************************    
# (c) Copyright 2002-2010 LTX-Credence Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of LTX-Credence.  All Rights Reserved.                                *
#**************************************************************************    
import collections.abc, os, re, select, socket, struct, sys, threading

sys.tracebacklimit = 0			# Eliminate error traceback lines. Locally set to larger value if traceback needed.

defaultCapPort = 6620
procSessionId  = 0
procBasePortId = 0

CapRev = "1.1"   # CapRev 1.1 sends client name and rev to server on socket create.

def initCapSetup():
	global procSessionId
	global procBasePortId
	global defaultCapPort
	penv = os.getenv("COSMOS_CAPPORT")
	if penv is not None: defaultCapPort = procBasePortId = int(penv)
	penv = os.getenv("COSMOS_CAPSESSIONID") # SessionID overrides basePort.
	if penv is not None: defaultCapPort = procSessionId = int(penv)

initCapSetup() # Initialize base params

# Capture interactive usage or not.
#  This is an obscure check that is documented in the python manual.
isInteractive = hasattr(sys, "ps1")
	
#----------------------------------------------------------
#----------------------------------------------------------
def _trim(val, trimWidth, dolower):
	if val[-1] == 'L': val = val[:-1]
	else: dolower = 1
	if trimWidth != 0: val = val[2:]
	if dolower: val = val.lower()
	if trimWidth < 0:
		while len(val) < -trimWidth: val = '0' + val
	elif trimWidth > 0:
		while len(val) < trimWidth: val = ' ' + val	
	return val
	
def _phex(val, trimWidth):
	if (val >= 0): return _trim(hex(val), trimWidth, 0)
	nval = -int(val)
	dolower=0
	if (nval <= 0xffffffff):
		nval ^= 0xffffffff
		dolower=1
	else: nval ^= 0xffffffffffffffff
	nval += 1
	return _trim(hex(nval), trimWidth, dolower)

def phex(val, trimWidth=0, grp=8, offs=""):
	"""Simple method to print hex values (unsigned) without sign character."""

	if isinstance(val, int):   return _phex(val, trimWidth)
	if isinstance(val, float): return _phex(int(val), trimWidth)

	msg = ""
	sep = ""
	i = 0
	j = 0
	for elem in val:
		msg += sep
		msg += _phex(int(elem), trimWidth)
		i += 1
		j += 1
		if j >= grp:
			sep = "\n"
			sep += offs
			j = 0
		else: sep = " "
	return msg

#----------------------------------------------------------
#----------------------------------------------------------
class CommError(RuntimeError):
	"""Exception class for handling CAP::Communication errors"""

	def isSequence(self, val):
		"""Determine if argument is a sequence of objects.  **not a String**"""		
		return isinstance(val, collections.abc.Sequence) and not isinstance(val, str)

	def compactArgs(self, args):
		"""Compact a multi-level list/tuple into a string"""
		if isinstance(args, str):
			return args			# Return string directly. Do not iterate.
		msg = ""
		for x in args:
			if isinstance(x, collections.abc.Sequence): val = self.compactArgs(x)
			else: val = str(x)
			if (len(val) > 0):
				if (len(msg) > 1): msg += " "
				msg += val
		return msg # Return built up msg string

	def splitMsg(self, msg):
		"""Clean a message control characters and split on \n boundaries"""
		# convert formfeed / linefeed to newline
		# convert \t and multi-char spaces to single space
		# then split to separate strings at new line break points.
		return msg.split("\n")

	def __init__(self, name, args):
		"""Takes an arbitrary list of arguments and constructs into a clean display string"""
		msgList = []
		if self.isSequence(args):
			for x in args: 	# Build 1 top-level list, un-nesting all lower levels into single strings.
				if isinstance(x, collections.abc.Sequence): val = self.compactArgs(x)
				else: val = str(x)
			for y in self.splitMsg(val): msgList.append(y)
		else:
			val = str(args)
			for y in self.splitMsg(val): msgList.append(y)

		self.args = (name, msgList)

#----------------------------------------------------------
#----------------------------------------------------------	
class BitArray:
	"""Class to represent a BitArray overlay on an integer array"""

	def __init__(self, bits):
		self.numBits = bits
		self.arr     = []
		bits += 31
		bits /= 32
		while (bits > 0):
			self.arr.append(0)

	def size(self):
		return len(self.arr)

#----------------------------------------------------------
#----------------------------------------------------------	
LinkerrPrint = 1
class CapSocket:
	"""
	CAP Sockect connection object.
	Each socket instance represents a separate thread on the CAP server.
	By default there is one CapSocket per python process.
	The CapSocket is referenced by many CapArea's. For a CapArea transaction
	the CapSocket is locked for the duration of the communication hand-shake.
	The CapSocket owns the raw format of data (read/write) for the connection.
	"""
	
	def _doConnect(self,host,port,doScan):
		servAddr = (host,port)
		self.sockName = "Host["+host+"]:port["+str(port)+"]"
		self.sockAddr = ""
		try:
			self._workerSock.connect(servAddr)
			self.sockAddr = host+"#"+str(port)
			return 0
		except socket.error as msg:
			if not doScan:
				raise CommError("CapSocket: Error connecting to "+self.sockName, msg) from None
			if msg: return msg
		return "no server"

	def __init__(self, requestAddr, port=0):
		"""
		Created with reference Host and port#.  If not provided, defaults to localHost.
		Upon connection, the serverName and socket revision are retrieved and validated.
		"""
		global LinkerrPrint
		
		self._workerSock = socket.socket(socket.AF_INET, socket.SOCK_STREAM, socket.IPPROTO_TCP)
		# Set NOLINGER so when the socket dies, it closes immediately so addr# is not locked.
		NOLINGER = struct.pack('ii', 0,0)
		self._workerSock.setsockopt(socket.SOL_SOCKET, socket.SO_LINGER, NOLINGER)
		self.serverName  = ""
		self.sockName    = ""
		self.sockAddr    = ""
		self.syncCount   = 0
		self.errCount    = 0
		self.garbageText = ""
		self.lastTag     = ""
		self.readtimeout = 5.0
		self._replayTag  = ""
		self._readBuf    = ""
		self._readIdx    = 0
		# Get a lock object to allow mutual exclusive read/write processing on the socket.
		self.accessLock  = threading.Lock()

		if (not isinstance(requestAddr, str)): requestAddr = ""
		asplit = requestAddr.split("#")
		serverHost = asplit[0]
		if (len(serverHost) == 0): serverHost = socket.gethostname()
		if (not isinstance(port, int)): port = 0
		if (port == 0):
			if (len(asplit) == 2):
				port = int(asplit[1])

		doScan = 0
		if (port == 0):
			port = defaultCapPort  # Do a port scan based on our default port#
			doScan = port +10

		while 1:
			emsg = self._doConnect(serverHost,port,doScan)
			if not emsg: break # got a good connection.
			if port < doScan: port += 1
			else:						# Port scan found no active ports.
				raise CommError("CapSocket: Error connecting to Host["+serverHost+
								"]:Ports["+str(defaultCapPort)+".."+str(port)+"]", emsg)

		# First send name and rev to server (CapLinkRev 1.1 update).
		self.sendData("<NAM>"+sys.argv[0].split('/')[-1]+"</NAM><REV>"+CapRev+"</REV>")

		if ((self.readTag(1) == "<NAM>") and (self.readTag(0) == "</NAM>")):
			self.serverName = self.garbageText
		else:
			raise CommError("CapSocket: Socket corruption detected "+self.sockName, 
							"Misconstructed server Name, Tag= "+self.lastTag+
							", GarbageText= "+self.garbageText)

		if ((self.readTag(0) == "<REV>") and (self.readTag(0) == "</REV>")):
			self.linkRev = self.garbageText
		else:
			raise CommError("CapSocket: Socket corruption detected "+self.sockName, 
							"Misconstructed CapLink revision, Tag= "+self.lastTag+
							", GarbageText= "+self.garbageText)
		
		if (self.linkRev == "1.0"):
			perr = LinkerrPrint
			tag = self.readTag(1)
			if (tag == "<EXC>"):
				while (1):  # Flush expected exception due to link name/rev that was sent.
					tag = self.readTag(0)
					if (not tag): break
					if (tag == "</EXC>"):
						perr = 0
						break
					if (tag == "<BYE/>"):
						self.replayTag(tag)
						break
					#print("  Consumed tag:", tag, " garbage:", self.garbageText)
			else: self.replayTag(tag)
			if perr:
				LinkerrPrint = 0
				print ("Warning: CapSocket Link revision mis-match "+self.sockName, 
					   "Server Rev "+self.linkRev+" != Client Rev "+CapRev)
		
	def __del__(self):
		"""On destruction inform server that we are going away."""
		self.sendData("<BYE/>")
		self.shutdown()
		
	def shutdown(self):
		"""Closes socket and set for bit-bucket operation"""
		if (self._workerSock):
			wSoc = self._workerSock
			self._workerSock = 0
			wSoc.close()
		
	def isAlive(self):
		"""Test for socket being valid"""
		return self._workerSock != 0
		
	#---------------------------------------------------------
	# Error counters for debug assist.
	def incSyncCount(self):
		"""Counts number of ReSync's for connection."""
		self.syncCount += 1

	def incErrCount(self):
		"""Counts number of Errors detected on connection."""
		self.errCount += 1

	#---------------------------------------------------------
	# Read data interface:
	def hasData(self, waitFlg):
		"""Returns true if data available. Dly=0 do poll, -1 waits forever, other == wait timeout"""
		if (self._workerSock):
			wdly = 0.0
			if (waitFlg): wdly = self.readtimeout
			if (wdly < 0): # with neg time, wait forever until data shows up.
				readySet = select.select([self._workerSock],[],[])
			else:
				readySet = select.select([self._workerSock],[],[],wdly)
			return len(readySet[0])
		return 0

	def getC(self, waitFlg):
		"""Returns next character. Dly=0 get avaiable, -1 waits forever, other == wait timeout"""
		if (self._readIdx >= len(self._readBuf)): # Need to read data from socket.
			if (self._workerSock == 0):      return 0 # No socket, return 0.
			if (self.hasData(waitFlg) == 0): return 0 # No data available.
			self._readIdx = 0 # Point to first char in new buffer
			self._readBuf = self._workerSock.recv(4096)
			#print("socket ReadData:", self._readBuf)
			if (len(self._readBuf) == 0): # Showing data with no data indicates a closed socket.
				self._readBuf = "<BYE/>"  # Initiate a normal socket disconnect.
				
		cval = self._readBuf[self._readIdx]
		self._readIdx += 1
		return chr(cval)

	def skipSpace(self, waitFlg):
		"""Simple Skip WhiteSpace. Dly=0 get avaiable, -1 waits forever, other == wait timeout"""
		while (1): # Skip white-space
			c = self.getC(waitFlg)
			if (c == 0): return 0
			if (c.isspace() == 0): return c
		
	def ungetC(self):
		"""Push back last read character."""
		self._readIdx -= 1

	def consumeC(self, exp):
		"""Returns true if next character matches expected value. Exp=0 skip check."""
		if (exp == 0): return 0
		if (self.getC(1) == exp): return 0
		self.ungetC()
		return 1

	def clearInput(self):
		"""Flush input and socket data.  Used when resyncing connection."""
		self.lastTag  = ""
		self._readBuf = ""
		self._readIdx = 0
		while (self.hasData(0)): # Flush all waiting input.
			buff = self._workerSock.recv(4096)
			if (len(buff) == 0):
				break # broken socket reads nothing showing has data.

	#---------------------------------------------------------
	# Send data interface:
	def sendData(self, data):
		"""Send all accumulated data"""
		if (self._workerSock):
			if (self.sockAddr):
				#print("socket SendData:", data)
				self._workerSock.sendall(data.encode())

	#---------------------------------------------------------
	# Basic XML tag parsing interface:
	def replayTag(self, tag):
		"""Reset the tag for reading on next call to nextTag()"""
		self._replayTag = tag

	def readTag(self, waitFlg):
		"""Return next tag.  Dly=0 get avaiable, -1 waits forever, other == wait timeout"""
		tag = self._replayTag			# Init to replay tag
		self._replayTag	= ""			# Reset replay to empty
		if (len(tag) > 0): return tag
		
		self.garbageText = ""
		c = self.skipSpace(waitFlg)
		while ((c != '<') and (c != 0)):
			self.garbageText += c
			c = self.getC(waitFlg)			
		
		if (c != 0):
			tag = c # Consume initial '<' here so we can detect re-sequenced tags.
			while (1):
				c = self.getC(waitFlg)
				if (c == 0): break
				if (c == '<'): # Handle tag resequencing.
					self.garbageText += tag
					tag = ""
				tag += c
				if (c == '>'):
					self.lastTag = tag
					return tag
		
		# Nonvalid tag if we got here.
		self.garbageText += tag
		return ""

	#---------------------------------------------------------
	# String value read.
	def readToken(self):
		"""Return next token. With default timeout, since token should be here or in transit."""
		c = self.skipSpace(1)
		sval = ""
		while ((c != '<') and (c != '>') and (c != 0) and (c.isspace() == 0)):
			sval += c
			c = self.getC(1)
		if ((c != 0) and (c.isspace() == 0)): self.ungetC()
		if (sval == "."): sval = ""
		return sval

	#---------------------------------------------------------
	# Integer value read.
	def readLL(self, expTrailer, allowL=1):
		"""Return next integer/long value. With default timeout, since value should be in transit."""
		val = 0 # Read into a Long integer value
		c = self.skipSpace(1)
		neg = (c == '-')
		if (neg): c = self.getC(1)
		
		while ((c != 0) and (c.isdigit())):
			val *= 10
			val += (ord(c) - ord('0'))
			c = self.getC(1)

		if (neg): val = -val;

		if ((c == 'L') and (allowL)):
			c = self.getC(1)
		
		if ((c != 0) and (expTrailer == 0)): self.ungetC()
		elif (c != expTrailer):
			self.ungetC()
			name = "CapSocket::readI: syntax error"
			if (allowL): name = "CapSocket::readLL: syntax error"				
			raise CommError(name, "Read value= "+str(val)+", expectTrailer= '"+expTrailer+"', actual= '"+c+"'")
		
		return val

	def readI(self, expTrailer):
		return int(self.readLL(expTrailer, 0))

	def readD(self, expTrailer):
		"""Return next double value. With default timeout, since value should be in transit."""
		c = self.skipSpace(1)
		dstr = ""
		while (1): # Accumulate characters till an expected separator is detected.
			dstr += c
			c = self.getC(1)
			if ((c == expTrailer) or (c == '<')): break # Expected trailers first
			if ((c == '>') or (c == '(') or (c == ')')): break # Unexpected but possible trailers
			if ((c == 0) or (c.isspace())): break # Null and space terminators.
		
		if ((c != 0) and (expTrailer == 0)): self.ungetC()
		elif (c != expTrailer):
			self.ungetC()
			raise CommError("CapSocket::readD: syntax error", 
							"Read value= "+str+", expectTrailer= '"+expTrailer+"', actual= '"+c+"'")
		return float(dstr)

	#---------------------------------------------------------
	# String value read.
	def readS(self, expTrailer):
		"""Return next string value. With default timeout, since value should be in transit."""
		i = self.readI(' ')
		sval = ""
		while (i>0): 
			sval += self.getC(1)
			i -= 1
		if (self.consumeC(expTrailer)):
			raise CommError("CapSocket::readS: syntax error",
							"Read value= "+sval+", expectTrailer= '"+expTrailer+"'")
		return sval

	#---------------------------------------------------------
	# BitArray value read.
	def readBA(self, expTrailer):
		"""Return next BitArray value. With default timeout, since value should be in transit."""
		ba = BitArray(self.readI(0))
		sep = ','
		i = ba.size()
		if (i == 0): self.consumeC(expTrailer)
		while (i>0): 
			i -= 1
			if (i <=0): sep=expTrailer
			ba.arr.append(self.readI(sep))
		return ba

	#---------------------------------------------------------
	# Value conversion for dataReturn (getX)
	def readData(self, tag):
		"""Read return value based on tag type, single / array values."""
		if   (tag == "<RSI>"): return self.readI(0)
		elif (tag == "<RSL>"): return self.readLL(0)
		elif (tag == "<RSD>"): return self.readD(0)
		elif (tag == "<RSB>"): return self.readI(0)!=0
		elif (tag == "<RSO>"): return self.readI(0)&0xff
		elif (tag == "<RSS>"): return self.readS(0)
		elif (tag == "<RSV>"): return self.readBA(0)				

		numVals = self.readI(0)
		if (numVals > 0): self.consumeC(' ')
		arr = []
		sep = ','
		while (numVals > 0):
			err = 0
			numVals -= 1
			if (numVals <= 0): sep = 0
			if   (tag == "<RAI>"): arr.append(self.readI(sep))
			elif (tag == "<RAL>"): arr.append(self.readLL(sep))
			elif (tag == "<RAD>"): arr.append(self.readD(sep))
			elif (tag == "<RAB>"): arr.append(self.readI(sep)!=0)
			elif (tag == "<RAO>"): arr.append(self.readI(sep)&0xff)
			elif (tag == "<RAS>"):
				err  = self.consumeC('(')
				arr.append(self.readS(')'))
				err += self.consumeC(sep)
			elif (tag == "<RAV>"): 
				err  = self.consumeC('(')
				arr.append(self.readBA(')'))
				err += self.consumeC(sep)
			else:
				raise CommError("CapSocket::readData: unknown data type", "Read type= "+tag)

			if (err):
				raise CommError("CapSocket::readData: syntax error", "Read type= "+tag)

		return arr

	#---------------------------------------------------------
	# Value conversion for send
	def convertToken(self, token): # Assure empty token is converted to . for send on socket.
		"""Return string for transmission of token."""
		if (not isinstance(token, str)):
			raise CommError("CapSocket::convertToken: string value expected",
							"given "+str(type(token))+": "+str(token)[:40])
		if (len(token) == 0): return "."
		return token

	def convertI(self, val):
		"""Return string for transmission of integer value."""
		if (not isinstance(val, int) or (val > 0xffffffff) or (val < -0x80000000)):
			raise CommError("CapSocket::convertI: integer value expected",
							"given "+str(type(val))+": "+str(val)[:40])
		return str(val)

	def convertL(self, val):
		"""Return string for transmission of Long value."""
		if (not isinstance(val, int)):
			raise CommError("CapSocket::convertL: long value expected",
							"given "+str(type(val))+": "+str(val)[:40])
		return str(val)

	def convertD(self, val):
		"""Return string for transmission of double value."""
		if (not isinstance(val, float) and not isinstance(val, int)):
			raise CommError("CapSocket::convertD: float value expected",
							"given "+str(type(val))+": "+str(val)[:40])
		return str(float(val)) # use float() to assure value is an float type

	def convertS(self, val):
		"""Return string for transmission of string value(len <value>)"""
		if (not isinstance(val, str)):
			raise CommError("CapSocket::convertS: string value expected",
							"given "+str(type(val))+": "+str(val)[:40])
		return self.convertI(len(val))+' '+val

	def convertSa(self, val):
		"""Return string for transmission of array element string"""
		return '('+self.convertS(val)+')'

	def convertBA(self, ba):
		"""Return string for transmission of BitArray"""
		val = ""
		val += self.convertI(ba.numBits)
		sep = ' '
		for elem in ba.arr:
			val += sep
			val += self.convertI(elem)
		return val

	def convertBAa(self, val):
		"""Return string for transmission of BitArray array element"""
		return '('+self.convertBA(val)+')'

#----------------------------------------------------------
#default CapSocket used if CapArea called with a null socket & parent.
# Searches sys.args for -capserver=<hostName> value.
capSocketMap = {}							# Dictionary: sockAddr = CapSocket object.
forceSocket = 0
def getCapSocket(sockAddr):
	global forceSocket
	global capSocketMap
	if not isinstance(sockAddr, str): sockAddr = ""
	sock = capSocketMap.get(sockAddr)		# Check for socket 
	if not sock:
		if sockAddr:
			sock = CapSocket(sockAddr)
		else:
			host="" # Searches sys.argv for -capserver=<hostName> value.				
			port=procBasePortId
			for arg in sys.argv:
				if (re.match("-caphost=",arg)):
					host = arg[9:]
			for arg in sys.argv:
				if (re.match("-capport=",arg)):
					port = int(arg[9:])
			sock = CapSocket(host,port) 
			if port or host: forceSocket = sock

		capSocketMap[sockAddr] = sock	# Add to map for next usage.
	return sock							# Return socket.

capNavigator = 0
def getCapNavigator():
	global capNavigator
	if not capNavigator:
		cNav = CapArea("RootNavigator",0,getCapSocket(""))
		if procSessionId:  cNav.cacheI("SessionId",  procSessionId)
		if procBasePortId: cNav.cacheI("BasePortId", procBasePortId)
		cNav.cacheI("UserId", os.getuid())
		capNavigator = cNav
	return capNavigator

def resync(forceClear=0):
	""" validate and re-estabilsh primary cap connection, if possible."""
	global forceSocket
	global capSocketMap
	global capNavigator

	resynced = 0
	if forceClear:
		if capNavigator:
			resynced = capNavigator._socket.sockName
		forceSocket = 0
		capNavigator = 0
		capSocketMap = {}
	else:
		if capNavigator:
			if capNavigator._socket.isAlive():
				try:
					capNavigator.getI("UserId") # Simple request to trigger handshake.
				except:
					resynced = capNavigator._socket.sockName

		if forceSocket:
			if not forceSocket.isAlive():
				if not resynced:
					resynced = forceSocket.sockName
				forceSocket = 0

		if capNavigator:
			if not capNavigator._socket.isAlive():
				if not resynced:
					resynced = capNavigator._socket.sockName
				capNavigator = 0
					
		for saddr in capSocketMap:
			sock = capSocketMap[saddr]
			if sock:
				if not sock.isAlive():
					capSocketMap[saddr] = 0

		if not resynced:
			if not capNavigator:
				resynced = "NotAvailable"

	getCapNavigator().getI("UserId") # Simple request to trigger handshake.

	if resynced:
		print("Resynced CapPort, New:", capNavigator._socket.sockName, "was:", resynced)
		return 1 # indicate a resync event was performed.

	return 0

#----------------------------------------------------------	
class CapArea:
	"""
	CAP CapArea. (Common Access Port communication portal to an area of data.
	CapArea object provides the access methods for setX and getX of data from the area.
	Access is in the form of token/value access. set(token,value);  value=get(token).
	SetArea("areaName") allows traversal to the approritate section of data.
	The help("*") displays the currently known (registered) areas and available tokens.
	"""
	
	def __init__(self, areaName="", parent=0, sockInfo=0):
		"""
		Instantiate with a socket or create a default socket connection.
		If given a parent area this area has share capability with the parent.
		Creation results in a matching worker object being created on the server.
		"""

		self._socket = 0
		sock = sockInfo
		if (areaName):				# Check for legacy param swap
			if isinstance(areaName, CapSocket):
				sock     = areaName		# Legacy interface params.
				areaName = sockInfo
				sockInfo = sock
			elif not isinstance(areaName, str):
				if isinstance(sockInfo, str):
					sock     = areaName		# Legacy interface params.
					areaName = sockInfo
					sockInfo = sock

		elif isinstance(areaName, int):
			if isinstance(sockInfo, str):
				sock     = areaName		# Legacy interface params.
				areaName = sockInfo
				sockInfo = sock
			else:
				areaName = ""

		if (parent):					# Parent area socket overrides
			if not isinstance(parent, CapArea): parent = 0
			else: sock = parent._socket

		if not isinstance(sock, CapSocket):
			sock = getCapSocket(sockInfo)

		if areaName and not sockInfo and not parent and not forceSocket:
			capNav = getCapNavigator()
			remArea  = areaName
			recSock  = 0				# Recommended socket
			tryCount = 0				# Try 2 times.
			while not recSock and tryCount < 2: # While no recommended socket.
				tryCount += 1
				capNav.cacheS("RootArea", areaName)
				sid = capNav.requestS("FindServer")
				rid = capNav.requestS("RemainArea")
				svrAddr = capNav.retrieveS(sid)
				remArea = capNav.retrieveS(rid) # Always retrieve all requested data
				if svrAddr:
					try:
						recSock = getCapSocket(svrAddr)
					except CommError as msg:
						svrAddr = 0

				if not svrAddr and tryCount < 2: # Resync navigator, it provided a bad server.
					capNav.invoke("Resync")
				
			if recSock:
				sock     = recSock
				areaName = remArea

		self._socket       = sock
		self._workerId     = 0
		self._currPosition = ""
		self._recievedData = []
		self._recievedBase = 0
		self._reqCount     = 0
		self._sendStream   = ""
		closeTag = self._openStreamTag("NEW")
		if (isinstance(areaName, int)): areaName = ""
		self._sendStream += self._socket.convertToken(areaName)
		self._sendStream += ' '
		if (parent):
			self._sendStream += self._socket.convertI(parent._workerId)
		else:
			self._sendStream += '0'
		self._sendStream += closeTag
		self._performTransaction()
			
	def __del__(self):
		"""Destruction: inform server so worker is properly destroyed."""
		if not self._socket: return
		self._sendStream = "" # Flush any prior data.
		self._sendStream += "<TRA>"
		self._sendStream += self._socket.convertI(self._workerId)
		self._sendStream += "<DEL/>"
		self._sendStream += "</TRA>"

		#with self._socket.accessLock:
		#	self._socket.sendData(self._sendStream)
		lock = self._socket.accessLock
		lock.acquire()
		try:
			try:
				self._socket.sendData(self._sendStream)
			except:
				pass
		finally:
			lock.release()

		self._sendStream = "" # Data sent, set to empty stream.
	
	def _openStreamTag(self, opencode):
		"""Sending: Add tag to send buffer and add open transaction mark if needed."""
		if (len(self._sendStream) == 0): # if empty, start a new transaction.
			self._sendStream += "<TRA>"
			self._sendStream += self._socket.convertI(self._workerId)

		self._sendStream += '<'+opencode+'>'
		return '</'+opencode+'>'

	#------------------------------------------
	#------------------------------------------
	def _consumeTag(self, eTag, issueException):
		"""inLockRecieve: Consume expected tag, issue exception if not recieved."""
		while (1): # Process tags results until expected token found or exception.
			tag = self._socket.readTag(1)
			if (tag == "<EXC>"):
				self._socket.replayTag(tag) # replay exception tag at outer loop.
				return 0
			
			if ((issueException) and (len(self._socket.garbageText))):
				msg = "Unexpected text detected processing tag:"+eTag
				if (len(tag)): msg += ", recievedTag:"+tag
				msg += ", unexpected text:"+self._socket.garbageText
				raise CommError("Cap::_consumeTag() error", msg)

			if (tag == eTag): return 1

			# Socket going away, not good but needs to be handled.
			#  Issue exception to break-out, but remember this is only to properly cleanup.
			if (tag == "<BYE/>"):
				self._socket.shutdown()     # Trigger socket to go away so SIGPIPEs are not generated.
				self._socket.replayTag(tag) # Assure goodbye sticks as last tag processed.
				self._socket.incErrCount()  # Unexpected shutdown, treat as error.
				return 0

			if (len(tag)): self._socket.replayTag(tag)
			
			self._socket.incErrCount()
			if (issueException == 0): return 0

			msg = "Unexpected text detected processing tag:"+eTag
			if (len(tag)): msg += ", recievedTag:"+tag
			raise CommError("Cap::consumeTag() comm data error", msg)
	
	#------------------------------------------
	#------------------------------------------
	def _processResults(self):
		"""inLockRecieve: Process transaction results."""
		openTransaction = 0 # We triggered transaction and expect hand-shake.
		while (1): # Process results until closing token found or exception.
			tag = self._socket.readTag(1)
			#print(" Processing Tag:", tag, ", garbage= ", len(self._socket.garbageText), self._socket.garbageText)
			# Socket going away, mainloop will exit after we return, but first do cleanup.
			if (tag == "<BYE/>"):
				self._socket.shutdown()     # Trigger socket to go away so SIGPIPEs are not generated.
				self._socket.replayTag(tag) # Assure goodbye sticks as last tag processed.
				
				if (openTransaction == 0):
					return [] # Orderly shutdown occured, simply exit.
				
				self._socket.incErrCount() # Unexpected shutdown, treat as error.
				# Throw an exception so we cleanup properly.
				raise CommError("Cap::_processResults() unexpected socket shutdown detected", "")
			
			if (len(self._socket.garbageText)):
				msg = "Unexpected text detected "
				if (openTransaction): msg += " in active transaction"
				else: msg += " waiting for transaction"
				if (len(tag)): msg += ", recievedTag:"+tag
				msg += ", unexpected text:"+self._socket.garbageText
				raise CommError("Cap::_processResults() communication data error", msg)
			
			if (tag == "<TRA>"):
				if (openTransaction): # Already in an open transaction, issue exception and restart.
					self._socket.replayTag(tag) # Make tag stick to re-start after exception.
					self._socket.incErrCount()
					raise CommError("Cap::_processResults() unexpected transaction open",
									"Current worker["+str(self._workerId)+"]")
				newId = self._socket.readI(0)
				if (newId == 0):
					raise CommError("Cap::_processResults() null workerId recieved", "")
				
				if (self._workerId == 0):
					self._workerId = newId # Capture our worker Id.
				
				elif (self._workerId != newId):
					raise CommError("Cap::_processResults() workerId mismatch", 
									"WorkerId mismatch, workerId["+str(self._workerId)+
									"], transaction for worker["+str(newId)+"]")
				
				openTransaction = 1 # We are in an open transaction now.
				continue            # Continue to read next tag.
			
			if (tag == "<EXC>"): # An exception aborts an open transaction.
				return self._readException()
			
			if (openTransaction):
				if (tag == "</TRA>"): return [] # Done processing results.
				
				if (tag == "<ARN>"):
					self._currPosition = self._socket.readToken()
					self._consumeTag("</ARN>", 1)
					continue
				
				if ((len(tag) == 5) and (tag[1] == 'R')):
					id = self._socket.readI(' ')  # Process the returning results.
					expId = self._recievedBase + len(self._recievedData)
					if (id != expId):
						raise CommError("Cap::_processResults() resultId error", 
										"Expected id= "+str(expId)+", recieved id= "+str(id))
					self._recievedData.append((tag, self._socket.readData(tag)))
					self._consumeTag("</"+tag[1:], 1)
					continue

			if (len(tag) == 0):
				msg = "Socket.readtimeout= "+str(self._socket.readtimeout)+"sec."
				if (openTransaction):
					raise CommError("Cap::_processResults() timeout waiting for transaction completion", msg)
				raise CommError("Cap::_processResults() timeout waiting for handshake", msg)
			else:
				raise CommError("Cap::_processResults() unknown processing request",
								"Transaction command: "+tag)
			
	#------------------------------------------
	#------------------------------------------
	def _resyncConnection(self, msg):
		"""inLockError: resynconize connection."""
		# getting ready to throw an exception for the current action,
		self.clearRequests()  # Clear any unconsumed requests.

		self._sendStream = ""     # Clear all outstanding data without send.
		self._socket.clearInput() # Clear all input data also.

		if self._socket.isAlive():		# Only do resync if alive.
			self._sendStream += "<SYN/>"
			self._socket.sendData(self._sendStream) # Then send the resync command.
			self._sendStream = "" # Data sent, set to empty stream.
			self._socket.incSyncCount()
			
			sub = []					# Rebuild error message with the SYNC status appended.
			sub.extend(msg[1])
			msg = ( msg[0], sub )
			if (self._consumeTag("<SYN/>", 0)):
				sub.append("Connection resyncronized for CapWorker:Id["+str(self._workerId)+"]")
			else:
				sub.append("Error resyncing connection, Recieved tag:"+self._socket.lastTag+
						   ", expected Tag:<SYN/> from CapWorker:Id["+str(self._workerId)+"]")
		raise CommError("CAPArea::ResyncConnection", msg) from None
	
	#------------------------------------------
	#------------------------------------------
	def _readException(self):
		"""inLockError: Read exception data from worker."""
		wrkId = self._socket.readI(' ')
		excCode = self._socket.readI(0) # Exception type
		excName = "CapWorker::Unknown worker error"
		if   (excCode ==    3) : excName = "CapWorker::CommError"
		elif (excCode == 0x0f) : excName = "CapWorker::Aborted by request"
		elif (excCode == 0x10) : excName = "CapWorker::BaseException"
		elif (excCode == 0x11) : excName = "CapWorker::OutOfMemory"
		elif (excCode == 0x12) : excName = "CapWorker::HwError"
		elif (excCode == 0x13) : excName = "CapWorker::RuntimeError"
		elif (excCode == 0x14) : excName = "CapWorker::ValidateError"
		elif (excCode == 0x15) : excName = "CapWorker::AbortError"
		elif (excCode == 0x16) : excName = "CapWorker::DpsAlarm"
		elif (excCode == 0x17) : excName = "CapWorker::SysMAlarm"
		elif (excCode == 0x20) : excName = "CapWorker::Assertion"
		elif (excCode == 0x21) : excName = "CapWorker::NullPtr"
		elif (excCode == 0x22) : excName = "CapWorker::OutOfBounds"
		elif (excCode == 0x23) : excName = "CapWorker::ValueSyntax"
		elif (excCode == 0x24) : excName = "CapWorker::IllegalState"
		workerErr = ("Cap::"+excName, []) # Error message Tuple.
		msg = workerErr[1]
		while (self._socket.readTag(1) == "<EXD>"):
			uerr = self._socket.readI(' ') != 0
			val = self._socket.readS(' ')+":"   # Error Type field
			if (uerr): val = ""
			self._socket.readS(' ')	    # Skip summary text, included in detail
			val += self._socket.readS(' ') # detail text
			self._socket.readS(0)		# Skip where text.
			msg.append(val)

			if (self._consumeTag("</EXD>", 1) == 0):
				raise CommError("Cap::_readException() Exception syntax error", 
								"Expected tag:</EXD>, Recieved tag:"+self._socket.lastTag)

		if (self._socket.lastTag != "</EXC>"):
			raise CommError("Cap::_readException() Exception syntax error", 
							"Expected tag:</EXC>, Recieved tag:"+self._socket.lastTag())

		if (wrkId != self._workerId): # Add workerId mismatch to end of worker exception.
			msg.append(("Cap::_readException() Exception owner mismatch",
						"workerId["+str(self._workerId)+"], exception for worker["+str(wrkId)+"]"))
		return workerErr

	#------------------------------------------
	#------------------------------------------
	def _checkUnexpectedInput(self):
		"""inLockRecieve: check and flush unexpected data."""
		workerException = []
		try:
			while (self._socket.hasData(0)): # Process input until empty for new transaction.
				tag = self._socket.readTag(0)
				if ((len(tag) == 0) and (len(self._socket.garbageText) == 0)):
					continue # Must have simply been white-space.
				
				# Socket going away, mainloop will exit after we return, but first do cleanup.
				if (tag == "<BYE/>"):
					self._socket.shutdown()      # Trigger socket to go away so SIGPIPEs are not generated.
					self._socket.replayTag(tag)  # Assure goodbye sticks as last tag processed.
					return                  # Orderly shutdown occured, simply exit.
				
				if (tag == "<EXC>"):
					workerException = self._readException()
					break # An exception dumps the input so don't worry looking for more.
				
				msg = "Unexpected text detected inbetween transactions"
				if (len(tag)): msg += ", recievedTag:"+tag
				if (len(self._socket.garbageText)):
					msg += ", unexpected text:"+self._socket.garbageText
				raise CommError("Cap::_checkUnexpectedInput() communication error", msg)
		
		# Exceptions we catch are due to communication issues, treat as such.
		except CommError as msg:
			self._resyncConnection(msg)

		except Exception as msg:
			self._resyncConnection(("Cap::_checkUnexpectedInput() Unknown Ctype err detected: ", list(msg)))
		
		# Communication ok, pass thru worker errors.
		if (len(workerException)):
			self._resyncConnection(workerException)

	#------------------------------------------
	#------------------------------------------
	def _performTransaction(self):  # The main communication process.
		"""Transaction main: Lock socket, send data, recieve results."""
		if (len(self._sendStream) == 0):
			raise CommError("Cap::_performTransaction: illegal state", "no data available to send")

		# Close current transaction.
		self._sendStream += "</TRA>"

		# Ready for transaction, lock socket for transaction.
		#  Socket is shared by all CapArea's in the given process.
		#with self._socket.accessLock:
		lock = self._socket.accessLock
		lock.acquire()
		try:
			# We own the connection, verify no unexpected data is left over 
			#  from a prior transaction before we send anything.
			if (self._socket.hasData(0)):
				self._checkUnexpectedInput()
				
			self._socket.sendData(self._sendStream)
			self._sendStream = "" # Data sent, set to empty stream.

			# Resequence the left-over recieved data results.
			# Find first non-empty entries.
			numVals = len(self._recievedData)
			i = 0
			lastVal =0
			while (i < numVals):
				if (self._recievedData[i] != 0):
					break				# Found a non-empty entry.

				i += 1 # inc to next element.
				lastVal = i

			if (lastVal > 0):
				i = 0
				j = lastVal
				while (j < numVals):
					self._recievedData[i] = self._recievedData[j]
					i += 1
					j += 1
			
				self._recievedBase += lastVal

			while (lastVal > 0):
				self._recievedData.pop()
				lastVal -= 1
		
			# Make note of result position 
			firstResult = self._recievedBase + len(self._recievedData)

			# captureResults-----------------------------
			workerException = []
			try:
				workerException = self._processResults()
			
			# Exceptions we catch are due to communication issues, treat as such.
			except CommError as msg:
				self._resyncConnection(msg)
			
			except Exception as msg:
				self._resyncConnection(("Cap::performTransaction: Unknown Ctype err detected", list(msg)))
			
			# Communication ok, pass thru worker errors.
			if (len(workerException)):
				self._resyncConnection(workerException)
				
			#------------------------------------------
			# Communication & worker OK, verify we have expected results.
			#  If we don't this is some sort of communication / handshake error.
			if (self._recievedBase +len(self._recievedData) != self._reqCount):
				if not self._socket.isAlive():
					raise CommError("Cap::performTransaction: Socket shutdown detected", "transaction canceled")
				
				raise CommError("Cap::performTransaction: did not recieve all requested results", 
								"requested results ["+str(firstResult)+".."+str(self._reqCount-1)+
								"] recieved results to:"+str(self._recievedBase+len(self._recievedData)-1))
		finally:
			lock.release()

	#------------------------------------------
	#------------------------------------------
	def clearRequests(self):
		"""IDL: Cap.clearRequests() = clear any remaining un-consumed request data"""
		self._recievedBase = self._reqCount
		del self._recievedData[:] # Clear unused entries
	
	def _allocateRequestID(self):
		"""Sending: Get next request ID."""
		id = self._reqCount		
		self._reqCount += 1
		return id
	
	def _getResult(self, id, typeCode):
		"""Retrieve data from recieved data table, checking for proper ID and data type."""
		if (id >= self._reqCount):
			raise RuntimeError("Cap::_getResult result not requested", "Id= "+str(id))
		
		if (id < self._recievedBase):
			raise RuntimeError("Cap::_getResult result already consumed", "Id= "+str(id))
		
		if (id >= len(self._recievedData) + self._recievedBase):
			self._performTransaction() #Requested data not processed yet, perform transaction

		index = id - self._recievedBase
		dataTuple = self._recievedData[index]
		self._recievedData[index] = 0

		if (len(dataTuple) != 2):
			raise RuntimeError("Cap::_getResult result already taken.", "Id= "+str(id))

		if (dataTuple[0] != typeCode):
			raise RuntimeError("Cap::_getResult value type mis-match.",
							   "Requesting "+typeCode+", contains "+dataTuple[0])
		return dataTuple[1]
		
	#------------------------------------------
	#------------------------------------------
	def _assembleSingle(self, token, opencode, val):
		"""Send: Build single value set/validate/cache packet."""
		closeTag = self._openStreamTag(opencode)
		self._sendStream += self._socket.convertToken(token)
		self._sendStream += ' '
		self._sendStream += val
		self._sendStream += closeTag

	def _assembleSingleReq(self, token, opencode):
		"""Send: Build single value request packet."""
		id = self._allocateRequestID()
		self._assembleSingle(token, opencode, self._socket.convertI(id))
		return id

	def _assembleArray(self, token, opencode, offs, arr, cfunc):
		"""Send: Build array value set/validate/cache packet."""
		closeTag = self._openStreamTag(opencode)
		self._sendStream += self._socket.convertToken(token)
		self._sendStream += ' '
		self._sendStream += self._socket.convertI(offs)
		self._sendStream += ' '
		self._sendStream += self._socket.convertI(len(arr))
		sep = ' '
		if (type(arr) != type([]) and type(arr) != type(())):
			raise CommError("CapArea::assembleArray: list/tuple expected",
							"given "+str(type(arr))+": "+str(arr)[:40])
		for val in arr:
			self._sendStream += sep
			self._sendStream += cfunc(val)
			sep = ','
		self._sendStream += closeTag
	
	def _assembleArrReq(self, token, opencode, offs, len):
		"""Send: Build array value request packet."""
		id = self._allocateRequestID()
		closeTag = self._openStreamTag(opencode)
		self._sendStream += self._socket.convertToken(token)
		self._sendStream += ' '
		self._sendStream += self._socket.convertI(id)
		self._sendStream += ' '
		self._sendStream += self._socket.convertI(offs)
		self._sendStream += ' '
		self._sendStream += self._socket.convertI(len)
		self._sendStream += closeTag
		return id
	
	def socketReadTimeout(self, tout):
		"""Transaction: SetSocket read timeout."""
		pre = self._socket.readtimeout
		self._socket.readtimeout = tout
		return pre

	#------------------------------------------
	#def rootArea(self, token):
	#return 0

	def getWorkerId(self):
		"""IDL: Cap.getWorkedId() = get Id of our worker."""
		return self._workerId

	def newArea(self, token):
		"""IDL: Cap.newArea() = return an unrelated area"""
		obj = CapArea(self._currPosition, 0, self._socket)
		if (len(token) != 0):
			obj.setAreaName(token)
		return obj

	def getArea(self, token):
		"""IDL: Cap.getArea() = return related subarea of current area"""
		if (len(self._sendStream) > 0): self._performTransaction()			
		obj = CapArea(token, self)
		return obj

	def setArea(self, token, area):
		"""IDL: Cap.setArea() = relate area for given token."""
		if (self._workerId == area._workerId):
			raise CommError("Cap::setArea() given self as related area.", 
							"WorkerId["+str(self._workerId)+"]")
		
		closeTag = self._openStreamTag("ARS")
		self._sendStream += self._socket.convertToken(token)
		self._sendStream += ' '
		self._sendStream += self._socket.convertI(area._workerId)
		self._sendStream += closeTag
		self._performTransaction()
	
	def setAreaName(self, token):
		"""IDL: Cap.setAreaName() = traverse to given position in hierarchy"""
		closeTag = self._openStreamTag("ARN")
		self._sendStream += self._socket.convertToken(token)
		self._sendStream += closeTag
		self._performTransaction()
	
	def getAreaName(self):
		"""IDL: Cap.getAreaName() = get our current position in the hierarchy, for cache processing"""
		if (len(self._sendStream) > 0): self._performTransaction()
		return self._currPosition

	def help(self, token):
		"""IDL: Cap.help() = get a string of the areas help information. *=go deep."""
		return self._getResult(self._assembleSingleReq(token, "HLP"), "<RSS>")

	def invoke(self, token):
		"""IDL: Cap.invoke() = invoke the command action."""
		closeTag = self._openStreamTag("INV")
		self._sendStream += self._socket.convertToken(token)
		self._sendStream += closeTag
		self._performTransaction()
	
	#------------------------------------------
	#------------------------------------------	
	def setI(self, token, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleSingle(token, "SSI", self._socket.convertI(val))
		self._performTransaction()
	
	def setLL(self, token, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleSingle(token, "SSL", self._socket.convertL(val))
		self._performTransaction()
	
	def setD(self, token, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleSingle(token, "SSD", self._socket.convertD(val))
		self._performTransaction()
	
	def setB(self, token, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleSingle(token, "SSB", self._socket.convertI(val))
		self._performTransaction()
	
	def setO(self, token, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleSingle(token, "SSO", self._socket.convertI(val))
		self._performTransaction()
	
	def setS(self, token, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleSingle(token, "SSS", self._socket.convertS(val))
		self._performTransaction()
	
	def setBA(self, token, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleSingle(token, "SSV", self._socket.convertBA(val))
		self._performTransaction()
	
	#------------------------------------------
	def validateI(self, token, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleSingle(token, "VSI", self._socket.convertI(val))
		self._performTransaction()
	
	def validateLL(self, token, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleSingle(token, "VSL", self._socket.convertL(val))
		self._performTransaction()
	
	def validateD(self, token, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleSingle(token, "VSD", self._socket.convertD(val))
		self._performTransaction()
	
	def validateB(self, token, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleSingle(token, "VSB", self._socket.convertI(val))
		self._performTransaction()
	
	def validateO(self, token, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleSingle(token, "VSO", self._socket.convertI(val))
		self._performTransaction()
	
	def validateS(self, token, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleSingle(token, "VSS", self._socket.convertS(val))
		self._performTransaction()
	
	def validateBA(self, token, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleSingle(token, "VSV", self._socket.convertBA(val))
		self._performTransaction()
	
	#------------------------------------------
	def cacheI(self, token, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleSingle(token, "CSI", self._socket.convertI(val))
	
	def cacheLL(self, token, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleSingle(token, "CSL", self._socket.convertL(val))
	
	def cacheD(self, token, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleSingle(token, "CSD", self._socket.convertD(val))
	
	def cacheB(self, token, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleSingle(token, "CSB", self._socket.convertI(val))
	
	def cacheO(self, token, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleSingle(token, "CSO", self._socket.convertI(val))
	
	def cacheS(self, token, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleSingle(token, "CSS", self._socket.convertS(val))
	
	def cacheBA(self, token, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleSingle(token, "CSV", self._socket.convertBA(val))
	
	#------------------------------------------
	def requestI(self, token):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleSingleReq(token, "RSI")
	
	def requestLL(self, token):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleSingleReq(token, "RSL")
	
	def requestD(self, token):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleSingleReq(token, "RSD")
	
	def requestB(self, token):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleSingleReq(token, "RSB")
	
	def requestO(self, token):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleSingleReq(token, "RSO")
	
	def requestS(self, token):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleSingleReq(token, "RSS")
	
	def requestBA(self, token):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleSingleReq(token, "RSV")
	
	#------------------------------------------
	def retrieveI(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RSI>")
	
	def retrieveLL(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RSL>")
	
	def retrieveD(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RSD>")
	
	def retrieveB(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RSB>")
	
	def retrieveO(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RSO>")
	
	def retrieveS(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RSS>")
	
	def retrieveBA(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RSV>")
	
	#------------------------------------------
	def getI(self, token):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveI(self.requestI(token))
	
	def getLL(self, token):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveLL(self.requestLL(token))
	
	def getD(self, token):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveD(self.requestD(token))
	
	def getB(self, token):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveB(self.requestB(token))
	
	def getO(self, token):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveO(self.requestO(token))
	
	def getS(self, token):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveS(self.requestS(token))
	
	def getBA(self, token):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveBA(self.requestBA(token))
	
	#------------------------------------------
	#------------------------------------------	
	def setIarray(self, token, offs, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleArray(token, "SAI", offs, val, self._socket.convertI)
		self._performTransaction()
	
	def setLLarray(self, token, offs, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleArray(token, "SAL", offs, val, self._socket.convertL)
		self._performTransaction()
	
	def setDarray(self, token, offs, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleArray(token, "SAD", offs, val, self._socket.convertD)
		self._performTransaction()
	
	def setBarray(self, token, offs, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleArray(token, "SAB", offs, val, self._socket.convertI)
		self._performTransaction()
	
	def setOarray(self, token, offs, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleArray(token, "SAO", offs, val, self._socket.convertI)
		self._performTransaction()
	
	def setSarray(self, token, offs, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleArray(token, "SAS", offs, val, self._socket.convertSa)
		self._performTransaction()
	
	def setBAarray(self, token, offs, val):
		"""IDL: Cap.setX(): token = value, immediate transaction."""
		self._assembleArray(token, "SAV", offs, val, self._socket.convertBAa)
		self._performTransaction()
	
	#------------------------------------------
	def validateIarray(self, token, offs, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleArray(token, "VAI", offs, val, self._socket.convertI)
		self._performTransaction()
	
	def validateLLarray(self, token, offs, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleArray(token, "VAL", offs, val, self._socket.convertL)
		self._performTransaction()
	
	def validateDarray(self, token, offs, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleArray(token, "VAD", offs, val, self._socket.convertD)
		self._performTransaction()
	
	def validateBarray(self, token, offs, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleArray(token, "VAB", offs, val, self._socket.convertI)
		self._performTransaction()
	
	def validateOarray(self, token, offs, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleArray(token, "VAO", offs, val, self._socket.convertI)
		self._performTransaction()
	
	def validateSarray(self, token, offs, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleArray(token, "VAS", offs, val, self._socket.convertSa)
		self._performTransaction()
	
	def validateBAarray(self, token, offs, val):
		"""IDL: Cap.validateX(): check token = value, immediate transaction."""
		self._assembleArray(token, "VAV", offs, val, self._socket.convertBAa)
		self._performTransaction()
	
	#------------------------------------------	
	def cacheIarray(self, token, offs, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleArray(token, "CAI", offs, val, self._socket.convertI)
	
	def cacheLLarray(self, token, offs, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleArray(token, "CAL", offs, val, self._socket.convertL)
	
	def cacheDarray(self, token, offs, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleArray(token, "CAD", offs, val, self._socket.convertD)
	
	def cacheBarray(self, token, offs, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleArray(token, "CAB", offs, val, self._socket.convertI)
	
	def cacheOarray(self, token, offs, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleArray(token, "CAO", offs, val, self._socket.convertI)
	
	def cacheSarray(self, token, offs, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleArray(token, "CAS", offs, val, self._socket.convertSa)
	
	def cacheBAarray(self, token, offs, val):
		"""IDL: Cap.cacheX(): token = value, accumulate for next transaction."""
		self._assembleArray(token, "CAV", offs, val, self._socket.convertBAa)
	
	#------------------------------------------
	def requestIarray(self, token, offs, len):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleArrReq(token, "RAI", offs, len)
	
	def requestLLarray(self, token, offs, len):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleArrReq(token, "RAL", offs, len)
	
	def requestDarray(self, token, offs, len):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleArrReq(token, "RAD", offs, len)
	
	def requestBarray(self, token, offs, len):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleArrReq(token, "RAB", offs, len)
	
	def requestOarray(self, token, offs, len):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleArrReq(token, "RAO", offs, len)
	
	def requestSarray(self, token, offs, len):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleArrReq(token, "RAS", offs, len)
	
	def requestBAarray(self, token, offs, len):
		"""IDL: Cap.requestX(): accumulate token request for next transaction."""
		return self._assembleArrReq(token, "RAV", offs, len)
	
	#------------------------------------------
	def retrieveIarray(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RAI>")
	
	def retrieveLLarray(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RAL>")
	
	def retrieveDarray(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RAD>")
	
	def retrieveBarray(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RAB>")
	
	def retrieveOarray(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RAO>")
	
	def retrieveSarray(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RAS>")
	
	def retrieveBAarray(self, id):
		"""IDL: Cap.retrieveX(): get requested value, perform transaction if needed."""
		return self._getResult(id, "<RAV>")
	
	#------------------------------------------
	def getIarray(self, token, offs, len):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveIarray(self.requestIarray(token, offs, len))
	
	def getLLarray(self, token, offs, len):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveLLarray(self.requestLLarray(token, offs, len))
	
	def getDarray(self, token, offs, len):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveDarray(self.requestDarray(token, offs, len))
	
	def getBarray(self, token, offs, len):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveBarray(self.requestBarray(token, offs, len))
	
	def getOarray(self, token, offs, len):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveOarray(self.requestOarray(token, offs, len))
	
	def getSarray(self, token, offs, len):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveSarray(self.requestSarray(token, offs, len))
	
	def getBAarray(self, token, offs, len):
		"""IDL: Cap.getX(): get token value, immediate transaction."""
		return self.retrieveBAarray(self.requestBAarray(token, offs, len))
	
	#------------------------------------------	
