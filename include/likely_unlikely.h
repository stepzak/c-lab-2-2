#ifndef LIKELY_UNLIKELY_H
#define LIKELY_UNLIKELY_H

#if defined(__GNUC__) && __GNUC__ >= 3
#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)
#else
#define likely(x)   (!!(x))
#define unlikely(x) (!!(x))
#endif

#endif //LIKELY_UNLIKELY_H
