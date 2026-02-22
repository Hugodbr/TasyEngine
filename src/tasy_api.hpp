#ifndef TASY_API_HPP
#define TASY_API_HPP

#ifndef TASY_API

#if _WIN32
#ifdef TASY_API_EXPORT
#undef TASY_API_IMPORT
#define TASY_API_IMPORT (!TASY_API_EXPORT)
#elif defined(TASY_API_IMPORT)
#undef TASY_API_EXPORT
#define TASY_API_EXPORT (!TASY_API_IMPORT)
#else
#define TASY_API_EXPORT_DEFAULT true
#define TASY_API_EXPORT TASY_API_EXPORT_DEFAULT
#define TASY_API_IMPORT (!TASY_API_EXPORT)
#endif

static_assert(TASY_API_EXPORT || TASY_API_IMPORT, "Either TASY_API_EXPORT or TASY_API_IMPORT must be true");
static_assert(TASY_API_EXPORT != TASY_API_IMPORT, "TASY_API_EXPORT and TASY_API_IMPORT cannot both be true or both be false");

#if TASY_API_EXPORT
#define TASY_API __declspec(dllexport)
#elif TASY_API_IMPORT
#define TASY_API __declspec(dllimport)
#else
static_assert(false, "Either TASY_API_EXPORT or TASY_API_IMPORT must be true");
#endif

#else
#define TASY_API __attribute__((visibility("default")))
#endif

#endif

#endif