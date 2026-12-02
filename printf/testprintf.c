/* ************************************************************************** */
/*                                                                            */
/*   testprintf.c  -  testeur pour ft_printf (partie obligatoire)             */
/*                                                                            */
/*   Compare ft_printf avec le vrai printf, test par test :                   */
/*     - le texte écrit sur la sortie standard (octet par octet, NUL inclus)  */
/*     - la valeur de retour                                                  */
/*   Chaque appel tourne dans un processus séparé : un segfault ou une boucle */
/*   infinie dans ton code donne un KO, sans arrêter les autres tests.        */
/*                                                                            */
/*   Conversions du sujet : c s p d i u x X %                                 */
/*                                                                            */
/*   Compilation (ton ft_printf.c contient encore un main) :                  */
/*     cc -w -c -Dmain=old_main ft_printf.c -o ft_printf.o                    */
/*     cc -w testprintf.c ft_printf.o -o testprintf                           */
/*                                                                            */
/*   Compilation avec ta libftprintf.a :                                      */
/*     make && cc -w testprintf.c -L. -lftprintf -o testprintf                */
/*                                                                            */
/*   Utilisation :                                                            */
/*     ./testprintf        tous les tests (OK et KO)                          */
/*     ./testprintf -q     seulement les KO et le résumé                      */
/*                                                                            */
/*   Ce fichier est un outil perso : ne le rends pas avec ton projet.         */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <signal.h>
#include <stdint.h>
#include <sys/wait.h>

#ifdef __has_include
# if __has_include("ft_printf.h")
#  include "ft_printf.h"
#  define HAVE_FT_PRINTF_H
# endif
#endif
#ifndef HAVE_FT_PRINTF_H
int	ft_printf(const char *format, ...);
#endif

/* ------------------------------------------------------------------------- */
/*  Couleurs (désactivées si la sortie n'est pas un terminal)                */
/* ------------------------------------------------------------------------- */

static const char	*RST = "";
static const char	*GRN = "";
static const char	*RED = "";
static const char	*YEL = "";
static const char	*DIM = "";
static const char	*BLD = "";
static const char	*CYN = "";

static void	init_colors(void)
{
	if ((isatty(STDOUT_FILENO) && !getenv("NO_COLOR")) || getenv("FORCE_COLOR"))
	{
		RST = "\033[0m";
		GRN = "\033[32m";
		RED = "\033[31m";
		YEL = "\033[33m";
		DIM = "\033[2m";
		BLD = "\033[1m";
		CYN = "\033[36m";
	}
}

/* ------------------------------------------------------------------------- */
/*  Capture : lance un appel dans un fils et récupère sa sortie + son retour */
/* ------------------------------------------------------------------------- */

#define BUF 16384

typedef struct s_cap
{
	char	out[BUF];
	size_t	len;
	int		truncated;
	int		ret;
	int		has_ret;
	int		sig;
	int		po[2];
	int		pr[2];
	pid_t	pid;
}	t_cap;

/* Renvoie 1 dans le fils (il doit faire l'appel), 0 dans le père. */
static int	cap_begin(t_cap *c)
{
	memset(c, 0, sizeof(*c));
	fflush(stdout);
	if (pipe(c->po) < 0 || pipe(c->pr) < 0)
	{
		perror("pipe");
		exit(2);
	}
	c->pid = fork();
	if (c->pid < 0)
	{
		perror("fork");
		exit(2);
	}
	if (c->pid == 0)
	{
		close(c->po[0]);
		close(c->pr[0]);
		dup2(c->po[1], STDOUT_FILENO);
		close(c->po[1]);
		alarm(2);
		return (1);
	}
	close(c->po[1]);
	close(c->pr[1]);
	return (0);
}

static void	cap_child_end(t_cap *c, int ret)
{
	fflush(stdout);
	if (write(c->pr[1], &ret, sizeof(ret)) < 0)
		_exit(3);
	_exit(0);
}

static void	cap_collect(t_cap *c)
{
	char	chunk[1024];
	ssize_t	n;
	int		st;

	while ((n = read(c->po[0], chunk, sizeof(chunk))) > 0)
	{
		if (c->len + (size_t)n < BUF)
		{
			memcpy(c->out + c->len, chunk, (size_t)n);
			c->len += (size_t)n;
		}
		else
			c->truncated = 1;
	}
	c->has_ret = (read(c->pr[0], &c->ret, sizeof(int)) == (ssize_t)sizeof(int));
	close(c->po[0]);
	close(c->pr[0]);
	waitpid(c->pid, &st, 0);
	if (WIFSIGNALED(st))
		c->sig = WTERMSIG(st);
}

#define CAP(c, CALL) \
	do { \
		if (cap_begin(&(c))) \
		{ \
			int r_ = (CALL); \
			cap_child_end(&(c), r_); \
		} \
		else \
			cap_collect(&(c)); \
	} while (0)

/* ------------------------------------------------------------------------- */
/*  Compteurs et sections                                                    */
/* ------------------------------------------------------------------------- */

#define MAX_SEC 32

static int			g_quiet = 0;
static int			g_ok = 0;
static int			g_ko = 0;
static int			g_nsec = 0;
static int			g_cur = -1;
static const char	*g_sec_name[MAX_SEC];
static int			g_sec_ok[MAX_SEC];
static int			g_sec_ko[MAX_SEC];

/* Affiche name puis des espaces pour atteindre width colonnes (UTF-8 ok). */
static void	pad_name(const char *name, int width)
{
	int	cols;
	int	i;

	cols = 0;
	i = 0;
	while (name[i])
	{
		if (((unsigned char)name[i] & 0xC0) != 0x80)
			cols++;
		i++;
	}
	printf("%s", name);
	while (cols++ < width)
		printf(" ");
}

static void	section(const char *name)
{
	int	k;

	g_cur = g_nsec++;
	g_sec_name[g_cur] = name;
	g_sec_ok[g_cur] = 0;
	g_sec_ko[g_cur] = 0;
	if (g_quiet)
		return ;
	printf("\n%s%s  %s %s\n", BLD, CYN, name, RST);
	printf("%s  ", DIM);
	k = 0;
	while (k++ < 66)
		printf("─");
	printf("%s\n", RST);
}

/* Affiche une chaîne en rendant visibles \n, \t, \0 et les octets bizarres. */
static void	esc(const char *s, size_t n, char *dst, size_t max)
{
	size_t	i;
	size_t	o;
	char	tmp[8];
	size_t	l;

	o = 0;
	i = 0;
	while (i < n)
	{
		if (s[i] == '\n')
			strcpy(tmp, "\\n");
		else if (s[i] == '\t')
			strcpy(tmp, "\\t");
		else if (s[i] == '\0')
			strcpy(tmp, "\\0");
		else if (s[i] == '"')
			strcpy(tmp, "\\\"");
		else if (s[i] == '\\')
			strcpy(tmp, "\\\\");
		else if ((unsigned char)s[i] < 32 || (unsigned char)s[i] == 127)
			snprintf(tmp, sizeof(tmp), "\\x%02x", (unsigned char)s[i]);
		else
		{
			tmp[0] = s[i];
			tmp[1] = '\0';
		}
		l = strlen(tmp);
		if (o + l + 4 >= max)
		{
			strcpy(dst + o, "...");
			return ;
		}
		memcpy(dst + o, tmp, l);
		o += l;
		i++;
	}
	dst[o] = '\0';
}

static void	describe(const t_cap *c, const char *label)
{
	char	buf[256];

	if (c->sig == SIGALRM)
		printf("        %s : %sTIMEOUT (boucle infinie ?)%s\n", label, RED, RST);
	else if (c->sig == SIGSEGV || c->sig == SIGBUS)
		printf("        %s : %sCRASH (segfault)%s\n", label, RED, RST);
	else if (c->sig)
		printf("        %s : %stué par le signal %d%s\n", label, RED, c->sig, RST);
	else
	{
		esc(c->out, c->len, buf, sizeof(buf));
		printf("        %s : \"%s\"%s  %s(retour %d, %zu octets)%s\n", label,
			buf, c->truncated ? " [tronqué]" : "", DIM,
			c->has_ret ? c->ret : -999, c->len, RST);
	}
}

static void	report(const char *call, const t_cap *e, const t_cap *g)
{
	int		ok;
	char	shown[128];
	char	prev[128];

	ok = (e->sig == 0 && g->sig == 0 && g->has_ret && e->has_ret
			&& e->len == g->len && memcmp(e->out, g->out, e->len) == 0
			&& e->ret == g->ret);
	if (ok)
	{
		g_ok++;
		g_sec_ok[g_cur]++;
		if (g_quiet)
			return ;
		snprintf(shown, sizeof(shown), "%s", call);
		if (strlen(shown) > 44)
			strcpy(shown + 41, "...");
		esc(g->out, g->len, prev, 38);
		printf("  %s✔ OK%s  ", GRN, RST);
		pad_name(shown, 44);
		printf(" %s→ \"%s\"%s\n", DIM, prev, RST);
		return ;
	}
	g_ko++;
	g_sec_ko[g_cur]++;
	printf("  %s✘ KO%s  %s%s%s\n", RED, RST, BLD, call, RST);
	if (e->sig)
		printf("        %sle vrai printf a planté : test non portable%s\n",
			YEL, RST);
	describe(e, "attendu");
	describe(g, "obtenu ");
	if (!e->sig && !g->sig && e->len == g->len && !memcmp(e->out, g->out, e->len)
		&& e->ret != g->ret)
		printf("        %s=> le texte est bon mais la valeur de retour est "
			"fausse%s\n", YEL, RST);
}

#define T(...) \
	do { \
		t_cap e_; \
		t_cap g_; \
		CAP(e_, printf(__VA_ARGS__)); \
		CAP(g_, ft_printf(__VA_ARGS__)); \
		report(#__VA_ARGS__, &e_, &g_); \
	} while (0)

/* ------------------------------------------------------------------------- */
/*  Résumé                                                                   */
/* ------------------------------------------------------------------------- */

static void	bar(int ok, int total)
{
	int	width;
	int	filled;
	int	i;

	width = 20;
	filled = total ? (ok * width) / total : 0;
	if (ok == total)
		printf("%s", GRN);
	else if (ok == 0)
		printf("%s", RED);
	else
		printf("%s", YEL);
	i = 0;
	while (i < width)
	{
		printf("%s", i < filled ? "█" : "░");
		i++;
	}
	printf("%s", RST);
}

static void	summary(void)
{
	int	i;
	int	total;
	int	pct;

	printf("\n%s╔══════════════════════════════════════════════════════════════╗"
		"%s\n", BLD, RST);
	printf("%s║                           RÉSUMÉ                             ║"
		"%s\n", BLD, RST);
	printf("%s╚══════════════════════════════════════════════════════════════╝"
		"%s\n\n", BLD, RST);
	i = 0;
	while (i < g_nsec)
	{
		total = g_sec_ok[i] + g_sec_ko[i];
		printf("  ");
		pad_name(g_sec_name[i], 34);
		printf(" ");
		bar(g_sec_ok[i], total);
		printf("  %s%2d/%-2d%s", g_sec_ko[i] ? RED : GRN, g_sec_ok[i], total,
			RST);
		if (g_sec_ko[i])
			printf("  %s(%d KO)%s", RED, g_sec_ko[i], RST);
		printf("\n");
		i++;
	}
	total = g_ok + g_ko;
	pct = total ? (100 * g_ok) / total : 0;
	printf("\n  %s──────────────────────────────────────────────────────────%s\n",
		DIM, RST);
	printf("  %sTOTAL%s   %s✔ %d OK%s    %s✘ %d KO%s    %s%d tests, %d %%%s\n\n",
		BLD, RST, GRN, g_ok, RST, g_ko ? RED : DIM, g_ko, RST, DIM, total, pct,
		RST);
	if (g_ko == 0)
		printf("  %s%sTout est OK : partie obligatoire au point sur ces "
			"tests.%s\n\n", BLD, GRN, RST);
	else
		printf("  %sRegarde les KO plus haut : « attendu » est ce que fait le "
			"vrai printf.%s\n\n", YEL, RST);
}

/* ------------------------------------------------------------------------- */
/*  Les tests                                                                */
/* ------------------------------------------------------------------------- */

static int	g_global = 1234;

int	main(int argc, char **argv)
{
	static char	longstr[3001];
	int			n;
	size_t		i;

	n = 42;
	i = 0;
	while (i < 3000)
	{
		longstr[i] = 'a' + (char)(i % 26);
		i++;
	}
	longstr[3000] = '\0';
	if (argc > 1 && !strcmp(argv[1], "-q"))
		g_quiet = 1;
	init_colors();
	if (!g_quiet)
	{
		printf("\n%s%s  ft_printf : testeur (c s p d i u x X %%)%s\n", BLD, CYN,
			RST);
		printf("%s  chaque ligne compare le texte écrit ET la valeur de "
			"retour%s\n", DIM, RST);
	}

	section("Texte sans conversion");
	T("");
	T("hello");
	T("hello world\n");
	T("a\tb\nc");
	T("   espaces   autour   ");
	T("héllo wörld");
	T("0123456789");

	section("%c  caractère");
	T("%c", 'a');
	T("%c", 'Z');
	T("%c", '0');
	T("%c", ' ');
	T("%c", '\n');
	T("%c", '\t');
	T("%c", 127);
	T("%c", 0);
	T("%c", 65 + 256);
	T("[%c]", 'x');
	T("%c%c%c", 'a', 'b', 'c');
	T("%c %c %c", '4', '2', '!');
	T("avant %c apres", 'X');
	T("%c%c", 0, 'a');
	T("%c%c%c%c%c%c", 'l', 'u', 'k', 'a', '4', '2');

	section("%s  chaîne");
	T("%s", "abc");
	T("%s", "");
	T("%s", "hello world");
	T("%s", "  espaces  ");
	T("%s", "ligne1\nligne2");
	T("%s", "%d");
	T("%s", "%%");
	T("[%s]", "x");
	T("%s%s", "a", "b");
	T("%s %s %s", "un", "deux", "trois");
	T("je m'appelle %s", "Luka");
	T("%s est a %s", "Lyon", "42");
	T("%s%s%s%s", "a", "", "c", "");
	T("%s", longstr);

	section("%d  entier signé");
	T("%d", 0);
	T("%d", 1);
	T("%d", -1);
	T("%d", 9);
	T("%d", 10);
	T("%d", 42);
	T("%d", -42);
	T("%d", 100);
	T("%d", 1000000);
	T("%d", -1000000);
	T("%d", INT_MAX);
	T("%d", INT_MIN);
	T("%d", INT_MIN + 1);
	T("%d", INT_MAX - 1);
	T("%d%d", 1, 2);
	T("%d %d", 1, 2);
	T("%d%d%d", 1, 2, 3);
	T("a%db", 5);
	T("x%dy%dz", 1, 2);
	T("texte avant %d", 42);
	T("%d texte apres", 42);
	T("%d\n", 42);
	T("%d, %d, %d, %d, %d", 1, 2, 3, 4, 5);

	section("%i  entier signé");
	T("%i", 0);
	T("%i", 7);
	T("%i", -7);
	T("%i", 42);
	T("%i", -42);
	T("%i", INT_MAX);
	T("%i", INT_MIN);
	T("%i%i", 1, 2);
	T("[%i]", 123);
	T("%d et %i", 5, 5);

	section("%u  entier non signé");
	T("%u", 0);
	T("%u", 1);
	T("%u", 9);
	T("%u", 10);
	T("%u", 42);
	T("%u", UINT_MAX);
	T("%u", -1);
	T("%u", INT_MAX);
	T("%u", INT_MIN);
	T("%u", 3000000000u);
	T("%u%u", 1u, 2u);
	T("x%uy", 5u);
	T("je suis %u c%cook ", -1, 'o');

	section("%x  hexadécimal minuscule");
	T("%x", 0);
	T("%x", 1);
	T("%x", 9);
	T("%x", 10);
	T("%x", 15);
	T("%x", 16);
	T("%x", 255);
	T("%x", 256);
	T("%x", 4096);
	T("%x", 48879);
	T("%x", UINT_MAX);
	T("%x", -1);
	T("%x", INT_MIN);
	T("%x", INT_MAX);
	T("%x%x", 10, 11);
	T("0x%x", 255);

	section("%X  hexadécimal majuscule");
	T("%X", 0);
	T("%X", 9);
	T("%X", 10);
	T("%X", 15);
	T("%X", 255);
	T("%X", 4096);
	T("%X", 48879);
	T("%X", 3735928559u);
	T("%X", UINT_MAX);
	T("%X", -1);
	T("%X", INT_MIN);
	T("%x %X", 255, 255);
	T("%X%X", 171, 205);

	section("%p  pointeur");
	T("%p", (void *)&n);
	T("%p", (void *)&g_global);
	T("%p", (void *)longstr);
	T("%p", (void *)main);
	T("%p", (void *)1);
	T("%p", (void *)16);
	T("%p", (void *)0x1234);
	T("%p", (void *)0xdeadbeef);
	T("%p", (void *)INTPTR_MAX);
	T("%p", (void *)UINTPTR_MAX);
	T("%p", (void *)-1);
	T("[%p]", (void *)&n);
	T("%p %p", (void *)&n, (void *)&g_global);
	T("%p%p", (void *)1, (void *)2);
	T("adresse : %p", (void *)&n);

	section("%%  pourcent");
	T("%%");
	T("100%%");
	T("%%%%");
	T("%%%%%%");
	T("%%d");
	T("%%s");
	T("%%%%d");
	T("%d%%", 50);
	T("%%%d", 50);
	T("%%%d%%", 50);
	T("%c%%%c", 'a', 'b');
	T("%s%%", "abc");
	T("a%%b%%c");
	T("%% %% %%");
	T("100%% sur %d%%", 100);

	section("Mélanges de conversions");
	T("%c %s %p %d %i %u %x %X %%", 'a', "str", (void *)&n, -42, 42, 3000000000u,
		255, 255);
	T("%d %s %c", 42, "Lyon", '!');
	T("%s%d%s", "a", 1, "b");
	T("%c%d%c%d", 'a', 1, 'b', 2);
	T("%u %d", UINT_MAX, INT_MIN);
	T("%x %X %p", 255, 255, (void *)255);
	T("%s: %d (%x)", "valeur", 255, 255);
	T("[%c][%s][%d][%i][%u][%x][%X]", 'z', "zz", -1, -1, 1u, 31, 31);
	T("%i%i%i%i%i%i%i%i%i%i", 0, 1, 2, 3, 4, 5, 6, 7, 8, 9);
	T("%s %s %s %s %s %s", "a", "b", "c", "d", "e", "f");
	T("%d%%|%s|%c|%u|%x", 99, "fin", '.', 7u, 7);
	T("je suis %u c%cook %%", -1, 'o');

	section("Cas NULL (comportement glibc)");
	T("%s", (char *)NULL);
	T("[%s]", (char *)NULL);
	T("%s %s", "a", (char *)NULL);
	T("%p", (void *)0);
	T("[%p]", (void *)0);
	T("%p %p", (void *)0, (void *)&n);

	summary();
	return (g_ko ? 1 : 0);
}
