#pragma once

#include <mutex>
#include <string>
#include <vector>

class Logger {
 public:
  static Logger& instance() {
    static Logger logger;  
    return logger;
  }

  Logger(const Logger&) = delete;
  Logger(Logger&&) = delete;
  Logger operator=(const Logger&) = delete;
  Logger operator=(Logger&&) = delete;
  
  
  void log(const std::string& message) { 
    std::lock_guard<std::mutex> lock(mutex_);
    entries_.push_back(message);
  }
  
  const std::vector<std::string>& entries() const { 
    std::lock_guard<std::mutex> lock(mutex_);
    return entries_; 
  }
  
  void clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    entries_.clear(); 
  }

 private:
  Logger() = default;
  std::vector<std::string> entries_;
  mutable std::mutex mutex_;
};
