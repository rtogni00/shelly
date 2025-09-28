#include "shelly.h"

int main(int argc, char **argv) {

	(void) argc, (void) argv; // silence "unused parameter" warnings
	char *buf = NULL;
	size_t dim = 0; // buffer capacity (updated by getline if needed)
	ssize_t nread; // actual number of chars currently stored in the buffer
	pid_t child_pid;
	int status;

	char *token;
	char **array = NULL;
	int i;
	char *path = NULL;

	while (1) {

		int is_terminal = isatty(STDIN_FILENO);
		DBG_PRINT("isatty returned: %d\n", is_terminal);
		
		if (is_terminal) {
			write(1, "mysh> ", 6); // same as printf but avoid flushing issues
		}
		nread = getline(&buf, &dim, stdin);
		if (nread == -1) {
			/* perror("Exiting shell"); */
			/* exit(1); */
			break;
		}

		DBG_PRINT("Read %zd characters, buffer capacity: %zu\n", nread, dim);
		DBG_PRINT("Buffer content: %s", buf);

		// Parse input
		token = strtok(buf, " \t\n"); // seplit on spaces, tabs, or newline
		array = malloc(sizeof(char *) * 1024);
		if (!array) {
			perror("malloc failed");
			goto cleanup; // we initialised path to NULL, and free(NULL) is safe
		}

		i = 0;
		while(token) {
			array[i] = token;
			token = strtok(NULL, " \t\n"); // see strtok documentation
			i++;
		}
		array[i] = NULL; // due to execve

		if (i == 0) { // no tokens found, user pressed ENTER
			free(array);
			array = NULL;
			continue;
		}

		path = get_file_path(array[0]); // get command's absolute path
		if (!path) {
			printf("Command not found: %s\n", array[0]);
			free(array);
			array = NULL;
			continue;
		}
			
		child_pid = fork();
		if (child_pid == -1) {
			perror("Failed to create");
			goto cleanup;
			/* free(path); */
			/* free(array); */
			/* exit(1); */
		}

		if (child_pid == 0) { // child code
			/* DBG_PRINT("PID: [%d], PPID: [%d]\n", getpid(), getppid()); */
			if (execve(path, array, NULL) == -1) {
				perror("Could not execute");
				exit(1);
			}
			exit(0); // no zombies here
		} else {
			wait(&status); // stuck here until child exits
			free(path);
			path = NULL;
			free(array);
			array = NULL;
		}

	}

cleanup:
	free(buf);
	free(path);
	free(array);
	return 0;
}
