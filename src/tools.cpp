#include "tools.hpp"

#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

#ifdef _WIN32
#include <cstdlib> 
#endif

std::string execute_read_tool_call(std::string file_path) {
    std::ifstream file(file_path);
    if (file) {
        std::ostringstream strbuf;
        strbuf << file.rdbuf();
        return strbuf.str();
    } else {
        std::cerr << "无法打开文件.\n";
        return "";
    }
}

std::string execute_write_tool_call(std::string& file_path, std::string& content) {
    std::ofstream file(file_path);
    if (!file) {
        throw std::runtime_error("无法打开文件");
    }
    file << content;
    return content;
}

std::string execute_bash_tool_call_with_print(std::string& cmd) {
    std::string result;
    char buffer[4096];
    FILE* pipe = _popen((cmd + " 2>&1").c_str(), "r");
    if (!pipe) return "错误：无法执行命令";

    size_t total = 0;
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        std::cout << buffer << std::flush;
        size_t chunk_len = std::strlen(buffer);
        result += buffer;
        total += chunk_len;
    }
    _pclose(pipe);
    return result;
}