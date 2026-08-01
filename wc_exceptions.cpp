#include "wc_exceptions.h"

InvalidFlagException getInvalidFlagException(std::string_view flag) {
  using namespace std::string_literals;
  std::string flag_name{};
  flag_name = "'"s + flag.data() + "'"s;
  return InvalidFlagException("invalid option " + flag_name);
}

InvalidFlagException getInvalidFlagException(const char &flag) {
  using namespace std::string_literals;
  std::string flag_name{};
  flag_name = "-- '"s + flag + "'"s;
  return InvalidFlagException("invalid option " + flag_name);
}
