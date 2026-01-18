#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <stdio.h>
#include <string>
#include <utility>
#include <vector>

using std::cin;
using std::pair;
using std::string;
using std::vector;

vector<string> strsplit(string s, char delim) {
  vector<string> out{};
  size_t prev_pos = 0;
  string tok;
  for (;;) {
    size_t pos = s.find(delim, prev_pos);
    if (pos == -1) {
      break;
    }
    tok = s.substr(prev_pos, pos - prev_pos);
    prev_pos = pos + 1;
    out.push_back(tok);
  }
  out.push_back(s.substr(prev_pos));
  return out;
}

vector<pair<int64_t, int64_t>> parse_ranges() {
  vector<pair<int64_t, int64_t>> out{};

  string input;
  getline(cin, input);
  for (string range : strsplit(input, ',')) {
    vector<string> pair_str = strsplit(range, '-');

    int64_t start = std::stoll(pair_str[0]);
    int64_t end = std::stoll(pair_str[1]);
    pair<int64_t, int64_t> id_range = std::make_pair(start, end);
    out.push_back(id_range);
  }

  return out;
}

bool str_parts2_eq(string s) {
  if (s.length() % 2 != 0) {
    return false;
  }
  string left = s.substr(0, s.length() / 2);
  string right = s.substr(s.length() / 2);
  return left == right;
}

int64_t str_conseq_parts_cnt(string part, string __s) {
  if (__s.length() % part.length() != 0) return 0;

  int64_t cnt = 0;
  for (size_t full_idx = 0; full_idx < __s.length(); full_idx++) {
    size_t part_idx = full_idx % part.length();
    if (__s[full_idx] != part[part_idx]) { return 0; }

    if (full_idx % part.length() == part.length() - 1) {
      cnt++;
    }
  }

  return cnt;
}

bool is_str_made_from_parts(string __s) {
  for (size_t part_len = 1; part_len <= __s.length() / 2; part_len++) {
    string part = __s.substr(0, part_len);
    if (str_conseq_parts_cnt(part, __s) >= 2) {
      return true;
    }
  }
  return false;
}

vector<int64_t> find_invalid_ids_star1(vector<pair<int64_t, int64_t>> ranges) {
  vector<int64_t> out{};

  for (auto range : ranges) {
    for (int64_t val = range.first; val <= range.second; val++) {
      string strv = std::to_string(val);
      if (str_parts2_eq(strv)) { out.push_back(val); }
    }
  }

  return out;
}

vector<int64_t> find_invalid_ids_star2(vector<pair<int64_t, int64_t>> ranges) {
  vector<int64_t> out{};

  for (auto range : ranges) {
    for (int64_t val = range.first; val <= range.second; val++) {
      string strv = std::to_string(val);
      if (is_str_made_from_parts(strv)) { out.push_back(val); }
    }
  }

  return out;
}

int main() {
  auto ranges = parse_ranges();

  auto invalid_ids_star1 = find_invalid_ids_star1(ranges);
  auto invalid_ids_star2 = find_invalid_ids_star2(ranges);

  auto sol1 = std::accumulate(invalid_ids_star1.begin(), invalid_ids_star1.end(), (int64_t)0);
  auto sol2 = std::accumulate(invalid_ids_star2.begin(), invalid_ids_star2.end(), (int64_t)0);

  printf("solution(star1): [%lld]\n", sol1);
  printf("solution(star2): [%lld]\n", sol2);

  return 0;
}
