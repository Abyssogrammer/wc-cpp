#ifndef WC_DETAILS_2026
#define WC_DETAILS_2026
#include "wc_exceptions.h"
#include <cstddef>
#include <filesystem>
#include <fstream>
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

protected:
  std::string m_name{};
  unsigned long m_bytes{};
  unsigned long m_chars{};
  unsigned long m_lines{};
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

  void getDetails() { // TODO: add character counting
    unsigned char buffer[m_bufferSize];
    while (m_file.read(reinterpret_cast<char *>(buffer), m_bufferSize)) {
      m_bytes += static_cast<unsigned long>(m_file.gcount());
      for (int i{0}; i < m_file.gcount(); ++i) {
        if ((buffer[i] & 0xC0) != 0x80) {
          ++m_chars;
          switch (buffer[i]) {
          case '\n':
            m_lines++;
          }
        }
      }
    }
    // Residual bytes
    m_bytes += static_cast<unsigned long>(m_file.gcount());
    for (int i{0}; i < m_file.gcount(); ++i) {
      if ((buffer[i] & 0xC0) != 0x80) {
        ++m_chars;
        switch (buffer[i]) {
        case '\n':
          m_lines++;
        }
      }
    }
  }

private:
  std::ifstream m_file{};
};

class StdinDetails : public Details {
public:
  StdinDetails(std::string_view path) : Details{path} {}

  void getDetails() {
    char buffer[m_bufferSize];
    while (std::cin.read(buffer, m_bufferSize)) {
      m_bytes += static_cast<unsigned long>(std::cin.gcount());
      for (int i{0}; i < std::cin.gcount(); ++i) {
        if ((buffer[i] & 0xC0) != 0x80) {
          switch (buffer[i]) {
          case '\n':
            m_lines++;
          }
          ++m_chars;
        }
      }
    }
    // Residual bytes
    m_bytes += static_cast<unsigned long>(std::cin.gcount());
    for (int i{0}; i < std::cin.gcount(); ++i) {
      if ((buffer[i] & 0xC0) != 0x80) {
        switch (buffer[i]) {
        case '\n':
          m_lines++;
        }
        ++m_chars;
      }
    }
  }
};
#endif // !WC_DETAILS_2026
