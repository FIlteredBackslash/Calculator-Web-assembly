#include "error.h"
#include <stdexcept>

/*
  Central error-reporting function definition.
*/
void error(const std::string& msg) {
    throw std::runtime_error(msg);
}
