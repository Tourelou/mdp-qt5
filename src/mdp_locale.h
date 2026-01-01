#ifndef LOCALE_H
#define LOCALE_H

#include <string>
#include <cstdlib>

struct LangStrings {
	const char* err_opt_l_1fois;
	const char* err_opt_l_int;
	const char* err_opt_l_bound;
	const char* manque_args;
	const char* err_bad_arg;
	const char* err_valid_args;
	const char* err_cli;
	const char* err_which;
	const char* err_no_ssl;
	const char* err_file_is_dir;
	const char* err_cd_parent;
	const char* err_cd_execpath;
	const char* err_err;
	const char* err_keyboard;
	const char* err_index_too_big;
	const char* err_interne;
	const char* comm_mut_excl;
	const char* mdp_gen_str;
	const char* enter_encryp_pw;
	const char* ssh_no_gui;
	const char* gui_packed_labels;
	const char* find_header;
	const char* find_no_file;
	const char* no_match;
	const char* index_to_clip;
	const char* del_header;
	const char* del_no_file;
	const char* index_to_del;
	const char* del_success;
	const char* add_new_save;
	const char* usage;
	const char* options;
	const char* ver;
	const char* ver_desc;
};

// --- Help Texts ---

static const char* OPTIONS_FR = R"([-f <motif>|-d <motif>|-n <desc>|-a <desc> <password>|-g/--gui] [-l <longueur>] [fichier mdp]

Gestion des mots de passe dans un fichier crypté.

Arguments en position:
    [fichier mdp]     Fichier encrypté contenant les mots de passe. Défaut: mdp.bin.

en ligne de commande  fichier_mots_de_passe: Lu/sauvegardé dans le dossier de l'exécutable.
                      ./fichier_mots_de_passe: Lu/sauvegardé dans le dossier courrant.
                      /home/user/Documents/fichier_mots_de_passe: Lu/sauvegardé dans Documents.

Commandes: -- mutuellement exclusives
    -f/--find <motif>                      Cherche une entrée à partir d'un motif.
    -d/--del <motif>                       Supprime une entrée à partir d'un motif.
    -n/--new <description>                 Créé une nouvelle entrée à partir d'une description.
    -a/--add <description> <mot de passe>  Créé une nouvelle entrée manuellement.
    -g/--gui                               Lance l'interface graphique.

    -ver/--version  Affiche un version courte/longue selon.
    -h/--help       Montre l'usage/ce message d'aide et termine.

Option:
    -l/--long <longueur>    Nombre de caracrère du mot de passe à générer. Défaut 12.)";

static const char* OPTIONS_ES = R"([-f <patrón>|-d <patrón>|-n <desc>|-a <desc> <contraseña>|-g/--gui] [-l <longitud>] [archivo contras]

Gestión de contraseñas en un archivo encriptado.

Argumentos posicionales:
     [archivo contras]     Archivo encriptado que contiene las contraseñas. Predeterminado: mdp.bin.

en línea de comandos  archivo_contraseñas: Leído/guardado en la carpeta del ejecutable.
                      ./archivo_contraseñas: Leído/guardado en la carpeta actual.
                      /home/user/Documentos/archivo_contraseñas: Leído/guardado en Documentos.

Commandes: -- mutuamente excluyentes
    -f/--find <patrón>                     Busca una entrada usando un patrón.
    -d/--del <patrón>                      Elimina una entrée usando un patrón.
    -n/--new <descripción>                 Crea una nueva entrada a partir de una descripción.
    -a/--add <descripción> <contraseña>    Crea una nueva entrada manualmente.
    -g/--gui                               Inicia la interfaz gráfica.

    -ver/--version  Muestra una versión corta/larga.
    -h/--help       Muestra el uso/este mensaje de ayuda y termina.

Opción:
    -l/--long <longitud>    Número de caracteres de la contraseña a generar. Predeterminado 12.)";

static const char* OPTIONS_EN = R"([-f <pattern>|-d <pattern>|-n <desc>|-a <desc> <password>|-g//--gui] [-l <length>] [pwd file]

Password management in an encrypted file.

Positional Arguments:
    [pwd file]      Encrypted file containing passwords. Default: mdp.bin.

In command line     password_file: Read/saved in the executable's directory.
                    ./password_file: Read/saved in the current directory.
                    /home/user/Documents/password_file: Read/saved in Documents.

Commands: -- mutually exclusive
    -f/--find <pattern>                    Search for an entry based on a pattern.
    -d/--del <pattern>                     Delete an entry based on a pattern.
    -n/--new <description>                 Create a new entry based on a description.
    -a/--add <description> <password>      Create a new entry manually.
    -g/--gui                               Launch the graphical user interface.

    -ver/--version  Display a short/long version accordingly.
    -h/--help       Show usage/this help message and exit.

Option:
    -l/--long <length>      Number of characters for the password to generate. Default 12.)";

// --- Languages Data ---

static const LangStrings LANG_FR = {
	"L'option -l/--long ne peut être spécifiée qu'une seule fois.",
	"La longueur doit être un nombre entier valide.",
	"La longueur doit être comprise entre 8 et 32 caractères.",
	"Arguments nécessaire manquant !!",
	"Argument non reconnu ou mal placé",
	"La ligne de commande doit commencer par une option valide:\n\
        ==> (-f/--find, -d/--del, -a/--add, -n/--new, -g/--gui ou -l/--long) ou être vide.",
	"Erreur de ligne de commande",
	"Erreur de la command which.",
	"La commande 'openssl' est inaccessible.",
	"Erreur: le fichier proposé est un répertoire.",
	"Erreur: Ne peux 'chdir' vers le dossier parent.",
	"Erreur: Ne peux 'chdir' vers le dossier de l'exécutable.",
	"Erreur:",
	"Erreur lors de la saisi au clavier.",
	"Erreur : '{1}' est plus grand que le nombre d'entrée.",
	"Erreur interne: Commande non définie.",
	"Les commandes sont mutuellement exclusives.",
	"Mot de passe généré:",
	"Entrez le mot de passe d'encryption : ",
	"Interface graphique non disponible en mode SSH.",
	"Motif|ESC pour vider|Insensible à la case|==> Presse-Papier|Édition|Insertion|Remplacement|Description|Mot de passe",
	"Tentative de trouver le motif '{1}' dans le fichier '{2}'.",
	"Le fichier '{1}' n'existe pas. Pas de recherche possible.",
	"Rien trouvé pour le motif '{1}'",
	"Quelle entrée ira vers le presse-papier ? ",
	"Recherche du motif '{1}' dans '{2}' pour suppression.",
	"Le fichier '{1}' n'existe pas. Pas de suppresion possible.",
	"Quelle entrée désirez-vous supprimer ? ",
	"-- {1} -- Supprimé avec succès.",
	"--- Sauvegarde de '{1}' dans le fichier : '{2}'",
	"[-f <motif>|-d <motif>|-n <desc>|-a <desc> <password>|-g/--gui] [-l <longueur>] [fichier mdp]",
	OPTIONS_FR,
	"version",
	"Gestion de mots de passe en CLI, version"
};

static const LangStrings LANG_ES = {
	"La opción -l/--long solo se puede especificar una vez.",
	"La longitud debe ser un número entero válido.",
	"La longitud debe estar entre 8 y 32 caracteres.",
	"Argumentos necesarios faltantes !!",
	"Argumento no reconocido o mal colocado",
	"La línea de comandos debe comenzar con una opción válida:\n\
        ==> (-f/--find, -d/--del, -a/--add, -n/--new, -g/--gui o -l/--long) o estar vacía.",
	"Error de línea de comandos",
	"Error del comando 'which'.",
	"El comando 'openssl' es inaccesible.",
	"Error: el archivo propuesto es un directorio.",
	"Error: No se puede 'chdir' al directorio padre.",
	"Error: No se puede 'chdir' al directorio del ejecutable.",
	"Error:",
	"Error durante la entrada por teclado.",
	"Error: '{1}' es mayor que el número de entradas.",
	"Error interno: Comando no definido.",
	"Los comandos son mutuamente excluyentes.",
	"Contraseña generada:",
	"Ingrese la contraseña de cifrado: ",
	"Interfaz gráfica no disponible en modo SSH.",
	"Patrón|ESC para limpiar|Insensible a mayúsculas|==> Portapapeles|Edición|Inserción|Reemplazar|Descripción|Contraseña",
	"Intentando buscar el patrón '{1}' en el archivo '{2}'.",
	"El archivo '{1}' no existe. Búsqueda no posible.",
	"No se encontró nada para el patrón '{1}'",
	"¿Qué entrada desea copiar al portapapeles? ",
	"Buscando el patrón '{1}' en '{2}' para su eliminación.",
	"El archivo '{1}' no existe. No es posible realizar la eliminación.",
	"¿Qué entrada desea eliminar? ",
	"-- {1} -- Eliminado con éxito.",
	"--- Guardando '{1}' en el archivo: '{2}'",
	"[-f <patrón>|-d <patrón>|-n <desc>|-a <desc> <contraseña>|-g/--gui] [-l <longitud>] [archivo contras]",
	OPTIONS_ES,
	"versión",
	"Gestión de contraseñas en CLI, versión"
};

static const LangStrings LANG_EN = {
	"The -l/--long option can only be specified once.",
	"The length must be a valid integer.",
	"The length must be between 8 and 32 characters.",
	"Missing required arguments !!",
	"Unrecognized or misplaced argument",
	"The command line must start with a valid option:\n\
        ==> (-f/--find, -d/--del, -a/--add, -n/--new, -g/--gui or -l/--long) or be empty.",
	"Command line error",
	"Error with the 'which' command.",
	"The 'openssl' command is inaccessible.",
	"Error: the proposed file is a directory.",
	"Error: Cannot 'chdir' to the parent directory.",
	"Error: Cannot 'chdir' to the executable's directory.",
	"Error:",
	"Error during keyboard input.",
	"Error: '{1}' is greater than the number of entries.",
	"Internal error: Command not defined.",
	"Commands are mutually exclusive.",
	"Generated password:",
	"Enter the encryption password: ",
	"Graphical interface not available in SSH mode.",
	"Pattern|ESC to clear|Case insensitive|==> Clipboard|Edit|Insert|Replace|Description|Password",
	"Attempting to find the pattern '{1}' in file '{2}'.",
	"File '{1}' does not exist. Search not possible.",
	"No matches found for pattern '{1}'",
	"Which entry should go to the clipboard? ",
	"Searching for pattern '{1}' in '{2}' for deletion.",
	"The file '{1}' does not exist. Deletion is not possible.",
	"Which entry do you want to delete? ",
	"-- {1} -- Successfully deleted.",
	"--- Saving '{1}' to file: '{2}'",
	"[-f <pattern>|-d <pattern>|-n <desc>|-a <desc> <password>|-g/--gui] [-l <length>] [pwd file]",
	OPTIONS_EN,
	"version",
	"CLI password management, version"
};

// --- Detection Logic ---

inline std::string get_system_lang() {
	const char* env_list[] = {"LC_ALL", "LANG", "LANGUAGE"};
	std::string raw_lang = "en";
	for (const char* env_name : env_list) {
		char* val = std::getenv(env_name);
		if (val && val[0] != '\0') {
			raw_lang = val;
			break;
		}
	}
	size_t underscore_pos = raw_lang.find('_');
	if (underscore_pos != std::string::npos) return raw_lang.substr(0, underscore_pos);
	return raw_lang;
}

inline LangStrings set_lang_vec() {
	std::string lang = get_system_lang();
	if (lang == "fr") return LANG_FR;
	if (lang == "es") return LANG_ES;
	return LANG_EN;
}

#endif // LOCALE_H
