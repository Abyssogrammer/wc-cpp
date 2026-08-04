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
  enum State { OK, ISDIR, NOTEXIST, ERR };
  constexpr static int m_bufferSize{4096};
  Details(std::string_view name) : m_name{name}, m_state{OK} {}
  virtual ~Details() = default;
  std::string_view name() const { return m_name; }
  unsigned long bytes() const { return m_bytes; }
  unsigned long chars() const { return m_chars; }
  unsigned long lines() const { return m_lines; }
  unsigned long width() const { return m_width; }
  unsigned long words() const { return m_words; }
  int state() const { return m_state; }
  virtual void getDetails() = 0;
  friend void updateDetails(Details &details, std::streamsize size,
                            unsigned char *buffer, unsigned long &lineWidth,
                            bool &isWord);

protected:
  std::string m_name{};
  unsigned long m_bytes{};
  unsigned long m_chars{};
  unsigned long m_lines{};
  unsigned long m_width{};
  unsigned long m_words{};
  State m_state{OK};
};

void updateDetails(Details &details, std::streamsize size,
                   unsigned char *buffer, unsigned long &lineWidth,
                   bool &isWord);

// Details for file streams

class FileDetails : public Details {
public:
  FileDetails(std::string_view path)
      : Details{path}, m_file{static_cast<std::string>(path)} {
    std::error_code ec;
    if (!std::filesystem::exists(path, ec)) {
      m_state = NOTEXIST;
      return;
    }
    if (std::filesystem::is_directory(path, ec)) {
      m_state = ISDIR;
      return;
    }
    if (!m_file) {
      m_state = ERR;
      return;
    }
  }

  void getDetails() override;

private:
  std::ifstream m_file{};
};

void inline FileDetails::getDetails() {
  unsigned char buffer[m_bufferSize];
  unsigned long lineWidth{};
  bool isWord{false};
  while (m_file.read(reinterpret_cast<char *>(buffer), m_bufferSize)) {
    updateDetails(*this, m_file.gcount(), buffer, lineWidth, isWord);
  }
  // Residual bytes
  updateDetails(*this, m_file.gcount(), buffer, lineWidth, isWord);
  if (isWord) { // Last word in the buffer
    m_words++;
  }
}

// Details for stdin streams

class StdinDetails : public Details {
public:
  StdinDetails(std::string_view path) : Details{path} {}

  void getDetails() override;
};

void inline StdinDetails::getDetails() {
  unsigned char buffer[m_bufferSize];
  unsigned long lineWidth{};
  bool isWord{false};
  while (std::cin.read(reinterpret_cast<char *>(buffer), m_bufferSize)) {
    updateDetails(*this, std::cin.gcount(), buffer, lineWidth, isWord);
  }
  // Residual bytes
  updateDetails(*this, std::cin.gcount(), buffer, lineWidth, isWord);
  if (isWord) { // Last word in the buffer
    m_words++;
  }
}

#endif // !WC_DETAILS_2026
