#ifndef ACTIONS_H
#define ACTIONS_H

#include <string>   // Obligatoire pour std::string
#include <vector>   // Obligatoire pour std::vector
#include "mdp_locale.h" // Pour locale::LangStrings

// Déclaration de la structure AppData
struct AppData {
	std::string fichier_mdp;
	LangStrings& locale;
	int pw_len;
	std::string encryp_pass;
	std::string separator;
	std::vector<std::string>& line_vec; 
};

namespace actions {
	void find(const std::string& ptrn, const AppData& data);
	bool del(const std::string& ptrn, AppData& data);
	std::vector<size_t> scan(const std::string& ptrn, const std::vector<std::string>& list);
}

#endif // ACTIONS_H
