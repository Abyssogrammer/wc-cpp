#include "wc_details.h"

void updateDetails(Details &details, unsigned char *buffer,
                   unsigned long &lineWidth, std::streamsize size) {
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
        break;
      default:
        lineWidth++;
      }
    }
  }
}
