#include "mdp_parse.h"
#include <algorithm>
#include <sstream>

std::pair<Config, std::string> parse_args(int argc, char* argv[], LangStrings& mdp_locale) {
	Config config;
	std::vector<std::string> args;
	for (int i = 0; i < argc; ++i) args.push_back(argv[i]);

	// Règle 0: Ligne vide
	if (argc == 1) {
		config.command.type = CommandType::GeneratePassword;
		return {config, ""};
	}

	// Règle 1: Help ou Version (priorité absolue)
	for (int i = 1; i < argc; ++i) {
		if (args[i] == "-h") { 
			config.command.type = CommandType::Help; 
			config.command.arg1 = mdp_locale.usage;
			return {config, ""};
		}
		if (args[i] == "--help") { 
			config.command.type = CommandType::Help; 
			config.command.arg1 = mdp_locale.options;
			return {config, ""};
		}
		if (args[i] == "-ver") { 
			config.command.type = CommandType::Version; 
			config.command.arg1 = mdp_locale.ver;
			return {config, ""};
		}
		if (args[i] == "--version") { 
			config.command.type = CommandType::Version; 
			config.command.arg1 = mdp_locale.ver_desc;
			return {config, ""};
		}
		break; // Sortie immédiate si le premier n'est pas un flag help/ver
	}

	if (args[1][0] != '-') {
		return {config, mdp_locale.err_valid_args};
	}

	std::vector<int> indices_utilises;
	indices_utilises.push_back(0); // Le nom de l'exécutable

	int current_index = 1;
	while (current_index < argc) {
		// Skip si déjà utilisé
		if (std::find(indices_utilises.begin(), indices_utilises.end(), current_index) != indices_utilises.end()) {
			current_index++;
			continue;
		}

		std::string arg = args[current_index];

		if (arg == "-l" || arg == "--long") {
			if (current_index + 1 >= argc) return {config, std::string("-l/--long : ") + mdp_locale.manque_args};
			
			try {
				int len = std::stoi(args[current_index + 1]);
				if (config.password_length != -1) return {config, mdp_locale.err_opt_l_1fois};
				if (len < 8 || len > 32) return {config, mdp_locale.err_opt_l_bound};
				config.password_length = len;
				indices_utilises.push_back(current_index);
				indices_utilises.push_back(current_index + 1);
				current_index += 2;
			} catch (...) {
				return {config, mdp_locale.err_opt_l_int};
			}
		}
		else if (arg == "-f" || arg == "--find") {
			if (config.command.is_some()) return {config, mdp_locale.comm_mut_excl};
			if (current_index + 1 >= argc) return {config, std::string("-f/--find : ") + mdp_locale.manque_args};
			config.command.type = CommandType::Find;
			config.command.arg1 = args[current_index + 1];
			indices_utilises.push_back(current_index);
			indices_utilises.push_back(current_index + 1);
			current_index += 2;
		}
		else if (arg == "-d" || arg == "--del") {
			if (config.command.is_some()) return {config, mdp_locale.comm_mut_excl};
			if (current_index + 1 >= argc) return {config, std::string("-d/--del : ") + mdp_locale.manque_args};
			config.command.type = CommandType::Delete;
			config.command.arg1 = args[current_index + 1];
			indices_utilises.push_back(current_index);
			indices_utilises.push_back(current_index + 1);
			current_index += 2;
		}
		else if (arg == "-a" || arg == "--add") {
			if (config.command.is_some()) return {config, mdp_locale.comm_mut_excl};
			if (current_index + 2 >= argc) return {config, std::string("-a/--add : ") + mdp_locale.manque_args};
			config.command.type = CommandType::Add;
			config.command.arg1 = args[current_index + 1];
			config.command.arg2 = args[current_index + 2];
			indices_utilises.push_back(current_index);
			indices_utilises.push_back(current_index + 1);
			indices_utilises.push_back(current_index + 2);
			current_index += 3;
		}
		else if (arg == "-n" || arg == "--new") {
			if (config.command.is_some()) return {config, mdp_locale.comm_mut_excl};
			if (current_index + 1 >= argc) return {config, std::string("-n/--new : ") + mdp_locale.manque_args};
			config.command.type = CommandType::New;
			config.command.arg1 = args[current_index + 1];
			indices_utilises.push_back(current_index);
			indices_utilises.push_back(current_index + 1);
			current_index += 2;
		}
		else if (arg == "-g" || arg == "--gui") {
			// Vérification de l'exclusion mutuelle
			if (config.command.is_some()) {
				return {config, mdp_locale.comm_mut_excl};
			}
			
			config.command.type = CommandType::Gui;
			indices_utilises.push_back(current_index);
			current_index += 1; // Pas d'argument supplémentaire pour -g
	}
		else {
			current_index++;
		}
	}

	// Fichier de sortie (dernier argument non utilisé)
	int dernier_index = argc - 1;
	bool utilized = std::find(indices_utilises.begin(), indices_utilises.end(), dernier_index) != indices_utilises.end();
	if (!utilized && args[dernier_index][0] != '-') {
		config.output_file = args[dernier_index];
		indices_utilises.push_back(dernier_index);
	}

	// Validation intégrité
	for (int i = 1; i < argc; ++i) {
		if (std::find(indices_utilises.begin(), indices_utilises.end(), i) == indices_utilises.end()) {
			return {config, std::string(mdp_locale.err_bad_arg) + " : " + args[i]};
		}
	}

	// Commande par défaut
	if (config.command.type == CommandType::None) {
		if (config.password_length != -1 || !config.output_file.empty()) {
			config.command.type = CommandType::GeneratePassword;
		} else {
			return {config, mdp_locale.err_valid_args};
		}
	}

	return {config, ""}; // Succès
}
