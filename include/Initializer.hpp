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

  inline std::pair<std::string, std::string> Interpreter(const std::string& path, const std::string& line) {
    /*
     *  # Commentary
     *  key = value 
     *
     *  #Commentary
     *  key=value
     * */
   
    if (line.empty() || line[0] == '#') return {{},{}};
   
    std::string proc_line;
    proc_line.clear();
   
    for (size_t i = 0; i < line.size(); i++) {
      if (line[i] != ' ') {
        proc_line += line[i];
      }
    }
   
    std::string key, value;
    bool fkey = false;
    key.clear();
    value.clear();
   
    for (size_t i = 0; i < proc_line.size(); i++) {
      if (proc_line[i] != '=' && fkey == false) {
        key += proc_line[i];
      } else {
        fkey = true;
      } 
   
      if (proc_line[i] != '=' && proc_line[i] != '#' && fkey == true) {
        value += proc_line[i];
      }
    }
   
    std::cout << key << "=" << value << std::endl;
   
    return {key,value};
  }

  inline std::unordered_map<std::string, std::string> MapFile(const std::string& path, interpreter_callback callback = &Interpreter) {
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

  inline std::vector<std::pair<std::string, std::string>> ParseFile(const std::string& path, interpreter_callback callback = &Interpreter) {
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
    std::vector<std::pair<std::string, std::string>> list;

    file.open(f_path);
    if (file.is_open()) {
      while(getline(file, line)) {
        auto f_line = callback(f_path.string(), line);
        if (!f_line.first.empty()) {
          list.push_back({f_line.first, f_line.second});
        }
      }
    } else {
      Log::err(ERR::FAILED_OPEN_FILE);
      return {};
    }

    return list;
  }

}
