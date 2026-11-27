#pragma once

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <cmath>
#include <filesystem>
#include <meta>
#include <glm/vec3.hpp>
#include <fstream>
#include "Errors.hpp"
#include "Log.hpp"

inline std::string Load(const std::filesystem::path &path, ERR& log) noexcept
{
  std::ifstream file;

  if (!std::filesystem::exists(path))
  {
    log = ERR::FILE_DONT_EXISTS;
    return "";
  }

  file.open(path);
  if (file.is_open())
  {
    std::stringstream target_t{};
    target_t << file.rdbuf();

    if (target_t.str().empty())
    {
      log = ERR::EMPTY_STRING;
      return "";
    }
    else
    {
      log = ERR::SUCCESS;
      return target_t.str();
    }
  }
  else
  {
    log = ERR::FAILED_OPEN_FILE;
    return "";
  }
  file.close();
}

inline void CreateFile(const std::string& path, const std::string& text) {
  std::ofstream file;
  file.open(path);
  if (file.is_open()) {
    file << text;
  } else {
    return;
  }
  file.close();
}

inline std::string Link(const std::string& source, const std::string& file_name) {
  bool found = false;
  bool completed = true;
  char separator = '$';
  std::string target_name;
  std::string buffer;
  ERR log;

  for (size_t i = 0; i < source.size(); i++) {
    if (source[i] == separator) {
      found = !found;
      completed = !completed;
    } else if (!found){
      buffer += source[i];
    }

    if (found && source[i] != separator && source[i] != ' ' && source[i] != '\"') {
      target_name += source[i];
    }
    if (!found && !target_name.empty() && completed) {
      std::string out_source = Load(target_name, log);
      if (log != ERR::SUCCESS) {
        Log::errf(log, "Something went wrong in file: \"" + file_name + "\" at character " + std::to_string(i+1) + ". Incomplete linking: \"" + target_name + "\".");
      }
      completed = true;
      buffer += out_source;

      target_name.clear();
    }
  }

  return buffer;
}

inline consteval std::string_view Identifier(std::meta::info target) {
  return std::meta::identifier_of(target);
}

template<typename T>
inline unsigned long long FindElement(const std::vector<T>& array, T target, T box) {
    bool finding = true;
    unsigned long long bot = 0;
    unsigned long long top = array.size()-1;
    unsigned long long guess = top / 2;
      
    int i = 0;
    while (finding) {
        if (array[guess] <= target + box && array[guess] >= target - box) {
            finding = false;
        } else {
            if (target > array[guess]) {
                bot = guess;
                guess = bot + ((top - bot) / 2) + 1;
            } else {
                top = guess;
                guess = (top / 2);
            }
        }
      i++;
        if (i > std::log2(array.size())) break;
    }
    return guess;
}



template<typename T>
std::vector<long long> Nearby(const std::vector<T>& array, T target, T box) {
  long long max = array.size()-1;
  long long min = 0;
  long long guess = (int)(max / 2);
  long long maxBound = target + box;
  long long minBound = target - box;
  T current = array[guess];
  
  long long down, up;
  std::vector<long long> list;
  long long maxLaps = std::log2(array.size()) + (array.size() * 0.1);
  long long counter = 0;

  while(true) {
    current = array[guess];
    if (current >= minBound && current <= maxBound) {
      list.push_back(guess);
      up = guess + 1;
      down = guess - 1;
      
      while(true) {
        current = array[up];
        if (current >= minBound && current <= maxBound) {
          list.push_back(up);
        }
        
        if (up + 1 < array.size()) up++;
        else break;
      }
      
      while(true) {
        current = array[down];
        if (current >= minBound && current <= maxBound) {
          list.push_back(down);
        }
        
        if (down - 1 > 0) down--;
        else break;
      }
      
      break;
    } else {
      if (target > current) {
        min = guess + 1;
        if (min + (min * 0.5) < array.size()) guess = min + (min * 0.5); else break;
      } else if (target < current) {
        max = guess - 1;
        guess = max * 0.5;
      }
    }
    counter++;
    if (guess <= 0 || counter > maxLaps) break;

    std::cout << ", target...: " << target
              << ", box......: " << box 
              << ", max......: " << max 
              << ", min......: " << min 
              << ", guess....: " << guess 
              << ", maxBound.: " << maxBound 
              << ", minBound.: " << minBound 
              << ", current..: " << current 
              << ", down.....: " << down 
              << ", up.......: " << up 
              << ", maxLaps..: " << maxLaps 
              << ", counter..: " << counter << "\n";
  }
  
  return list;
}


