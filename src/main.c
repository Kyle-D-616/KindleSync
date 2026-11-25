#include <stdio.h>
#include <sys/types.h>
#include <dirent.h>
#include <string.h>

int main (int argc, char **argv) {
	if (argc < 2){
		fprintf(stderr, "Error: Missing arguments.\n   Usage: %s <booksfolder>\n", argv[0]);
	}
	else if (argc > 2){
		fprintf(stderr,"Error: Too many argumetns.\n   Did you wrap you'r path in quotes?\n");
	}
	else {
		DIR *booksFolder;
		struct dirent *dirPosition;
		size_t fileNameLen;
		size_t extLen = strlen(".epub");
		size_t fileExtLen;

		if((booksFolder = opendir(argv[1])) == NULL) {
			fprintf(stderr, "Couldnt open %s", argv[1]);
		}
		
		while ((dirPosition = readdir(booksFolder)) != NULL) {
			printf("%s\n",dirPosition->d_name);
			fileNameLen = strlen(dirPosition->d_name);
			fileExtLen =   
			printf("%zu\n", titleTypeLen);
		}
		closedir(booksFolder);
	}
	return 0;
}
