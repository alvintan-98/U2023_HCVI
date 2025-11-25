
WaveConnectServerps.dll: dlldata.obj WaveConnectServer_p.obj WaveConnectServer_i.obj
	link /dll /out:WaveConnectServerps.dll /def:WaveConnectServerps.def /entry:DllMain dlldata.obj WaveConnectServer_p.obj WaveConnectServer_i.obj \
		kernel32.lib rpcndr.lib rpcns4.lib rpcrt4.lib oleaut32.lib uuid.lib \

.c.obj:
	cl /c /Ox /DWIN32 /D_WIN32_WINNT=0x0400 /DREGISTER_PROXY_DLL \
		$<

clean:
	@del WaveConnectServerps.dll
	@del WaveConnectServerps.lib
	@del WaveConnectServerps.exp
	@del dlldata.obj
	@del WaveConnectServer_p.obj
	@del WaveConnectServer_i.obj
