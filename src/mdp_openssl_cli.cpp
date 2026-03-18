#include <cstdio>
#include <iostream>
#include <stdexcept>
#include <sstream>

#include "mdp_openssl_cli.h"

std::vector<std::string> decrypt_via_cli(const std::string& encrypted_filepath, const std::string& password) {
	std::vector<std::string> lines;
	
	// Construction de la commande (on redirige stderr vers /dev/null pour le silence total)
	std::string cmd = "openssl enc -aes-256-cbc -d -md md5 -in " + encrypted_filepath + 
					  " -pass pass:\"" + password + "\" 2>/dev/null";

	FILE* pipe = popen(cmd.c_str(), "r");
	if (!pipe) throw std::runtime_error("popen() failed!");

	char buffer[1024];
	std::string content;
	while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
		content += buffer;
	}

	int status = pclose(pipe);
	if (status != 0) {
		throw std::runtime_error("Échec du déchiffrement OpenSSL");
	}

	// Découpage par ligne (similaire à .lines() en Rust)
	std::stringstream ss(content);
	std::string item;
	while (std::getline(ss, item)) {
		if (!item.empty() && item.back() == '\r') item.pop_back(); // Nettoyage CRLF si présent
		lines.push_back(item);
	}

	return lines;
}

void encrypt_via_cli(const std::string& output_file, const std::vector<std::string>& data, const std::string& password) {
	// Préparation des données : jointure avec \n
	std::string input_text;
	for (size_t i = 0; i < data.size(); ++i) {
		input_text += data[i];
		if (i < data.size() - 1) input_text += "\n";
	}

	// Construction de la commande pour recevoir les données via stdin
	std::string cmd = "openssl enc -aes-256-cbc -salt -md md5 -out " + output_file + 
					  " -pass pass:\"" + password + "\" 2>/dev/null";

	FILE* pipe = popen(cmd.c_str(), "w");
	if (!pipe) throw std::runtime_error("popen() failed!");

	// Écriture des données dans le stdin d'openssl
	fwrite(input_text.c_str(), 1, input_text.size(), pipe);

	int status = pclose(pipe);
	if (status != 0) { throw std::runtime_error("Échec du chiffrement OpenSSL"); }

	// Le chiffrement est réussi, on tente la synchro
	std::string sync_cmd = "command -v netSync.sh >/dev/null 2>&1 && netSync.sh " + output_file;
	std::system(sync_cmd.c_str());
}
