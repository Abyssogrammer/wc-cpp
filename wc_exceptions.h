#ifndef EXCEPTIONS_WC_2026
#define EXCEPTIONS_WC_2026
#include <exception>
#include <string>
#include <string_view>

class InvalidFlagException : private std::exception {
public:
  InvalidFlagException(std::string_view msg) : m_err{msg} {}
  const char *what() const noexcept override { return m_err.c_str(); }

private:
  std::string m_err{};
};

class CantOpenFileException : private std::exception {
public:
  CantOpenFileException(std::string_view msg) : m_err{msg} {}
  const char *what() const noexcept override { return m_err.c_str(); }

private:
  std::string m_err{};
};

InvalidFlagException getInvalidFlagException(std::string_view flag);
InvalidFlagException getInvalidFlagException(const char &flag);
CantOpenFileException getFileAccessException(std::string_view path);
CantOpenFileException getNoSuchFileException(std::string_view path);
CantOpenFileException getIsDirException(std::string_view path);
#endif // !EXCEPTIONS_WC_2026
