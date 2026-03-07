#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include "simpleshell.h"


extern char ** environ;

void PrintEnvironStr(){
    int i;
        for (i = 0; environ[i] != NULL; i++)
            printf("%s\n", environ[i]);
}
