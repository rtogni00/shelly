#include "shelly.h"

int main(int argc, char **argv) {

	(void) argc, (void) argv; // silence "unused parameter" warnings
	char *buf = NULL;
	size_t dim = 0; // buffer capacity (updated by getline if needed)
	ssize_t nread; // actual number of chars currently stored in the buffer
	pid_t child_pid;
	int status;

	char *token;
	char **array;
	int i;

	while (1) {

		write(1, "mysh> ", 6); // same as printf but avoid flushing issues
		nread = getline(&buf, &dim, stdin);
		if (nread == -1) {
			perror("Exiting shell");
			exit(1);
		}

		DBG_PRINT("Read %zd characters, buffer capacity: %zu\n", nread, dim);
		DBG_PRINT("Buffer content: %s", buf);

		token = strtok(buf, " \t\n"); // seplit on spaces, tabs, or newline
		array = malloc(sizeof(char *) * 1024);
		i = 0;
		while(token) {
			array[i] = token;
			token = strtok(NULL, " \t\n"); // see strtok documentation
			i++;
		}
		array[i] = NULL; // due to execve
			
		child_pid = fork();
		if (child_pid == -1) {
			perror("Failed to create");
			exit(1);
		}

		if (child_pid == 0) { // child code
			/* DBG_PRINT("PID: [%d], PPID: [%d]\n", getpid(), getppid()); */
			if (execve(array[0], array, NULL) == -1) {
				perror("Could not execute");
				exit(1);
			}
			exit(0);
		} else {
			wait(&status); // stuck here until child exits
		}

	}
	free(buf);
	free(array);
	return 0;
}
