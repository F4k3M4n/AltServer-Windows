#define BUILD_REGEX_DLL
#include "include/regex.h"
#include <regex>
#include <cstring>
struct Holder { std::regex re; };
int regcomp(regex_t* preg, const char* pattern, int cflags) {
  try {
    auto f = (cflags & REG_EXTENDED) ? std::regex::ECMAScript : std::regex::basic;
    if (cflags & REG_ICASE) f |= std::regex::icase;
    Holder* h = new Holder{std::regex(pattern, f)};
    std::memset(preg, 0, sizeof(*preg));
    preg->buffer = (unsigned char*)h;
    preg->re_nsub = h->re.mark_count();
    return 0;
  } catch (...) { return REG_BADPAT; }
}
int regexec(const regex_t* preg, const char* str, size_t nmatch, regmatch_t pmatch[], int eflags) {
  Holder* h = (Holder*)preg->buffer;
  if (!h) return REG_NOMATCH;
  auto fl = std::regex_constants::match_default;
  if (eflags & REG_NOTBOL) fl |= std::regex_constants::match_not_bol;
  if (eflags & REG_NOTEOL) fl |= std::regex_constants::match_not_eol;
  std::cmatch m;
  try {
    if (!std::regex_search(str, m, h->re, fl)) return REG_NOMATCH;
  } catch (...) { return REG_NOMATCH; }
  for (size_t i = 0; i < nmatch; i++) {
    if (i < m.size() && m[i].matched) {
      pmatch[i].rm_so = (regoff_t)m.position(i);
      pmatch[i].rm_eo = (regoff_t)(m.position(i) + m.length(i));
    } else { pmatch[i].rm_so = -1; pmatch[i].rm_eo = -1; }
  }
  return 0;
}
size_t regerror(int errcode, const regex_t*, char* buf, size_t size) {
  const char* s = (errcode == REG_NOMATCH) ? "No match" : "Regex error";
  size_t n = std::strlen(s) + 1;
  if (buf && size) { std::strncpy(buf, s, size - 1); buf[size - 1] = 0; }
  return n;
}
void regfree(regex_t* preg) { delete (Holder*)preg->buffer; preg->buffer = nullptr; }
reg_syntax_t re_set_syntax(reg_syntax_t s) { reg_syntax_t o = re_syntax_options; re_syntax_options = s; return o; }
const char* re_compile_pattern(const char*, size_t, struct re_pattern_buffer*) { return "unsupported"; }
int re_compile_fastmap(struct re_pattern_buffer*) { return -2; }
int re_search(struct re_pattern_buffer*, const char*, int, int, int, struct re_registers*) { return -2; }
int re_search_2(struct re_pattern_buffer*, const char*, int, const char*, int, int, int, struct re_registers*, int) { return -2; }
int re_match(struct re_pattern_buffer*, const char*, int, int, struct re_registers*) { return -2; }
int re_match_2(struct re_pattern_buffer*, const char*, int, const char*, int, int, struct re_registers*, int) { return -2; }
void re_set_registers(struct re_pattern_buffer*, struct re_registers*, unsigned int, regoff_t*, regoff_t*) {}
extern "C" long __stdcall DllGetVersion(void*) { return 0; }

extern "C" const char* re_comp(const char*) { return nullptr; }
extern "C" int re_exec(const char*) { return 0; }


