#pragma once

#include <nlohmann/json.hpp>
#include <string>
#include <vector>

using json = nlohmann::json;

inline json make_request_body(const std::vector<json>& messages, const std::string& model)
{
    json request_body = {
    {"model", model},
    {"messages", messages},
    {"tools",
     json::array(
         {{{"type", "function"},
           {"function",
            {{"name", "Read"},
             {"description", "读取文件内容并返回"},
             {"parameters",
              {{"type", "object"},
               {"properties",
                {{"file_path",
                  {{"type", "string"},
                   {"description", "要读取的文件路径"}}}}},
               {"required", json::array({"file_path"})}}}}}},
          {{"type", "function"},
           {"function",
            {{"name", "Write"},
             {"description", "将内容写入文件"},
             {"parameters",
              {{"type", "object"},
               {"properties",
                {{"file_path",
                  {{"type", "string"},
                   {"description", "要写入的文件路径"}}},
                 {"content",
                  {{"type", "string"},
                   {"description", "要写入文件的内容"}}}}}}},
             {"required", json::array({"file_path", "content"})}}}},
          {{"type", "function"},
           {"function",
            {{"name", "Bash"},
             {"description", "执行一条 Shell 命令"},
             {"parameters",
              {{"type", "object"},
               {"properties",
                {{"command",
                  {{"type", "string"},
                   {"description", "要执行的命令"}}}}},
               {"required", json::array({"command"})}}}}}}})}};
    return request_body;
}