#ifndef EXCEPTIONS_WC_2026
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

InvalidFlagException getInvalidFlagException(std::string_view flag);
InvalidFlagException getInvalidFlagException(const char &flag);
#endif // !EXCEPTIONS_WC_2026
