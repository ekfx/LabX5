#pragma once

#include <fstream>
#include <string>
#include <filesystem>
#include <functional>
#include <utility>

#include "Errors.hpp"
#include "Log.hpp"

namespace Init {
  typedef std::pair<std::string, std::string> (*interpreter_callback)(const std::string&, const std::string&);
  typedef std::unordered_map<std::string, std::string> table;

  inline std::unordered_map<std::string, std::string> parse_file(const std::string& path, interpreter_callback callback) {
    std::filesystem::path f_path = path;
    f_path.make_preferred();  

    if (!std::filesystem::exists(f_path)) {
      Log::err(ERR::FILE_DONT_EXISTS);
      return {};
    }

    if (!callback) {
      Log::err(ERR::NULL_CALLBACK);
      return {};
    }

    std::ifstream file;
    std::string line;
    std::unordered_map<std::string, std::string> list;

    file.open(f_path);
    if (file.is_open()) {
      while(getline(file, line)) {
        auto f_line = callback(f_path.string(), line);
        if (!f_line.first.empty() && !f_line.second.empty()) {
          list.insert({f_line.first, f_line.second});
        }
      }
    } else {
      Log::err(ERR::FAILED_OPEN_FILE);
      return {};
    }

    return list;
  }
}
