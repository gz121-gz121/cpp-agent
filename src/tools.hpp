#pragma once

#include <string>

std::string execute_read_tool_call(std::string file_path);
std::string execute_write_tool_call(std::string& file_path, std::string& content);
std::string execute_bash_tool_call_with_print(std::string& cmd);