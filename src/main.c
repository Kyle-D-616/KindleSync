#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>
#include <limits.h>

int main (int argc, char **argv) {
	//check args passed to make sure we are using the call right
	if (argc < 2){
		fprintf(stderr, "Error: Missing arguments.\n   Usage: %s <booksfolder>\n", argv[0]);
		return 1;
	}
	if (argc > 2){
		fprintf(stderr,"Error: Too many arguments.\n   Did you wrap your path in quotes?\n");
		return 1;
	}

	DIR *booksFolder;
	struct dirent *entry;
	size_t fileNameLen;
	size_t extLen = strlen(".epub");
	const char *logPath = "./sent.log";

	//checking to make sure the folder is open
	if((booksFolder = opendir(argv[1])) == NULL) {
		perror(argv[1]);
		return 1;
	}
	
	//while the entry is not empty we loop through the folder, get the file extention and compare it to make sure its an epub
	while ((entry = readdir(booksFolder)) != NULL) {
		fileNameLen = strlen(entry->d_name);
		if (fileNameLen < extLen) continue;
		
		const char *extStart = entry->d_name + (fileNameLen - extLen);
		if (strcmp(extStart, ".epub") ==0) {
			int pathLen = snprintf(fullPath, sizeof fullPath, "%s/%s\n", argv[1], entry->d_name);
			if (pathLen < 0 ||(size_t)pathLen>=sizeof fullPath) {
				fprintf(stderr, "Path too long: %s/%s", argv[1], entry->d_name);
				continue;
			}
			printf("%s\n",fullPath);
		
		stat(logPath)

		}
	}
	closedir(booksFolder);
	
	return 0;
}
