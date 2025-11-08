/*
 *  * Name: Aruthra Sathish Kumar
 *   * G-number: G01514430
 *    * Assignment 6: Custom System Function Implementation
 *     */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/types.h>
#include <termios.h>

/**
 *  * Custom system function implementation
 *   * @param comm The command string to execute
 *    * @return The exit status of the child process
 *     */

int cs531_system(const char *comm) {
	if (comm == NULL) {
		fprintf(stderr, "No command provided.\n");
		return -1;
	}

	pid_t pid;
	int status;

	// Save original signal handlers using sigaction
	struct sigaction sa_ignore, sa_oldint, sa_oldquit, sa_oldterm, sa_oldstop;
	sa_ignore.sa_handler = SIG_IGN;
	sigemptyset(&sa_ignore.sa_mask);
	sa_ignore.sa_flags = 0;
	// Parent ignores SIGINT before forking
	sigaction(SIGINT, &sa_ignore, &sa_oldint);
	sigaction(SIGQUIT, &sa_ignore, &sa_oldquit);
	sigaction(SIGTERM, &sa_ignore, &sa_oldterm);
	sigaction(SIGSTOP, &sa_ignore, &sa_oldstop);
	

	// Fork the process
	if ((pid = fork()) < 0) {
		perror("fork failed");
		// Restore signals before returning
		sigaction(SIGINT, &sa_oldint, NULL);
		sigaction(SIGQUIT, &sa_oldquit, NULL);
		sigaction(SIGTERM, &sa_oldterm, NULL);
		sigaction(SIGSTOP, &sa_oldstop, NULL);
		return -1;
	}
	else if (pid == 0) { // Child process
		// Create new process group
		setpgid(0, 0);

		if (isatty(STDIN_FILENO)) {
			tcsetpgrp(STDIN_FILENO, getpid());
		}

		// Redirect stderr to a file
		int err_fd = open("cs531_err.log", O_WRONLY|O_CREAT|O_TRUNC, 0644);
		if (err_fd >= 0) {
			dup2(err_fd, STDERR_FILENO);
			close(err_fd);
		}
		int tty_fd = open("/dev/tty", O_WRONLY);
		if (tty_fd >= 0) {
			dup2(tty_fd, STDOUT_FILENO);
			close(tty_fd);
		}

		// Restore default signal handlers
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		signal(SIGTERM, SIG_DFL);
		signal(SIGSTOP, SIG_DFL);

		// Execute the command using shell
		execlp("/bin/sh", "sh", "-c", comm, (char *)0);

		// If we get here, execlp failed
		perror("execlp failed");
		_exit(127);
	}
	else { // Parent process
		setpgid(pid, pid);

		// Ignore TTY stop signals to prevent parent from being stopped
		struct sigaction sa_ignore_tty;
		sa_ignore_tty.sa_handler = SIG_IGN;
		sigemptyset(&sa_ignore_tty.sa_mask);
		sa_ignore_tty.sa_flags = 0;
		sigaction(SIGTTOU, &sa_ignore_tty, NULL);
		sigaction(SIGTTIN, &sa_ignore_tty, NULL);
		sigaction(SIGTSTP, &sa_ignore_tty, NULL);

		// Put child in foreground if running interactively
		if (isatty(STDIN_FILENO)) {
			tcsetpgrp(STDIN_FILENO, pid);
		}

		// Loop and wait for the child process status
		do {
			pid_t w = waitpid(pid, &status, WUNTRACED | WCONTINUED);
			if (w == -1) {
				perror("waitpid failed");
				break;
			}

			if (WIFEXITED(status)) {
				printf("Child exited with status %d\n", WEXITSTATUS(status));
			}
			else if (WIFSIGNALED(status)) {
				printf("Child killed by signal %d\n", WTERMSIG(status));
				if (WTERMSIG(status) == SIGKILL) {
					printf("(Signal SIGKILL cannot be caught or ignored)\n");
				}
			}
			else if (WIFSTOPPED(status)) {
				printf("Child stopped by signal %d\n", WSTOPSIG(status));
			}
			else if (WIFCONTINUED(status)) {
				printf("Child continued\n");
			}
		}
		while (!WIFEXITED(status) && !WIFSIGNALED(status));
		

		// Restore terminal control
		if (isatty(STDIN_FILENO)) {
			tcsetpgrp(STDIN_FILENO, getpgrp());
		}

		printf("Parent process is sleeping...\n");
		sleep(1);
	}

	Restore_signals:
		// Restore original signal handlers
		sigaction(SIGINT, &sa_oldint, NULL);
		sigaction(SIGQUIT, &sa_oldquit, NULL);
		sigaction(SIGTERM, &sa_oldterm, NULL);
		sigaction(SIGSTOP, &sa_oldstop, NULL);

		return status;
}


/**
 *  * Main driver function
 *   * @param argc Argument count
 *    * @param argv Argument vector
 *     * @return Program exit status
 *      */

int main(int argc, char *argv[]) {
	if (argc < 2) {
		fprintf(stderr, "Usage: %s \"<command>\"\n", argv[0]);
		return 1;
	}

	printf("Executing: %s\n", argv[1]);
	int status = cs531_system(argv[1]);

	return WEXITSTATUS(status);
}
			
