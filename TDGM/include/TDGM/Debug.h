#pragma once

namespace tdgm::debug
{
  inline bool isDebugEnabled = true; // Disables / enables this code. NOT related to build modes
  inline bool showAssertDialog = true;

  void Assert(const char *condition, const char *message, const char *file, int line);
}

// Reports the condition, file and line, then aborts if the condition is false
#define TDGM_ASSERT(condition, message)                             \
  do                                                                \
  {                                                                 \
    if (tdgm::debug::isDebugEnabled && !(condition))                \
    {                                                               \
      tdgm::debug::Assert(#condition, message, __FILE__, __LINE__); \
    }                                                               \
  } while (false)
