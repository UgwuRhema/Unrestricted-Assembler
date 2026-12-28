#include <stdio.h>
#include <stdlib.h>

int
main(int argc, char **argv)
{
	FILE *in; int n = 0;
	char line[512];
	if (argc < 2) {
		fprintf(stderr, "usage: uas <file.US>\n");
		exit(EXIT_FAILURE);
	}
	in = fopen(argv[1], "r");
	if (!in)
	{
		perror(argv[1]);
		exit(EXIT_FAILURE);
	}
	while (fgets(line, sizeof line, in))
		fprintf(stdout, "%d: %s", ++n, line);
	fclose(in);
	return 0;
}
