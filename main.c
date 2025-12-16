#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

FILE* file = NULL;

char* read_file(char file_name[], long* file_size) {
	file = fopen(file_name, "r+");

	// get file size
	fseek(file, 0, SEEK_END);
	*file_size = ftell(file);
	rewind(file);

	// allocate buffer with size of file
	char* buffer = (char*) malloc(*file_size);

	// read from file into buffer
	fread(buffer, 1, *file_size, file);

	return buffer;
}

void change_value(const char* find_this, const char* set_this) {
	char path[255];

	snprintf(path, sizeof(path), "/home/%s/.config/niri/colors.kdl", getlogin());

	long file_size = 0;

	char* buffer = read_file(path, &file_size);

	char* res = strstr(buffer, find_this);

	if(res != NULL) {
		long offset = (res - buffer) + strlen(find_this) + 1;

		fseek(file, offset, SEEK_SET);

		if(set_this[0] != '\"')
			fprintf(file, "\"%s\"", set_this);
		else
			fprintf(file, "%s", set_this);

		printf("Parameter \"%s\" has been changed to %s\n", find_this, set_this);
	}
	else {
		printf("%s not found!\n", find_this);
	}

	fclose(file);

	free(buffer);
}

char* get_value(const char* find_this) {
	FILE* f = fopen("/home/erik/.config/niri/output.kdl", "r+");

	fseek(f, 0, SEEK_END);
	long f_size = ftell(f);
	rewind(f);

	char* buffer = (char*) malloc(f_size);

	fread(buffer, 1, f_size, f);

	fclose(f);

	char* res = strstr(buffer, find_this);

	char* value = NULL;

	free(buffer);
	
	if(res != NULL) {
		value = (char*) malloc(16);
		int value_it = 0;

		int offset = strstr(res, "\"") - res;

		for(int i = offset; res[i] != '\n'; i++){
			value[value_it++] = res[i];
		}

		value[value_it] = '\0';

		return value;
	}

	return NULL;
}

int check_flags(const char* flag, int* argc, char* argv[]) {
	for(int i = 0; i < *argc; i++){
		if(strcmp(argv[i], flag) == 0) {
			if(i + 1 < *argc) {
				change_value(argv[1], argv[i + 1]);
				printf("%s found\n", flag);
				return 1;
			}
		}
	}
	return 0;
}

int main(int argc, char* argv[]) {
	if(argc > 2) {
		char* ret = NULL;
		int flag_found = check_flags("-h", &argc, argv);

		if(!flag_found) {
			ret = get_value(argv[2]);
			if(ret != NULL) {
				change_value(argv[1], ret);
				free(ret);
			}
		}
	}
}
