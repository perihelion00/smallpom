#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

static const char smallpom[] = "/.local/share/smallpom";

void
usage(void)
{
	printf("usage:\n"
	       "	-n: number of pomodoros\n"
	       "	-t: time a pomodoro runs for\n"
	       "	-f: frequency of ling breaks\n"
	       "	-s: short break time\n"
	       "	-l: long break time\n"
	       "	-m: mute sound\n"
	       "	-h: help message\n"
	       "defaults: n=4, f=25.0, f=3, s=5.0, l=15.0\n");
	exit(1);
}

void
run_timer(float ptime)
{
	int seconds = ptime * 60;
	for (; seconds; seconds--) {
		int pmin = seconds / 60;
		int psec = seconds % 60;
		printf("\r%02d:%02d", pmin, psec);
		fflush(stdout);
		sleep(1);
	}
	printf("\n");

	return;
}

void
play_sound(char *path)
{
	if (!path) { 
		fprintf(stderr, "sound file not found");
		return;
	}
	if (fork() == 0) {
		execlp("mpv", "mpv", "--no-terminal", "--quiet", 
		       path, (char *)NULL);
		_exit(1); 
	}
}

int 
main(int argc, char *argv[])
{
	/* default pomodoro values */
	int nel = 4;
	float ptime = 25.0;
	int freq = 3;
	float longbrk = 15.0;
	float shortbrk = 5.0;
	int muteflag = 0;

	char *home = getenv("HOME");
	if (!home) {
		fprintf(stderr, "home envp not set\n");
		exit(1);
	}

	char start[PATH_MAX], end[PATH_MAX];
	snprintf(start, sizeof start, "%s%s/start.mp3", home, smallpom);
	snprintf(end, sizeof end, "%s%s/end.mp3", home, smallpom);

	/* adapted from sbase arg.h */
	for (argv++, argc--; argv[0] && argv[0][0] == '-' && argv[0][1];
	     argc--, argv++) {
		char   opt;
		char **argv_;

		/* -- */
		if (argv[0][1] == '-' && argv[0][2] == '\0') {
			argv++;
			argc--;
			break;
		}

		for (argv[0]++, argv_ = argv; argv[0][0]; argv[0]++) {
			if (argv_ != argv)
				break;
			opt = argv[0][0];
			switch (opt) {
			case 'n':
				nel = atoi(*++argv);
				break;
			case 't':
				ptime = atof(*++argv);
				break;
			case 'f':
				freq = atoi(*++argv);
				break;
			case 's':
				shortbrk = atof(*++argv);
				break;
			case 'l':
				longbrk = atof(*++argv);
				break;
			case 'm':
				muteflag = 1;
				break;
			case 'h':
				usage();
			}
		}
	}

	for (int i = 0; i < nel; i++) {
		int curr = i + 1; 
		char *suf;
		if (curr % 100 == 11 || curr % 100 == 12 || curr % 100 == 13) {
			suf = "th"; // special case for 11th, 12th, 13th
		} else if (curr % 10 == 1) {
			suf = "st"; // 1st, 21st, 31st, etc.
		} else if (curr % 10 == 2) {
			suf = "nd"; // 2nd, 22nd, 32nd, etc.
		} else if (curr % 10 == 3) {
			suf = "rd"; // 3rd, 23rd, 33rd, etc.
		} else {
			suf = "th"; // all others (4th, 5th, etc.)
		}
		printf("%d%s pomodoro out of %d\n", curr, suf, nel);
		if (!muteflag)
			play_sound(start);
		run_timer(ptime);
		if (!muteflag)
			play_sound(end);
		if (i == nel - 1)
			break;
		if ((i + 1) % freq)
			run_timer(shortbrk);
		else
			run_timer(longbrk);
	}

	exit(0);
}
