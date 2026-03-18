#include <iostream>
#include <cstdio>
#include <memory>
#include <array>
#include <string>
#include <limits.h>
#include <unistd.h>
#include <cstdlib> // pour std::getenv
#include <libgen.h> // Pour dirname et basename

#ifdef __APPLE__
#include <libproc.h>
#endif

#include "mdp_utils.h"
#include "mdp_locale.h"
#include "mdp_parse.h"
#include "mdp_openssl_cli.h"
#include "mdp_actions.h"
#include "QT_mdpTreeView.h"

// Variables globales ou constantes pour matcher ton Rust
const std::string PRG_NAME = "mdp";
const std::string DEFAULT_PWD_FILE = "mdp.bin";
const std::string VERSION = "2026-03-18";
const int DEFAULT_PWD_LENGTH = 12;

int main(int argc, char* argv[]) {
	char exec_path_buffer[PATH_MAX];
	ssize_t len = -1;

	// ############################################################################
	// 1. Récupère le chemin complet de l'exécutable
#ifdef __APPLE__
	len = proc_pidpath(getpid(), exec_path_buffer, sizeof(exec_path_buffer));
#else
	len = readlink("/proc/self/exe", exec_path_buffer, sizeof(exec_path_buffer) - 1);
#endif

	if (len <= 0) { return 1; }

	exec_path_buffer[len] = '\0';
	std::string exec_full_path(exec_path_buffer);

	// 2. Récupère le nom de l'exécutable (Equivalent .file_name())
	size_t last_slash = exec_full_path.find_last_of("/\\");

	std::string exec_name = (last_slash == std::string::npos) 
		? exec_full_path 
		: exec_full_path.substr(last_slash + 1);
	
	if (exec_name.empty()) exec_name = PRG_NAME;

	// 3. Récupère le dossier parent (Equivalent .parent())
	std::string exec_path = (last_slash == std::string::npos)
		? "."
		: exec_full_path.substr(0, last_slash);
	
	if (exec_path.empty()) exec_path = ".";

	// 4. Localisation (à adapter selon ta fonction set_lang_vec)
	auto app_locale = set_lang_vec();

	// ############################################################################
	// Tentative de parsing des arguments en utilisant la fonction du module 'parse'

	auto result = parse_args(argc, argv, app_locale);
	if (!result.second.empty()) { // Si erreur
		std::cerr << "🛑 " << app_locale.err_cli << " : " << result.second << std::endl;
		std::cerr << "-----\n" << exec_name << " " << app_locale.usage << std::endl;
		return EXIT_FAILURE;
	}

	Config config = result.first;
	int app_pw_len = (config.password_length != -1)
		? config.password_length
		: DEFAULT_PWD_LENGTH;

	// ############################################################################
	switch (config.command.type) {
		case CommandType::Help:
			std::cout << "Usage: " << exec_name << " " << config.command.arg1 << std::endl;
			return EXIT_SUCCESS;

		case CommandType::Version:
			// VERSION est supposé être un std::string ou une macro
			std::cout << exec_name << ": " << config.command.arg1 << " " << VERSION << std::endl;
			return EXIT_SUCCESS;

		case CommandType::GeneratePassword: {
			// app_pw_len a été calculé précédemment
			std::string pw = gen_pass(app_pw_len);
			
			if (command_exists("pbcopy") || command_exists("xclip")) {
				send_to_clipboard(pw);
				std::cout << app_locale.mdp_gen_str << " " << pw << " ==> Clipboard" << std::endl;
			} else {
				std::cout << app_locale.mdp_gen_str << " " << pw << std::endl;
			}
			return EXIT_SUCCESS;
		}

		default:
			// On continue pour les commandes qui nécessitent OpenSSL (-f, -d, -a, -n)
			break;
	}

	// ############################################################################
	// Le reste des commandes font affaire avec openssl
	// ############################################################################

	if (!command_exists("openssl")) {
		std::cerr << "🛑 " << app_locale.err_no_ssl << std::endl;
		return EXIT_FAILURE; 
	}

	// ############################################################################
	// Identification du path et chdir
	// ############################################################################

	std::string file_output = (!config.output_file.empty())
								? config.output_file
								: DEFAULT_PWD_FILE;

	if (is_directory(file_output)) {
		std::cerr << app_locale.err_file_is_dir << std::endl;
		return 15;
	}

	// Gestion du changement de répertoire
	if (file_output.find('/') != std::string::npos || file_output.find('\\') != std::string::npos) {
		char path_tmp[PATH_MAX];
		char name_tmp[PATH_MAX];

		// 1. On prépare le buffer pour dirname
		snprintf(path_tmp, sizeof(path_tmp), "%s", file_output.c_str());
		char* parent_dir = dirname(path_tmp);

		// 2. On prépare le buffer pour basename
		snprintf(name_tmp, sizeof(name_tmp), "%s", file_output.c_str());
		char* file_name = basename(name_tmp);

		if (chdir(parent_dir) == 0) {
			file_output = file_name; // Maintenant c'est propre !
		}
		else {
			std::cerr << app_locale.err_cd_parent << std::endl;
			return 15;
		}
	}
	else {
		// Pas de slash : on va dans le dossier de l'exécutable (exec_path récupéré au début)
		if (chdir(exec_path.c_str()) != 0) {
			std::cerr << app_locale.err_cd_execpath << std::endl;
			return 15;
		}
	}

	// mdp_full_path (pour info ou log)
	char cwd[PATH_MAX];
	getcwd(cwd, sizeof(cwd));
	std::string mdp_full_path = std::string(cwd) + "/" + file_output;

	bool mdp_file_exists = file_exists(file_output);
	std::string app_encryp_pass;
	std::vector<std::string> app_line_vec;

	// ############################################################################
	// Déchiffrement (si le fichier existe)
	// ############################################################################

	if (mdp_file_exists) {
		// Vérifie la variable d'environnement "pass"
		char* env_pass = std::getenv("pass");
		if (env_pass) {
			app_encryp_pass = env_pass;
		} else {
			// Ici, on utilisera une fonction get_pw (on la verra plus tard)
			std::cout << app_locale.enter_encryp_pw << std::flush;
			app_encryp_pass = get_pw(); // À implémenter (saisie masquée)
		}

		// Appels à decrypt_via_cli (similaire à ton code Rust)
		try {
			app_line_vec = decrypt_via_cli(file_output, app_encryp_pass);
		} catch (const std::exception& e) {
			std::cerr << app_locale.err_err << " " << e.what() << std::endl;
			return 20;
		}
	}

	AppData app_data = { file_output, app_locale, app_pw_len, app_encryp_pass, "∫∆∫", app_line_vec };

	// ############################################################################
	// Lambda de finalisation (Chiffrement)
	// ############################################################################

	auto finalize_encryption = [&](AppData& data) {
		if (!mdp_file_exists) {
			char* env_pass = std::getenv("pass");
			if (env_pass) {
				data.encryp_pass = env_pass;
			} else {
				std::cout << data.locale.enter_encryp_pw << std::flush;
				data.encryp_pass = get_pw();
			}
		}
		
		try {
			encrypt_via_cli(file_output, data.line_vec, data.encryp_pass);
		} catch (const std::exception& e) {
			std::cerr << data.locale.err_err << " " << e.what() << std::endl;
			exit(20);
		}
	};

	// ############################################################################
	// Exécution de la commande selon l'énumération
	// ############################################################################

	switch (config.command.type) {
		case CommandType::Find: {
			if (mdp_file_exists) {
				std::string msg = replace(app_data.locale.find_header, "{1}", config.command.arg1);
				msg = replace(msg, "{2}", mdp_full_path);
				std::cout << msg << std::endl;

				actions::find(config.command.arg1, app_data);
			}
			else {
				std::cerr << replace(app_data.locale.find_no_file, "{1}", mdp_full_path) << std::endl;
				return EXIT_FAILURE;
			}
			break;
		}

		case CommandType::Delete: {
			if (mdp_file_exists) {
				std::string msg = replace(app_data.locale.del_header, "{1}", config.command.arg1);
				msg = replace(msg, "{2}", mdp_full_path);
				std::cout << msg << std::endl;

				if (actions::del(config.command.arg1, app_data)) {
					try {
						encrypt_via_cli(file_output, app_data.line_vec, app_data.encryp_pass);
					} catch (const std::exception& e) {
						std::cerr << app_data.locale.err_err << " " << e.what() << std::endl;
						std::exit(20);
					}
				}
			}
			else {
				std::cerr << replace(app_data.locale.del_no_file, "{1}", mdp_full_path) << std::endl;
				return EXIT_FAILURE;
			}
			break;
		}

		case CommandType::Add: {
			// Formatage : motdepasse∫∆∫description
			std::string entry = config.command.arg2 + "∫∆∫" + config.command.arg1;
			app_data.line_vec.push_back(entry);

			std::string msg = replace(app_data.locale.add_new_save, "{1}", config.command.arg2);
			msg = replace(msg, "{2}", mdp_full_path);
			std::cout << msg << std::endl;

			finalize_encryption(app_data);
			break;
		}

		case CommandType::New: {
			std::string new_pw = gen_pass(app_data.pw_len);
			std::string entry = new_pw + "∫∆∫" + config.command.arg1;
			app_data.line_vec.push_back(entry);

			std::string msg = replace(app_data.locale.add_new_save, "{1}", config.command.arg1);
			msg = replace(msg, "{2}", mdp_full_path);
			std::cout << msg << std::endl;

			if (command_exists("pbcopy") || command_exists("xclip")) {
				send_to_clipboard(new_pw);
				std::cout << app_data.locale.mdp_gen_str << " " << new_pw << " ==> Clipboard" << std::endl;
			}
			else { std::cout << app_data.locale.mdp_gen_str << " " << new_pw << std::endl; }

			finalize_encryption(app_data);
			break;
		}

		case CommandType::Gui: {
			if (std::getenv("SSH_CONNECTION") != nullptr || std::getenv("SSH_TTY") != nullptr) {
				std::cout << app_data.locale.ssh_no_gui << std::endl;
			}
			else { if (fc_qt_gui(app_data)) { finalize_encryption(app_data); } }
			break;
		}

		case CommandType::None: {
			std::cerr << app_data.locale.err_interne << std::endl;
			return EXIT_FAILURE;
		}

		default:
			break;
	}

	return EXIT_SUCCESS;
}
