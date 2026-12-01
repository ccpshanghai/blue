// Copyright © 2026 CCP ehf.
#include "StdAfx.h"
#include "CarbonDiagnostics.h"

#if CARBON_DIAGNOSTICS

#include <chrono>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace
{
struct EventRecord
{
	std::string kind;
	std::wstring path;
	double start;
	double end;
};

// Background loading threads record too, so everything goes through one lock. The events are
// capped so a long run cannot grow without bound; what was dropped is counted.
const size_t kMaxEvents = 200000;
std::mutex s_lock;
std::map<std::string, int64_t> s_counts;
std::vector<EventRecord> s_events;
}

namespace CarbonDiagnostics
{
void Count( const char* name )
{
	std::lock_guard<std::mutex> hold( s_lock );
	++s_counts[name];
}

void Event( const char* kind, const wchar_t* path, double start, double end )
{
	std::lock_guard<std::mutex> hold( s_lock );
	if( s_events.size() >= kMaxEvents )
	{
		++s_counts["events_dropped"];
		return;
	}
	s_events.push_back( EventRecord{ kind, path ? path : L"", start, end } );
}

double Now()
{
	using namespace std::chrono;
	return duration<double>( steady_clock::now().time_since_epoch() ).count();
}
}

#if BLUE_WITH_PYTHON
// blue.DiagSnapshot(clear=True) -> {'now': float, 'counts': {name: int}, 'events': [(kind, path,
// start, end), ...]}. With clear, the events and counts are emptied after they are read.
static PyObject* PyDiagSnapshot( PyObject* self, PyObject* args )
{
	int clear = 1;
	if( !PyArg_ParseTuple( args, "|p", &clear ) )
	{
		return nullptr;
	}
	std::map<std::string, int64_t> counts;
	std::vector<EventRecord> events;
	{
		std::lock_guard<std::mutex> hold( s_lock );
		counts = s_counts;
		events = s_events;
		if( clear )
		{
			s_counts.clear();
			s_events.clear();
		}
	}
	PyObject* result = PyDict_New();
	PyObject* now = PyFloat_FromDouble( CarbonDiagnostics::Now() );
	PyDict_SetItemString( result, "now", now );
	Py_DECREF( now );
	PyObject* pyCounts = PyDict_New();
	for( const auto& c : counts )
	{
		PyObject* v = PyLong_FromLongLong( c.second );
		PyDict_SetItemString( pyCounts, c.first.c_str(), v );
		Py_DECREF( v );
	}
	PyDict_SetItemString( result, "counts", pyCounts );
	Py_DECREF( pyCounts );
	PyObject* pyEvents = PyList_New( (Py_ssize_t)events.size() );
	for( size_t i = 0; i < events.size(); ++i )
	{
		const EventRecord& e = events[i];
		PyObject* path = PyUnicode_FromWideChar( e.path.c_str(), (Py_ssize_t)e.path.size() );
		PyObject* t = Py_BuildValue( "(sOdd)", e.kind.c_str(), path, e.start, e.end );
		Py_DECREF( path );
		PyList_SET_ITEM( pyEvents, (Py_ssize_t)i, t );
	}
	PyDict_SetItemString( result, "events", pyEvents );
	Py_DECREF( pyEvents );
	return result;
}

MAP_FUNCTION(
	"DiagSnapshot",
	PyDiagSnapshot,
	"Diagnostics build only (CARBON_DIAGNOSTICS): the counts and timed events since the last\n"
	"snapshot, and the clock they use. Clears them unless clear=False.\n"
	":rtype: dict" );

static PyObject* PyDiagNow( PyObject* self, PyObject* args )
{
	return PyFloat_FromDouble( CarbonDiagnostics::Now() );
}

MAP_FUNCTION(
	"DiagNow",
	PyDiagNow,
	"Diagnostics build only: seconds on the clock DiagSnapshot's events use.\n"
	":rtype: float" );
#endif // BLUE_WITH_PYTHON

#endif // CARBON_DIAGNOSTICS
