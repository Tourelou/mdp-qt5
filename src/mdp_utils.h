#ifndef UTILS_H
#define UTILS_H

#include <string>

// Prototype des fonctions
bool command_exists(const std::string& cmd);
void send_to_clipboard(const std::string& text);
bool is_directory(const std::string& path);
bool file_exists(const std::string& path);
std::string gen_pass(int length);
std::string get_pw();
std::string replace(std::string str, const std::string& from, const std::string& to);

#endif // UTILS_H
