#include "state.h"

State operator|(const State &a, const State &b) {
  return static_cast<State>(static_cast<int>(a) | static_cast<int>(b));
}

State operator&(const State &a, const State &b) {
  return static_cast<State>(static_cast<int>(a) & static_cast<int>(b));
}

State &operator|=(State &a, const State &b) { return a = a | b; }
