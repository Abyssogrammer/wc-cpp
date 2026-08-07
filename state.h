#ifndef STATE_WC_2026
#define STATE_WC_2026

enum class State {
  DEFAULT = 0,
  ERR = 1,
  HELP = 2,
  BYTES = 4,
  CHARS = 8,
  WORDS = 16,
  LINES = 32,
  WIDTH = 64
};

State operator|(const State &a, const State &b);
State operator&(const State &a, const State &b);

State &operator|=(State &a, const State &b);
#endif // !STATE_WC_2026
