#ifndef WC_DETAILS_2026
#define WC_DETAILS_2026
#include "wc_exceptions.h"
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <ios>
#include <iostream>
#include <string>
#include <string_view>
#include <system_error>

class Details {
public:
  constexpr static int m_bufferSize{4096};
  Details(std::string_view name) : m_name{name} {}
  std::string_view name() const { return m_name; }
  unsigned long bytes() const { return m_bytes; }
  unsigned long chars() const { return m_chars; }
  unsigned long lines() const { return m_lines; }
  unsigned long width() const { return m_width; }
  friend void updateDetails(Details &details, unsigned char *buffer,
                            unsigned long &lineWidth, std::streamsize size);

protected:
  std::string m_name{};
  unsigned long m_bytes{};
  unsigned long m_chars{};
  unsigned long m_lines{};
  unsigned long m_width{};
};

void updateDetails(Details &details, unsigned char *buffer,
                   unsigned long &lineWidth, std::streamsize size);

// Details for file streams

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

  void getDetails();

private:
  std::ifstream m_file{};
};

void inline FileDetails::getDetails() {
  unsigned char buffer[m_bufferSize];
  unsigned long lineWidth{};
  while (m_file.read(reinterpret_cast<char *>(buffer), m_bufferSize)) {
    updateDetails(*this, buffer, lineWidth, m_file.gcount());
  }
  // Residual bytes
  updateDetails(*this, buffer, lineWidth, m_file.gcount());
}

// Details for stdin streams

class StdinDetails : public Details {
public:
  StdinDetails(std::string_view path) : Details{path} {}

  void getDetails();
};

void inline StdinDetails::getDetails() {
  unsigned char buffer[m_bufferSize];
  unsigned long lineWidth{};
  while (std::cin.read(reinterpret_cast<char *>(buffer), m_bufferSize)) {
    updateDetails(*this, buffer, lineWidth, std::cin.gcount());
  }
  // Residual bytes
  updateDetails(*this, buffer, lineWidth, std::cin.gcount());
}

#endif // !WC_DETAILS_2026
