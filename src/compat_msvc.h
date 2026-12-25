#pragma once
// Compatibility shims for old code on modern MinGW-w64 (ucrt64).

// --- uint / ushort / ulong: убраны из <sys/types.h> в новых MinGW ---
#ifndef _UINT_DEFINED
#define _UINT_DEFINED
typedef unsigned int uint;
typedef unsigned short ushort;
typedef unsigned long  ulong;

typedef unsigned char uchar;
#endif

// --- min / max: были макросами в <windef.h>, теперь выпилены ---
#ifndef min
#define min(a,b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef max
#define max(a,b) (((a) > (b)) ? (a) : (b))
#endif