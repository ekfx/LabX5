#pragma once

#include <string>
#include <sstream>
#include <iomanip>
#include <vector>
#include <filesystem>
#include "pfd/portable-file-dialogs.h"
#include "Errors.hpp"

class Log {
public:

  // Utility
	inline static bool isAvailable();
	inline static std::string hex(const int& value);

	inline static void errf(const ERR& error_code, const std::string& info = "No description available. Check Errors.hpp for more info.\n");
	inline static void err(const ERR& error_code);
  
	inline static int msg(const std::string& title, const std::string& message, const pfd::icon& _icon = pfd::icon::warning, const pfd::choice& _choice = pfd::choice::yes_no);
  inline static void notify(const std::string& message = "Notification", const std::string& title = "App");

  // as I saw this already make the path correct fot the system
  inline static std::string dir(const std::string& default_path = pfd::path::home(), const pfd::opt& options = pfd::opt::none);
  inline static std::string file(const std::vector<std::string>& filters = {"All Files", "*"}, const std::string& default_path = pfd::path::home());
};

bool Log::isAvailable() {
  return pfd::settings::available();
}

void Log::errf(const ERR& error_code, const std::string& info) {
  if (error_code != ERR::SUCCESS) {
  	std::string final_msg =
		"-----------------------------------------------\n"
		"Error Code (Check Errors.hpp): " + hex((int)error_code) + "\n"
		"-----------------------------------------------\n"
		"Information: \n"
		+ info + "\n"
		"-----------------------------------------------";
  
    if (pfd::settings::available()) {
	  	auto wndBox = pfd::message(
    		"Error",
  			final_msg,
  			pfd::choice::ok,
  			pfd::icon::error
  		);
	    wndBox.result();
    } else {
      std::cout << final_msg << std::endl;;
    }
  }
}

void Log::err(const ERR& error_code) {
  if (pfd::settings::available()) {
  	if (error_code != ERR::SUCCESS) {
  	  errf(error_code);
    }
  }
}

std::string Log::hex(const int& value) {
  
  std::stringstream msg_t{};
 	msg_t << "0x" << std::setfill('0') << std::setw(sizeof(ERR) * 2) << std::hex << value;
 	return msg_t.str();  
}

int Log::msg(const std::string& title, const std::string& message, const pfd::icon& _icon, const pfd::choice& _choice) {
  if (pfd::settings::available()) {
   auto wndBox = pfd::message(
     title,
     message,
     _choice,
     _icon);

   switch (wndBox.result()) {
     case pfd::button::yes: return 1; break;
     case pfd::button::no: return 0; break;
     case pfd::button::abort: return 2; break;
     case pfd::button::cancel: return 3; break;
     case pfd::button::ignore: return 4; break;
     case pfd::button::retry: return 5; break;
     default: return -1; break;
   }
  } else { 
    while (true) {
      char opt;
      std::cout << "------------------------------------------------------------------\n";
      std::cout << title << ":\n";
      std::cout << message << "\n\n";
      std::cout << "Yes, No, Abort, Cancel, Ignore, Retry: ";
      std::cin >> opt;
      opt = toupper(opt);
      if (opt == 'Y') return 1;
      else if (opt == 'N') return 0;
      else if (opt == 'A') return 2;
      else if (opt == 'C') return 3;
      else if (opt == 'I') return 4;
      else if (opt == 'R') return 5;
      else std::cout << "Invalid Option.\n";
    }
  }
}

std::string Log::dir(const std::string& default_path, const pfd::opt& options) {
  if (pfd::settings::available()) {
    return pfd::select_folder("Select a Folder", default_path, options).result();  
  } else {
    std::string folder;
    std::cout << "Select a folder: ";
    std::cin >> folder;
    std::filesystem::path folder_correct;
    folder_correct.make_preferred();
    return folder_correct.string();
  }
}

std::string Log::file(const std::vector<std::string>& filters, const std::string& default_path) {
  if (pfd::settings::available()) {
    auto list = pfd::open_file("Select a File", default_path, filters, pfd::opt::none).result();
    if (list.size() == 0) {
      return "Operation canceled\n";
    } else {
      return list.at(1);
    }
  } else {
    std::string file_;
    std::cout << "Select a file: ";
    std::cin >> file_;
    std::filesystem::path file_correct;
    file_correct.make_preferred();
    return file_correct.string();
  }
} 

void Log::notify(const std::string& message, const std::string& title) {
  if (pfd::settings::available()) {
  pfd::notify(title, message);
  }
}  

