#pragma once

// Minimal DLL symbol-visibility macro with no external dependencies.
// - dllexport when building the engine EXE (neither TASY_API_IMPORT defined)
// - dllimport when building the game plugin (TASY_API_IMPORT defined)
#ifndef TASY_MODULE_API
  #ifdef _WIN32
    #ifdef TASY_API_IMPORT
      #define TASY_MODULE_API __declspec(dllimport)
    #else
      #define TASY_MODULE_API __declspec(dllexport)
    #endif
  #else
    #define TASY_MODULE_API __attribute__((visibility("default")))
  #endif
#endif
