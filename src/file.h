#pragma once
#include <stdio.h>
#include <iostream>
char* read_file(const char* filename);
errno_t fopen_s(FILE **f, const char *name, const char *mode);

unsigned int LoadTexture(const char * filename);
