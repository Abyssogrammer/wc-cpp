#ifndef WC_DETAILS_2026
#define WC_DETAILS_2026
#include "wc_exceptions.h"
#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>
#include <system_error>

class Details {
public:
  Details(std::string_view name) : m_name{name} {}
  std::string_view name() const { return m_name; }
  unsigned long bytes() const { return m_bytes; }

protected:
  std::string m_name{};
  unsigned long m_bytes{};
};

class FileDetails : public Details {
public:
  FileDetails(std::string_view path)
      : Details{path}, m_file{static_cast<std::string>(path)} {
    std::error_code ec;
    if (!std::filesystem::exists(path, ec)) {
      throw getNoSuchFileException(path);
    }
    if (std::filesystem::is_directory(path, ec)) {
      throw getIsDirException(path);
    }
    if (!m_file) {
      throw getFileAccessException(path);
    }
  }

public:
  std::ifstream m_file{};
};
#endif // !WC_DETAILS_2026
