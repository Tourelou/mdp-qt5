#ifndef PARSE_H
#define PARSE_H

#include <string>
#include <vector>
#include "mdp_locale.h"

// Equivalent de l'enum Rust avec données rattachées
enum class CommandType {
	Help, Version, Find, Delete, New, Add, Gui, GeneratePassword, None
};

struct CommandsOptions {
	CommandType type;
	std::string arg1; // Sera utilisé pour le motif, la description ou le texte d'aide
	std::string arg2; // Utilisé pour le mot de passe dans le cas de "Add"

	CommandsOptions() : type(CommandType::None) {}
	
	// Helper pour savoir si une commande est définie
	bool is_some() const {
		return type != CommandType::None;
	}
};

struct Config {
	CommandsOptions command;
	int password_length; // On utilise -1 pour représenter "None" en C++11
	std::string output_file; // Chaîne vide pour représenter "None"

	Config() : password_length(-1) {}
};

// Prototype de la fonction
// On utilise std::pair<Config, std::string> pour simuler Result<Config, String>
// Le premier élément est la Config, le second est le message d'erreur.
std::pair<Config, std::string> parse_args(int argc, char* argv[], LangStrings& mdp_locale);

#endif // PARSE_H
