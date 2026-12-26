#pragma once
#include <cstdio>
#include <cstdlib>

// ASSERT(cond) or ASSERT(cond, "message"): if cond is false, print the failed
// condition, its location and the message, then abort.
// The message must be a string literal.
// Compiling with -DNDEBUG disables it, and cond is not evaluated.
#ifdef NDEBUG
#define ASSERT(cond, ...) ((void)sizeof(!(cond)))
#else
#define ASSERT(cond, ...)                                                   \
    do {                                                                    \
        if (!(cond)) {                                                      \
            std::fprintf(stderr, "%s:%d: %s: ASSERT failed: %s%s%s\n",      \
                         __FILE__, __LINE__, __func__, #cond,               \
                         sizeof("" __VA_ARGS__) > 1 ? ": " : "",            \
                         "" __VA_ARGS__);                                   \
            std::abort();                                                   \
        }                                                                   \
    } while (0)
#endif

// PANIC() or PANIC("format", args...): print the location and a printf-style
// message, then abort. For code that should never be reached or can't continue.
// The format must be a string literal. Unlike ASSERT, -DNDEBUG does not disable it.
#define PANIC(...)                                                          \
    do {                                                                    \
        std::fprintf(stderr, "%s:%d: %s: PANIC:",                           \
                     __FILE__, __LINE__, __func__);                         \
        std::fprintf(stderr, " " __VA_ARGS__);                              \
        std::fputc('\n', stderr);                                           \
        std::abort();                                                       \
    } while (0)
