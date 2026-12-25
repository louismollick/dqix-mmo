// Force-included in every file: what the original compiler had and clang lacks.
#pragma once
#define __declspec(specifier)
#define __builtin__clear(destination, size) __builtin_memset(destination, 0, size)
