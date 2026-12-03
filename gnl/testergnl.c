#include <fcntl.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include "get_next_line.h"

#define TMP "gnl_tmp.txt"
#define TIMEOUT 10

static int	g_total;
static int	g_ko;

/* Affiche une chaine en rendant visibles les \n, tronquee si trop longue */
static void	show(const char *s)
{
	size_t	i;

	if (!s)
	{
		printf("NULL\n");
		return ;
	}
	putchar('"');
	i = 0;
	while (s[i] && i < 60)
	{
		if (s[i] == '\n')
			printf("\\n");
		else
			putchar(s[i]);
		i++;
	}
	printf("%s\" (len %zu)\n", s[i] ? "..." : "", strlen(s));
}

/* Compare get_next_line avec getline (libc), ligne par ligne */
static int	compare(const char *path)
{
	FILE	*ref;
	int		fd;
	char	*exp;
	char	*got;
	size_t	cap;
	ssize_t	len;
	int		line;
	int		ok;

	ref = fopen(path, "r");
	fd = open(path, O_RDONLY);
	if (!ref || fd < 0)
	{
		perror(path);
		if (ref)
			fclose(ref);
		if (fd >= 0)
			close(fd);
		return (0);
	}
	exp = NULL;
	cap = 0;
	line = 0;
	ok = 1;
	while (ok)
	{
		len = getline(&exp, &cap, ref);
		got = get_next_line(fd);
		line++;
		if (len < 0)
			break ;
		if (!got || strlen(got) != (size_t)len || memcmp(got, exp, len))
		{
			printf("\n  ligne %d\n  attendu : ", line);
			show(exp);
			printf("  obtenu  : ");
			show(got);
			ok = 0;
		}
		free(got);
	}
	if (ok && got)
	{
		printf("\n  apres la derniere ligne, attendu NULL, obtenu : ");
		show(got);
		free(got);
		ok = 0;
	}
	if (ok)
	{
		got = get_next_line(fd);
		if (got)
		{
			printf("\n  un appel apres la fin doit encore renvoyer NULL\n");
			free(got);
			ok = 0;
		}
	}
	free(exp);
	fclose(ref);
	close(fd);
	return (ok);
}

static int	bad_fd(const char *what)
{
	int		fd;
	char	*got;

	if (!strcmp(what, "fd -1"))
		fd = -1;
	else if (!strcmp(what, "fd jamais ouvert"))
		fd = 1000;
	else if (!strcmp(what, "fd ferme"))
	{
		fd = open("/dev/null", O_RDONLY);
		close(fd);
	}
	else
		fd = open(".", O_RDONLY);
	got = get_next_line(fd);
	if (fd >= 0)
		close(fd);
	if (!got)
		return (1);
	printf("\n  attendu NULL, obtenu : ");
	show(got);
	free(got);
	return (0);
}

/* Chaque test tourne dans son propre processus : un crash n'arrete pas la suite */
static void	run(const char *name, int (*test)(const char *), const char *arg)
{
	pid_t	pid;
	int		status;
	int		ok;

	printf("%-28s ", name);
	fflush(stdout);
	pid = fork();
	if (pid < 0)
	{
		perror("fork");
		exit(1);
	}
	if (pid == 0)
	{
		alarm(TIMEOUT);
		ok = test(arg);
		fflush(stdout);
		exit(!ok);
	}
	waitpid(pid, &status, 0);
	g_total++;
	if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
		printf("OK\n");
	else
	{
		g_ko++;
		if (WIFSIGNALED(status) && WTERMSIG(status) == SIGALRM)
			printf("KO (timeout : boucle infinie ?)\n");
		else if (WIFSIGNALED(status))
			printf("KO (crash, signal %d)\n", WTERMSIG(status));
		else
			printf("  -> KO\n");
	}
}

static void	run_content(const char *name, const char *content)
{
	FILE	*f;

	f = fopen(TMP, "w");
	if (!f)
	{
		perror(TMP);
		exit(1);
	}
	fputs(content, f);
	fclose(f);
	run(name, compare, TMP);
}

static void	run_long(const char *name, size_t n)
{
	char	*s;

	s = malloc(n + 6);
	if (!s)
		exit(1);
	memset(s, 'a', n);
	strcpy(s + n, "\nfin\n");
	run_content(name, s);
	free(s);
}

/* Mode manuel : ./tester -  (Ctrl+D pour terminer) */
static void	read_stdin(void)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		printf("-> ");
		show(line);
		fflush(stdout);
		free(line);
		line = get_next_line(0);
	}
	printf("-> NULL\n");
}

int	main(int argc, char **argv)
{
	int	i;

	if (argc == 2 && !strcmp(argv[1], "-"))
	{
		read_stdin();
		return (0);
	}
	if (argc > 1)
	{
		i = 0;
		while (++i < argc)
			run(argv[i], compare, argv[i]);
	}
	else
	{
		run("test.txt", compare, "test.txt");
		run_content("fichier vide", "");
		run_content("un seul \\n", "\n");
		run_content("que des \\n", "\n\n\n\n\n");
		run_content("un caractere sans \\n", "a");
		run_content("une ligne sans \\n", "Hello");
		run_content("une ligne avec \\n", "Hello\n");
		run_content("41 caracteres + \\n",
			"01234567890123456789012345678901234567890\n");
		run_content("42 caracteres",
			"012345678901234567890123456789012345678901");
		run_long("ligne de 10000", 10000);
		run("fd -1", bad_fd, "fd -1");
		run("fd jamais ouvert", bad_fd, "fd jamais ouvert");
		run("fd ferme", bad_fd, "fd ferme");
		run("fd sur un dossier", bad_fd, "dossier");
		unlink(TMP);
	}
	printf("\n%d/%d OK\n", g_total - g_ko, g_total);
	return (g_ko != 0);
}