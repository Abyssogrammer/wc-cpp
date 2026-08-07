#include "state.h"
#include "wc_details.h"
#include "wc_exceptions.h"
#include <cassert>
#include <cstring>
#include <iostream>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

void get_flag_state(State &state, std::string_view flag, bool &isFlag);
void print_help(std::string_view prog);
void reportDetails(const Details *details, State state);

int main(int argc, char *argv[]) {
  State state{};                                       // Default state
  bool isFlag{true};                                   // End of flags check
  std::vector<std::unique_ptr<Details>> detailsList{}; // List of files
  for (int i{1}; i < argc; ++i) {
    try {
      if (isFlag && std::strlen(argv[i]) > 1 && argv[i][0] == '-') { // Flags
        get_flag_state(state, argv[i], isFlag);
      } else {                                                // Files
        if (std::strlen(argv[i]) == 1 && argv[i][0] == '-') { // Stdin
          detailsList.emplace_back(std::make_unique<StdinDetails>(argv[i]));
        } else { // Files
          detailsList.emplace_back(std::make_unique<FileDetails>(argv[i]));
        }
      }
    } catch (const InvalidFlagException &ex) {
      std::cerr << argv[0] << ": " << ex.what() << "\n";
      std::cerr << "Try '" << argv[0] << " --help' for more information."
                << "\n";
      return 1;
    }
  }

  if ((state & State::HELP) == State::HELP) { // Print help
    print_help(argv[0]);
    return 0;
  }

  // No file specified
  if (detailsList.size() == 0) {
    StdinDetails details{""};
    details.getDetails();
    reportDetails(&details, state);
    return 0;
  }

  // File(s) specified
  for (auto &details : detailsList) {
    try {
      switch (details->state()) {
      case Details::NOTEXIST:
        throw getNoSuchFileException(details->name());
        break;
      case Details::ISDIR:
        throw getIsDirException(details->name());
        break;
      case Details::ERR:
        throw getFileAccessException(details->name());
        break;
      }
      details->getDetails(); // Process the file
      reportDetails(details.get(), state);
    } catch (const CantOpenFileException &excp) {
      std::cerr << argv[0] << ": " << excp.what() << "\n";
    }
  }
  return 0;
}

void get_flag_state(State &state, std::string_view flag, bool &isFlag) {
  if (flag.length() > 1 && flag[0] == '-') {
    if (flag == "--") { // End flags detection
      isFlag = false;
      return;
    }
    if (flag[1] == '-') { // Single word flags
      if (flag == "--help") {
        state |= State::HELP;
        return;
      }
      if (flag == "--lines") {
        state |= State::LINES;
        return;
      }
      if (flag == "--words") {
        state |= State::WORDS;
        return;
      }
      if (flag == "--bytes") {
        state |= State::BYTES;
        return;
      }
      if (flag == "--chars") {
        state |= State::CHARS;
        return;
      }
      if (flag == "--max-line-length") {
        state |= State::WIDTH;
        return;
      }
      throw getInvalidFlagException(flag);
    } else {
      for (char f : static_cast<std::string>(
               flag.begin() + 1)) { // Multiple single letter flag detection
        switch (f) {
        case 'h':
          state |= State::HELP;
          break;
        case 'c':
          state |= State::BYTES;
          break;
        case 'm':
          state |= State::CHARS;
          break;
        case 'l':
          state |= State::LINES;
          break;
        case 'L':
          state |= State::WIDTH;
          break;
        case 'w':
          state |= State::WORDS;
          break;
        default:
          throw getInvalidFlagException(f);
        }
      }
    }
  }
}

void print_help(std::string_view prog) {
  std::cout << "Usage: " << prog << " [OPTION]... [FILE]..." << "\n";
  std::cout << "  or:  " << prog << " [OPTION]... --files0-from=F" << "\n";
  std::cout << "Print newline, word, and byte counts for each FILE, and a "
               "total line if\n";
  std::cout << "more than one FILE is specified.  A word is a nonempty "
               "sequence of non white\n";
  std::cout << "space delimited by white space characters or by start or end "
               "of input.\n\n";
  std::cout << "With no FILE, or when FILE is -, read standard input.\n\n";
  std::cout << "The options below may be used to select which counts are "
               "printed, always in\n";
  std::cout << "the following order: newline, word, character, byte, maximum "
               "line length.\n";

  std::cout << "  -h, --help\n";
  std::cout << "         display this help and exit";
}

void reportDetails(const Details *details, State state) {
  if (state == State::DEFAULT) {
    state = State::LINES | State::WORDS | State::BYTES;
  }
  if (static_cast<int>(state & State::LINES)) {
    std::cout << details->lines() << " ";
  }
  if (static_cast<int>(state & State::WORDS)) {
    std::cout << details->words() << " ";
  }
  if (static_cast<int>(state & State::CHARS)) {
    std::cout << details->chars() << " ";
  }
  if (static_cast<int>(state & State::BYTES)) {
    std::cout << details->bytes() << " ";
  }
  if (static_cast<int>(state & State::WIDTH)) {
    std::cout << details->width() << " ";
  }
  std::cout << details->name() << "\n";
}
