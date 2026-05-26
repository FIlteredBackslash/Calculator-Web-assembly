#pragma once

#include <string>

/*
  Central error-reporting function.

  Throws std::runtime_error with the provided message.
*/
void error(const std::string& msg);
