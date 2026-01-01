#include <iostream>
#include <algorithm>
#include <cctype>

#include "mdp_actions.h"
#include "mdp_utils.h" // pour command_exist et send_to_clipboard

namespace actions {

// Utilitaire pour simuler .to_lowercase() de Rust
std::string to_lowercase(std::string s) {
	std::transform(s.begin(), s.end(), s.begin(), 
				   [](unsigned char c){ return std::tolower(c); });
	return s;
}

// --- SCAN ---
std::vector<size_t> scan(const std::string& ptrn, const std::vector<std::string>& list) {
	std::string pattern_lower = to_lowercase(ptrn);
	std::vector<size_t> selected_vs_full;
	int x = 0;

	for (size_t y = 0; y < list.size(); ++y) {
		if (to_lowercase(list[y]).find(pattern_lower) != std::string::npos) {
			selected_vs_full.push_back(y);
			
			size_t pos = list[y].find("∫∆∫");
			if (pos != std::string::npos) {
				x++;
				std::string avant = list[y].substr(0, pos);
				std::string apres = list[y].substr(pos + 9); // UTF-8: ∫∆∫ = 9 octets
				
				// Formatage à la Rust {x:3}
				printf("%3d: %s ==> password: %s\n", x, apres.c_str(), avant.c_str());
			}
		}
	}
	return selected_vs_full;
}

// --- GET_INDEX ---
size_t get_index(size_t max_len, const LangStrings& loc) {
	std::string input;
	if (!std::getline(std::cin, input)) {
		return 0;
	}

	try {
		size_t index = std::stoul(input);
		if (index > max_len) {
			std::cout << replace(loc.err_index_too_big, "{1}", std::to_string(index)) << std::endl;
			return 0;
		}
		return index;
	} catch (...) {
		return 0;
	}
}

// --- FIND ---
void find(const std::string& ptrn, const AppData& data) {
	std::cout << "----------------" << std::endl;
	std::vector<size_t> trouve = scan(ptrn, data.line_vec);
	
	if (trouve.empty()) {
		std::cout << "\t------ " << replace(data.locale.no_match, "{1}", ptrn) << std::endl;
		std::cout << "----------------" << std::endl;
	} else {
		if (command_exists("pbcopy") || command_exists("xclip")) {
			std::cout << "----------------" << std::endl;
			std::cout << data.locale.index_to_clip << std::flush;

			size_t index = get_index(trouve.size(), data.locale);
			if (index > 0) {
				size_t real_idx = trouve[index - 1];
				size_t pos = data.line_vec[real_idx].find("∫∆∫");
				if (pos != std::string::npos) {
					std::string pw = data.line_vec[real_idx].substr(0, pos);
					send_to_clipboard(pw);
				}
			}
		}
	}
}

// --- DEL ---
bool del(const std::string& ptrn, AppData& data) {
	std::cout << "----------------" << std::endl;
	std::vector<size_t> trouve = scan(ptrn, data.line_vec);
	
	if (trouve.empty()) {
		std::cout << "\t------ " << replace(data.locale.no_match, "{1}", ptrn) << std::endl;
		std::cout << "----------------" << std::endl;
		return false;
	} else {
		std::cout << "----------------" << std::endl;
		std::cout << data.locale.index_to_del << std::flush;

		size_t index = get_index(trouve.size(), data.locale);
		if (index > 0) {
			size_t real_idx = trouve[index - 1];
			std::string ligne_a_supprimer = data.line_vec[real_idx];
			
			size_t pos = ligne_a_supprimer.find("∫∆∫");
			if (pos != std::string::npos) {
				std::string del_desc = ligne_a_supprimer.substr(pos + 9);
				
				// Suppression dans le vecteur original
				data.line_vec.erase(data.line_vec.begin() + real_idx);
				
				std::cout << replace(data.locale.del_success, "{1}", del_desc) << std::endl;
				return true;
			}
		}
	}
	return false;
}

} // namespace actions
