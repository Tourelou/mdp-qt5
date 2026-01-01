#include <iostream>
#include <string>
#include <random>
#include <algorithm>
#include <vector>
#include <unistd.h>
#include <sys/stat.h>
#include <termios.h>

#include "mdp_utils.h"

// Vérifie si une commande système existe (ex: pbcopy)
bool command_exists(const std::string& cmd) {
	std::string check_cmd = "which " + cmd + " > /dev/null 2>&1";
	return (system(check_cmd.c_str()) == 0);
}

// Envoie une chaîne au presse-papier via un pipe (macOS: pbcopy, Linux: xclip)
void send_to_clipboard(const std::string& text) {
#ifdef __APPLE__
	FILE* pipe = popen("pbcopy", "w");
#else
	FILE* pipe = popen("xclip -selection clipboard", "w");
#endif
	if (pipe) {
		fputs(text.c_str(), pipe);
		pclose(pipe);
	}
}

bool is_directory(const std::string& path) {
	struct stat s;
	if (stat(path.c_str(), &s) == 0) {
		return S_ISDIR(s.st_mode);
	}
	return false;
}

bool file_exists(const std::string& path) {
	struct stat s;
	return (stat(path.c_str(), &s) == 0);
}

std::string gen_pass(int length) {
	// Définition des jeux de caractères selon tes contraintes
	const std::string UPPER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
	const std::string LOWER = "abcdefghijklmnopqrstuvwxyz";
	const std::string DIGITS = "0123456789";
	const std::string SPECIALS = "!@#$?&_.~-";
	const std::string ALL = UPPER + LOWER + DIGITS + SPECIALS;

	std::string password;
	
	// Initialisation du moteur aléatoire (C++11)
	std::random_device rd;
	std::mt19937 gen(rd());

	// 1. Assurer la présence de chaque type (au moins un de chaque)
	auto pick_one = [&](const std::string& set) {
		std::uniform_int_distribution<> dis(0, set.size() - 1);
		return set[dis(gen)];
	};

	password += pick_one(UPPER);
	password += pick_one(LOWER);
	password += pick_one(DIGITS);
	password += pick_one(SPECIALS);

	// 2. Remplir le reste
	std::uniform_int_distribution<> dis_all(0, ALL.size() - 1);
	for (int i = 4; i < length; ++i) {
		password += ALL[dis_all(gen)];
	}

	// 3. Mélanger le mot de passe (pour ne pas avoir l'ordre fixe du début)
	// std::shuffle est l'équivalent C++11 de slice.shuffle() en Rust
	std::shuffle(password.begin(), password.end(), gen);

	return password;
}

std::string get_pw() {
	std::string password;
	termios oldt;
	
	// 1. Récupérer les attributs actuels du terminal
	tcgetattr(STDIN_FILENO, &oldt);
	termios newt = oldt;
	
	// 2. Désactiver l'affichage des caractères (ECHO)
	newt.c_lflag &= ~ECHO;
	
	// 3. Appliquer les nouveaux attributs
	tcsetattr(STDIN_FILENO, TCSANOW, &newt);
	
	// 4. Lire le mot de passe
	std::getline(std::cin, password);
	
	// 5. Restaurer les anciens attributs (réactiver l'affichage)
	tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
	
	// Ajouter un saut de ligne car l'utilisateur a pressé Entrée 
	// mais rien ne s'est affiché
	std::cout << std::endl;
	
	return password;
}

std::string replace(std::string str, const std::string& from, const std::string& to) {
	size_t start_pos = str.find(from);
	if(start_pos == std::string::npos) return str;
	str.replace(start_pos, from.length(), to);
	return str;
}
