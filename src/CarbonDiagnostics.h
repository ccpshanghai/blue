// Copyright © 2026 CCP ehf.
#pragma once

// Diagnostics for the mobile prototypes (prototype-content-update): counts and timed events that
// the engine has no other way to report, kept in memory and read from Python in one go
// (blue.DiagSnapshot) after a load or a test. Compiled only with CARBON_DIAGNOSTICS; without it
// the calls below are empty inlines and nothing of this is in the library.
//
// Times are seconds on std::chrono::steady_clock. blue.DiagNow returns the same clock, so Python
// can relate them to its own.

#include <cstdint>

namespace CarbonDiagnostics
{
#if CARBON_DIAGNOSTICS
void Count( const char* name );
void Event( const char* kind, const wchar_t* path, double start, double end );
double Now();
#else
inline void Count( const char* ) {}
inline void Event( const char*, const wchar_t*, double, double ) {}
inline double Now() { return 0.0; }
#endif
}
