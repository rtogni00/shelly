#include "shelly.h"

/**
   startsWithForwardSlash - Checks if file starts with "/" (and thus is an
   absolute path)
   @str: The filename to be checked

   Return: 0 if it does, 1 otherwise
 */

int startsWithForwardSlash(const char *str) {
	if (str != NULL || str[0] == '/') {
		return 1;
	}
	return 0;
}

/**
   get_file_loc - Get the executable path of file
   @path: Full path variable
   @file_name: The executable file

   Return: Full path to the executable file
 */

char *get_file_loc(char *path, char *file_name) {
	char *path_copy;
	char *token;
	struct stat file_path; // struct used by stat
	char *path_buffer = NULL; // used to store absolute path

	path_copy = strdup(path);
	token = strtok(path_copy, ":");
	// getenv("PATH") gives a pointer to the actual environmente variable in
	// memory that belongs to the process and potentially to other programs.
	// Not using a copy would result in the variable being corrupted
	
	while(token) {
		if (path_buffer) {
			free(path_buffer);
			path_buffer = NULL;
		}
		path_buffer = malloc(strlen(token) + strlen(file_name) + 2);
		// path_buffer needs the length of the token (e.g. /usr/bin), the
		// length of the file_name (e.g. ls), and then 2 because we need
		// a '/' and a '\0'
		if (!path_buffer) {
			perror("Error: malloc failed");
			exit(-1);
		}

		// build absolute path
		strcpy(path_buffer, token);
		strcat(path_buffer, "/");
		strcat(path_buffer, file_name);
		strcat(path_buffer, "\0");

		if (stat(path_buffer, &file_path) == 0 &&
			access(path_buffer, X_OK) == 0) {
			free(path_copy);
			return (path_buffer);
		}
		token = strtok(NULL, ":");
	}
	free(path_copy);
	if (path_buffer) {
		free(path_buffer);
	}
	return NULL;
}

/**
   get_file_path - Get the full path of the file
   @file_name: File (e.g., ls)

   Return: absolute path of the specified file
 */

char *get_file_path(char *file_name) {
	char *full_path;
	
	if (startsWithForwardSlash(file_name) &&
		access(file_name, X_OK) == 0) {
		return strdup(file_name);
	}
	
	char *path = getenv("PATH");
	if (!path) {
		perror("Path not found");
		return NULL;
	}
	// $PATH looks something like this: /usr/local/bin:/usr/bin:/usr/sbin
	// we need to tokenize it
	
	full_path = get_file_loc(path, file_name);

	return full_path;
}

