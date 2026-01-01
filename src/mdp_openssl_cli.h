#ifndef OPENSSL_CLI_H
#define OPENSSL_CLI_H

#include <vector>
#include <string>

std::vector<std::string> decrypt_via_cli(const std::string& encrypted_filepath, const std::string& password);
void encrypt_via_cli(const std::string& output_file, const std::vector<std::string>& data, const std::string& password);

#endif // OPENSSL_CLI_H
