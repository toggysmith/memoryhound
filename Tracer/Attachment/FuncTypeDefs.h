#ifndef FUNCTYPEDEFS_H
#define FUNCTYPEDEFS_H

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <dlfcn.h>

using MallocFunc           = void* (*)(size_t);
using CallocFunc           = void* (*)(size_t, size_t);
using ReallocFunc          = void* (*)(void*, size_t);
using FreeFunc             = void  (*)(void*);
using FreeSizedFunc        = void  (*)(void*, size_t);
using FreeAlignedSizedFunc = void  (*)(void*, size_t, size_t);
using AlignedAllocFunc     = void  (*)(size_t, size_t);
using MmapFunc             = void* (*)(void*, size_t, int, int, int, off_t);
using MunmapFunc           = int   (*)(void*, size_t);
using BrkFunc              = int   (*)(void*);
using SbrkFunc             = void* (*)(intptr_t);
using DlopenFunc           = void* (*)(char const*, int);
using DlmopenFunc          = void* (*)(Lmid_t, char const*, int);
using ExeclFunc            = int   (*)(char const*, char const*, ...);
using ExeclpFunc           = int   (*)(char const*, char const*, ...);
using ExecleFunc           = int   (*)(char const*, char const*, ...);
using ExecvFunc            = int   (*)(char const*, char const**);
using ExecvpFunc           = int   (*)(char const*, char const**);
using ExecvpeFunc          = int   (*)(char const*, char const**, char const**);
using ExecveFunc           = int   (*)(char const*, char const**, char const**);

#endif // FUNCTYPEDEFS_H