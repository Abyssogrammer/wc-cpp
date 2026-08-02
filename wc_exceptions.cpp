#include "wc_exceptions.h"
#include <string>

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

CantOpenFileException getFileAccessException(std::string_view path) {
  return CantOpenFileException{static_cast<std::string>(path) +
                               ": Couldn't open file"};
}
CantOpenFileException getNoSuchFileException(std::string_view path) {
  return CantOpenFileException{static_cast<std::string>(path) +
                               ": No such file or directory"};
}
CantOpenFileException getIsDirException(std::string_view path) {
  return CantOpenFileException{static_cast<std::string>(path) +
                               ": Is a directory"};
}
