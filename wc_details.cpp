#include "wc_details.h"
#include <iostream>

void updateDetails(Details &details, std::streamsize size,
                   unsigned char *buffer, unsigned long &lineWidth,
                   bool &isWord) {
  details.m_bytes += static_cast<unsigned long>(size);
  for (int i{0}; i < size; ++i) {
    if ((buffer[i] & 0xC0) != 0x80) {
      details.m_chars++;
      switch (buffer[i]) {
      case '\n':
        if (lineWidth > details.m_width) {
          details.m_width = lineWidth;
        }
        lineWidth = 0;
        details.m_lines++;
        if (isWord) {
          details.m_words++;
          isWord = false;
        }
        break;
      case '\t':
      case ' ':
        if (isWord) {
          details.m_words++;
          isWord = false;
        }
        lineWidth++;
        break;
      default:
        lineWidth++;
        isWord = true;
      }
    }
  }
}
