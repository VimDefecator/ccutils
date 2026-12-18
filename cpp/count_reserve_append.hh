#pragma once

#include <string>
#include <vector>

// Sample usage:
//
//  std::string concat(const std::vector<std::string> &items, char sep)
//  {
//      std::string res;
//      countReserveAppend(res, [](auto &&out){
//          for (const auto &item : items) {
//              out << item << sep;
//          }
//      });
//      return res;
//  }
//
// `res` will be allocated only once - exactly as many chars as needed.

template<class OutputFn>
void countReserveAppend(std::string &dst, OutputFn &&outputFn)
{
    struct Counter {
        size_t n;
        Counter &operator<<(std::string_view s) {
            n += s.size();
            return *this;
        }
        Counter &operator<<(char c) {
            n += 1;
            return *this;
        }
    };

    struct Appender {
        std::string &dst;
        Appender &operator<<(std::string_view s) {
            dst += s;
            return *this;
        }
        Appender &operator<<(char c) {
            dst += c;
            return *this;
        }
    };

    auto counter = Counter{.n = 0};
    outputFn(counter);
    dst.reserve(dst.size() + counter.n);

    auto appender = Appender{.dst = dst};
    outputFn(appender);
}

template<class OutputFn>
void countReserveAppend(std::vector<char> &dst, OutputFn &&outputFn)
{
    struct Counter {
        size_t n;
        Counter &operator<<(std::string_view s) {
            n += s.size();
            return *this;
        }
        Counter &operator<<(char c) {
            n += 1;
            return *this;
        }
    };

    struct Appender {
        std::vector<char> &dst;
        Appender &operator<<(std::string_view s) {
            dst.insert(dst.end(), s.begin(), s.end());
            return *this;
        }
        Appender &operator<<(char c) {
            dst.push_back(c);
            return *this;
        }
    };

    auto counter = Counter{.n = 0};
    outputFn(counter);
    dst.reserve(dst.size() + counter.n);

    auto appender = Appender{.dst = dst};
    outputFn(appender);
}
