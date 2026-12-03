// Copyright © 2026 CCP ehf.

#pragma once

#include "Blue.h"

// The hooks the host installed with BlueSetHostHooks (blue.cpp), with struct_size set to Blue's
// own size and the members the host did not cover left null. Read-only outside blue.cpp.
extern BlueHostHooks g_blueHostHooks;
