#pragma execution_character_set("utf-8")
#ifdef _WIN32
#include <cstdlib>
#endif
#include <vector>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

#include "tools.hpp"
#include "json.hpp"

using json = nlohmann::json;

int main() {
#ifdef _WIN32
    system("chcp 65001 > nul");
#endif
    std::string url;
    std::cout << "输入rul" << std::endl;
    std::getline(std::cin, url);

    std::string model;
    std::cout << "输入model" << std::endl;
    std::getline(std::cin, model);

    std::string api_key;
    std::cout << "输入apikey" << std::endl;
    std::getline(std::cin, api_key);

    std::vector<json> messages;

    messages.push_back({{"role", "user"}, {"content", "你可以读写文件，运行shell指令"}});

    std::string user_input;
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, user_input);

        if (user_input == "exit") {
            break;
        }

        if (user_input.empty()) {
            continue;
        }

        messages.push_back({{"role", "user"}, {"content", user_input}});

        bool stop_agent_loop = false;
        while (!stop_agent_loop) {
            json request_body = make_request_body(messages, model);

            cpr::Response response = cpr::Post(
                cpr::Url{url + "/chat/completions"},
                cpr::Header{{"Authorization", "Bearer " + api_key},
                            {"Content-Type", "application/json"}},
                cpr::Body{request_body.dump()});

            if (response.status_code != 200) {
                std::cerr << "HTTP错误 " << response.status_code << ": " << response.text << std::endl;
                messages.pop_back();
                continue;
            }

            json result = json::parse(response.text);
            if (!result.contains("choices") || result["choices"].empty()) {
                std::cerr << "No choices in response" << std::endl;
                return 1;
            }

            messages.push_back(result["choices"][0]["message"]);

            bool is_tool_calls = result["choices"][0]["message"].contains("tool_calls");
            if (is_tool_calls && !result["choices"][0]["message"]["tool_calls"].empty()) {
                for (const auto& tool_call : result["choices"][0]["message"]["tool_calls"]) {
                    std::string func_name = tool_call["function"]["name"];
                    std::string tool_content;
                    try {
                        if (func_name == "Read") {
                            std::string file_path = json::parse(tool_call["function"]["arguments"].get<std::string>())["file_path"];
                            tool_content = execute_read_tool_call(file_path);
                        } else if (func_name == "Write") {
                            auto args = json::parse(tool_call["function"]["arguments"].get<std::string>());
                            std::string file_path = args["file_path"];
                            std::string content = args["content"];
                            try {
                                execute_write_tool_call(file_path, content);
                                tool_content = content;
                            } catch (const std::exception& e) {
                                tool_content = "写入失败: " + std::string(e.what());
                            }
                        } else if (func_name == "Bash") {
                            std::string cmd = json::parse(tool_call["function"]["arguments"].get<std::string>())["command"];
                            tool_content = execute_bash_tool_call_with_print(cmd);
                        } else {
                            tool_content = "未知工具: " + func_name;
                        }
                    } catch (const std::exception& e) {
                        tool_content = "执行工具时发生异常: " + std::string(e.what());
                    }
                    json tool_message = {{"role", "tool"},
                                         {"tool_call_id", tool_call["id"]},
                                         {"content", tool_content}};
                    messages.push_back(tool_message);
                }
            } else {
                if (result["choices"][0]["message"].contains("content") &&
                    result["choices"][0]["message"]["content"].is_string()) {
                    std::string answer = result["choices"][0]["message"]["content"].get<std::string>();
                    std::cout << answer << std::endl;
                }
                stop_agent_loop = true;
            }
        }
    }

    return 0;
}