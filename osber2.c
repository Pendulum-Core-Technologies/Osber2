#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>

// the src is similar to sombrero (sober) it still uses apks

#define pkg "com.roblox.client"
#define len(a) (int)(sizeof(a)/sizeof(*(a)))

#define cfg "/var/lib/waydroid/waydroid.cfg"
#define credit "\033[34mMade by Pendulum Core Technologies omg\033[0m\n"

static void yell(const char *s) { printf("osber2: %s\n", s); }

static void signoff(void)
{
	fflush(stdout);
	if (write(1, credit, sizeof credit - 1) < 0) return;
}

static void ragequit(int s)
{
	(void)s;
	if (!getenv("osber2_cage"))
		if (write(1, "\n" credit, sizeof credit) < 0) _exit(1);
	_exit(130);
}

static int assfunc(char *const av[])
{
	int st = 0;
	fflush(stdout);
	void (*old)(int) = signal(SIGINT, SIG_IGN);
	pid_t p = fork();
	if (p == 0) {
		signal(SIGINT, SIG_DFL);
		execvp(av[0], av);
		perror(av[0]);
		_exit(127);
	}
	if (p > 0) waitpid(p, &st, 0);
	signal(SIGINT, old);
	return p > 0 && WIFEXITED(st) ? WEXITSTATUS(st) : 1;
}

#define run(...) assfunc((char *[]){__VA_ARGS__, NULL})

static int heyshitass(const char *cmd, const char *want)
{
	char l[256];
	int hit = 0;
	FILE *f = popen(cmd, "r");
	if (!f) return 0;
	while (fgets(l, sizeof l, f))
		if (strstr(l, want)) hit = 1;
	pclose(f);
	return hit;
}

static int sessionalive(void)
{
	return heyshitass("waydroid status 2>/dev/null | grep Session", "RUNNING");
}

static int booted(void)
{
	return heyshitass("waydroid prop get sys.boot_completed 2>/dev/null", "1");
}

static int gotit(const char *bin)
{
	char c[128];
	snprintf(c, sizeof c, "command -v %s >/dev/null && echo yep", bin);
	return heyshitass(c, "yep");
}

static int robloxthere(void)
{
	return heyshitass("sudo waydroid shell -- pm path " pkg " 2>/dev/null", "package:");
}

static void smashenter(const char *why)
{
	int c;
	printf("%s, then press enter or im coming to ur house ", why);
	fflush(stdout);
	while ((c = getchar()) != '\n' && c != EOF);
}

static void shitlog(char *out, size_t n)
{
	const char *h = getenv("HOME");
	snprintf(out, n, "%s/.osber2.log", h ? h : ".");
}

static int wakethefuckup(void)
{
	char lg[512];

	if (access(cfg, F_OK)) {
		yell("run setup first dumbass");
		return 1;
	}
	if (sessionalive() && booted()) return 0;

	if (!getenv("WAYLAND_DISPLAY")) {
		yell("no wayland. waydroid needs it (on x11 run this inside 'cage' or 'weston') idfk what im talking about anymor");
		return 1;
	}

	run("sudo", "systemctl", "start", "waydroid-container");

	if (!sessionalive()) {
		shitlog(lg, sizeof lg);
		fflush(stdout);
		if (fork() == 0) {
			setsid();
			int fd = open(lg, O_WRONLY | O_CREAT | O_TRUNC, 0600);
			if (fd >= 0) {
				dup2(fd, 1);
				dup2(fd, 2);
			}
			close(0);
			execlp("waydroid", "waydroid", "session", "start", (char *)NULL);
			_exit(127);
		}
	}

	printf("booting androd.......");
	for (int i = 0; i < 90; i++) {
		if (sessionalive() && booted()) {
			puts(" ok");
			return 0;
		}
		putchar('.');
		fflush(stdout);
		sleep(1);
	}
	puts("");
	yell("android never woke up, check ~/.osber2.log");
	return 1;
}

static int grabwaydroid(void)
{
	if (gotit("apt-get")) {
		run("sudo", "apt-get", "update");
		run("sudo", "apt-get", "install", "-y", "curl", "ca-certificates");
		if (!run("sudo", "apt-get", "install", "-y", "waydroid")) return 0;
		if (run("sh", "-c", "curl -fsSL https://repo.waydro.id | sudo bash")) return 1;
		return run("sudo", "apt-get", "install", "-y", "waydroid");
	}
	if (gotit("dnf")) return run("sudo", "dnf", "install", "-y", "waydroid");
	if (gotit("pacman")) return run("sudo", "pacman", "-S", "--needed", "--noconfirm", "waydroid");
	if (gotit("zypper")) return run("sudo", "zypper", "-n", "install", "waydroid");
	yell("what the fuck is ur distro bro install waydroid yourself fuck u");
	return 1;
}

static void grabcage(void)
{
	if (gotit("apt-get")) run("sudo", "apt-get", "install", "-y", "cage");
	else if (gotit("dnf")) run("sudo", "dnf", "install", "-y", "cage");
	else if (gotit("pacman")) run("sudo", "pacman", "-S", "--needed", "--noconfirm", "cage");
	else if (gotit("zypper")) run("sudo", "zypper", "-n", "install", "cage");
}

static int whywouldyoudothis(int n, char **a)
{
	(void)n; (void)a;
	if (!gotit("waydroid") && grabwaydroid()) {
		yell("waydroid installer shit the bed lol");
		return 1;
	}
	if (!getenv("WAYLAND_DISPLAY") && !gotit("cage"))
		grabcage();

	run("sudo", "modprobe", "binder_linux");

	int fresh = access(cfg, F_OK);
	if (fresh || !heyshitass("grep system_ota " cfg, "GAPPS")) {
		if (!fresh) {
			char y[8];
			printf("your waydroid has no play store do u wanna swap the android image [Young/Nigga] ");
			fflush(stdout);
			if (!fgets(y, sizeof y, stdin) || (*y != 'y' && *y != 'Y')) return 1;
			run("waydroid", "session", "stop");
		}
		if (run("sudo", "waydroid", "init", "-f", "-s", "GAPPS")) {
			yell("init failed. missing binder? try the linux-zen kernel on arch");
			return 1;
		}
	}
	if (run("sudo", "systemctl", "enable", "waydroid-container") ||
	    run("sudo", "systemctl", "restart", "waydroid-container"))
		yell("no systemd? start the waydroid container yourself fuck you");
	return 0;
}

static int givemerobloxbro(int n, char **a)
{
	(void)n; (void)a;
	if (!gotit("waydroid") || access(cfg, F_OK) || !heyshitass("grep system_ota " cfg, "GAPPS"))
		if (whywouldyoudothis(0, NULL)) return 1;
	if (wakethefuckup()) return 1;
	if (robloxthere()) return 0;

	run("waydroid", "show-full-ui");
	sleep(10);

	puts("\ngoogle wants this device registered (one time thing). your id:");
	run("sudo", "waydroid", "shell", "--", "sh", "-c",
		"ANDROID_RUNTIME_ROOT=/apex/com.android.runtime ANDROID_DATA=/data "
		"ANDROID_TZDATA_ROOT=/apex/com.android.tzdata ANDROID_I18N_ROOT=/apex/com.android.i18n "
		"sqlite3 /data/data/com.google.android.gsf/databases/gservices.db "
		"'select * from main where name = \"android_id\";'");
	puts("paste the number at https://www.google.com/android/uncertified");
	smashenter("register it, give google a few minutes");

	run("waydroid", "session", "stop");
	if (wakethefuckup()) return 1;
	run("waydroid", "show-full-ui");
	sleep(5);
	run("sudo", "waydroid", "shell", "--", "am", "start",
		"-a", "android.intent.action.VIEW", "-d", "market://details?id=" pkg);

	puts("sign in to the play store and hit install. im watching you");
	for (int i = 0; i < 180; i++) {
		if (robloxthere()) {
			yell("roblox is in...........");
			return 0;
		}
		sleep(5);
	}
	yell("im running out of patience. run 'get' again");
	return 1;
}

static int shovetheapk(int n, char **a)
{
	char dir[512], dst[8][600], in[8][64];
	char *av[16] = {"sudo", "waydroid", "shell", "--", "pm", "install", "-r"};
	const char *x = getenv("XDG_DATA_HOME");
	const char *h = getenv("HOME");
	int c = 7, rc;

	if (n < 1 || n > 8) {
		yell("install base.apk [split_config.x86_64.apk ...]");
		return 1;
	}
	for (int i = 0; i < n; i++)
		if (access(a[i], R_OK)) {
			perror(a[i]);
			return 1;
		}
	if (wakethefuckup()) return 1;

	if (x && *x)
		snprintf(dir, sizeof dir, "%s/waydroid/data/local/tmp", x);
	else
		snprintf(dir, sizeof dir, "%s/.local/share/waydroid/data/local/tmp", h ? h : ".");

	for (int i = 0; i < n; i++) {
		snprintf(dst[i], sizeof dst[i], "%s/osber2_%d.apk", dir, i);
		snprintf(in[i], sizeof in[i], "/data/local/tmp/osber2_%d.apk", i);
		if (run("sudo", "cp", "--", a[i], dst[i]) || run("sudo", "chmod", "644", dst[i])) {
			yell("couldnt copy that shit");
			return 1;
		}
		av[c++] = in[i];
	}
	av[c] = NULL;
	rc = assfunc(av);

	for (int i = 0; i < n; i++)
		run("sudo", "rm", "-f", dst[i]);
	return rc;
}

static int letsfuckinggo(int n, char **a)
{
	(void)n; (void)a;
	if (givemerobloxbro(0, NULL)) return 1;
	run("waydroid", "show-full-ui");
	return run("waydroid", "app", "launch", pkg);
}

static int my_name_is_carmen_winstead(char *url)
{
	if (wakethefuckup()) return 1;
	return run("sudo", "waydroid", "shell", "--", "am", "start",
		"-a", "android.intent.action.VIEW", "-d", url, pkg);
}

static int joinshit(int n, char **a)
{
	char u[128];
	if (n != 1 || !*a[0] || strlen(a[0]) > 20 || strspn(a[0], "0123456789") != strlen(a[0])) {
		yell("join <placeid>, numbers only genius");
		return 1;
	}
	snprintf(u, sizeof u, "roblox://experiences/start?placeId=%s", a[0]);
	return my_name_is_carmen_winstead(u);
}

static int linkshit(int n, char **a)
{
	if (n != 1 || strncmp(a[0], "roblox://", 9)) {
		yell("link roblox://...");
		return 1;
	}
	return my_name_is_carmen_winstead(a[0]);
}

static int killitwithfiringsquad(int n, char **a)
{
	(void)n; (void)a;
	return run("waydroid", "session", "stop");
}

static int isitfucked(int n, char **a)
{
	(void)n; (void)a;
	printf("waydroid  %s\n", heyshitass("command -v waydroid", "waydroid") ? "yes" : "no");
	printf("init      %s\n", access(cfg, F_OK) ? "no" : "yes");
	printf("wayland   %s\n", getenv("WAYLAND_DISPLAY") ? "yes" : "no");
	printf("binder    %s\n", heyshitass("grep binder /proc/filesystems; ls /dev/*binder* 2>/dev/null", "binder") ? "yes" : "no (or module not loaded)");
	printf("session   %s\n", sessionalive() ? "running" : "dead");
	return 0;
}

static int spewlogs(int n, char **a)
{
	(void)n; (void)a;
	return run("sudo", "waydroid", "logcat");
}

static int halp(int n, char **a);

static const struct {
	const char *name, *what;
	int (*fn)(int, char **);
} cmds[] = {
	{"go",      "install whats missing, play", letsfuckinggo},
	{"setup",   "just waydroid and friends",   whywouldyoudothis},
	{"get",     "just roblox from play store", givemerobloxbro},
	{"install", "<apks> shove your own in",    shovetheapk},
	{"join",    "<placeid> hop in a game",     joinshit},
	{"link",    "<roblox://> open a link",     linkshit},
	{"stop",    "kill android",                killitwithfiringsquad},
	{"check",   "see whats broken",            isitfucked},
	{"log",     "logcat, ctrl+c to leave",     spewlogs},
	{"help",    "this",                        halp},
};

static int halp(int n, char **a)
{
	(void)n; (void)a;
	for (int i = 0; i < len(cmds); i++)
		printf("  %-8s %s\n", cmds[i].name, cmds[i].what);
	puts("  quit     gtfo");
	return 0;
}

static int figureitout(int n, char **a)
{
	for (int i = 0; i < len(cmds); i++)
		if (!strcmp(a[0], cmds[i].name))
			return cmds[i].fn(n - 1, a + 1);
	yell("wtf is that. try 'help'");
	return 1;
}

int main(int argc, char **argv)
{
	char line[2048];
	int caged = getenv("osber2_cage") != NULL;

	signal(SIGINT, ragequit);
	if (!caged) atexit(signoff);

	if (!getuid()) {
		yell("dont run this as root, it asks for sudo when it needs it");
		return 1;
	}
	if (!caged && !getenv("WAYLAND_DISPLAY") && getenv("DISPLAY") && gotit("cage") && argc < 16) {
		char *av[20] = {"cage", "--", "/proc/self/exe"};
		char self[512] = {0};
		if (readlink("/proc/self/exe", self, sizeof self - 1) > 0) av[2] = self;
		for (int i = 1; i < argc; i++) av[i + 2] = argv[i];
		setenv("osber2_cage", "1", 1);
		run("waydroid", "session", "stop");
		return assfunc(av);
	}

	if (argc > 1) {
		int rc = figureitout(argc - 1, argv + 1);
		if (caged) {
			smashenter("done playing");
			run("waydroid", "session", "stop");
		}
		return rc;
	}

	char *first[] = {"go", NULL};
	figureitout(1, first);
	puts("osber2. type 'help' if ur lost");
	for (;;) {
		char *a[16];
		int n = 0;

		printf("osber2> ");
		fflush(stdout);
		if (!fgets(line, sizeof line, stdin)) { puts(""); break; }
		for (char *t = strtok(line, " \t\n"); t && n < 15; t = strtok(NULL, " \t\n"))
			a[n++] = t;
		a[n] = NULL;
		if (!n) continue;
		if (!strcmp(a[0], "quit")) break;
		// reap old session if it died on u lol
		while (waitpid(-1, NULL, WNOHANG) > 0);
		figureitout(n, a);
	}
	if (caged) run("waydroid", "session", "stop");
	return 0;
}
