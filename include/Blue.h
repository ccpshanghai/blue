// Copyright © 2000 CCP ehf.

/*
	*************************************************************************

	Blue.h

	Project:   Blue

	Description:

		Inclusion of all blue's main header files

	*************************************************************************
*/

#ifndef _BLUE_H_
#define _BLUE_H_

#include <CcpMemory.h>
#include <CcpLog.h>
#include <ICrashReporter.h>

#ifndef __cplusplus
	#error Blue requires C++ compilation (use a .cpp suffix)
#endif

#include <cstdint>

// What an embedding host can do for Blue on paths Blue cannot finish well on its own. Every
// member may be null, and a null member leaves Blue doing what it did before. struct_size
// first, so the table can grow: Blue reads only the members the host's struct_size covers.
struct BlueHostHooks
{
	uint32_t struct_size;

	// Hand everything the process has written to stdout and stderr so far to the platform log
	// before returning, waiting at most timeoutMs; flushPartialLine also hands on a last line
	// without its newline. Blue calls it on the fatal path (_Py_FatalErrorFunc), right before
	// abort(), where a host that pipes stderr into a log would otherwise lose the tail -- the
	// Python stacks -- with the process. Returns whether the pipe was emptied.
	bool ( *drain_diagnostics )( unsigned timeoutMs, bool flushPartialLine );

	// A Python exception nothing handled, after Blue has logged it ("Unhandled Python exception").
	// context is where Blue caught it (for example "PumpPython::Scheduler" for one that escaped
	// a tasklet), formatted the exception and its traceback as Blue formats them. Called on the
	// thread that ran the Python, with the GIL held; must not call back into Python.
	void ( *unhandled_exception )( const char* context, const char* formatted );
};

extern "C"
{
	// Install the host's hooks; copied, so the table need not outlive the call. Call it before
	// BlueModuleStartup. Null clears them.
	BLUEIMPORT void BlueSetHostHooks( const BlueHostHooks* hooks );
	BLUEIMPORT void BlueModuleStartup();
	BLUEIMPORT void BlueInitializeSocketLogger();
	BLUEIMPORT void BlueShutdownSocketLogger();
	BLUEIMPORT void BlueShowError();
	BLUEIMPORT void BlueSetCrashReporter( ICrashReporter* crashReporter );
	BLUEIMPORT void BlueLogFuncChannel( CcpLogChannel_t& logObject, CCP::LogType type, unsigned long userData, const char* format, va_list args );
	BLUEIMPORT void BlueGetInitTab( std::vector<_inittab>& inittab );
	BLUEIMPORT bool BlueConstructPathListFromManifest( std::vector<std::wstring>& pathlist, bool verifyManifest );
	BLUEIMPORT void BlueResolvePathForWritingW( const std::wstring& path, std::wstring& resolved );
	BLUEIMPORT void BlueSetStartupArgs( const std::vector<std::wstring>& args );
	BLUEIMPORT bool BlueHasStartupArg( const std::wstring& name );
	BLUEIMPORT bool BlueRunStackless();
	BLUEIMPORT void BlueTerminate( int );
	BLUEIMPORT bool BlueIsPackaged();
	BLUEIMPORT bool BlueSetSearchPaths( const std::vector<std::wstring>& searchPaths );
}

#if CCP_MEMORY_REPLACE_OPERATOR_NEW
// Regular new and delete operators for use with blue.  Use CCP_NEW instad of new
// to get full debug info in debug builds.

// For Windows overriden new/delete have to be defined per-module so their definitions are
// here. For linux-based systems, new/delete have to be in a single module, so they appear
// in ExeFile.

#if _WIN32

#pragma warning( push )
#pragma warning( disable : 4595 )

inline void* operator new( size_t size )
{
    extern const char* g_moduleName;
    return CCP_MALLOC( g_moduleName, size );
}
inline void* operator new[]( size_t size )
{
    extern const char* g_moduleName;
    return CCP_MALLOC( g_moduleName, size );
}
inline void operator delete( void *p ) noexcept
{
    CCP_FREE( p );
}
inline void operator delete[]( void *p ) noexcept
{
    CCP_FREE( p );
}

#pragma warning( pop )

#endif

#endif

#endif
