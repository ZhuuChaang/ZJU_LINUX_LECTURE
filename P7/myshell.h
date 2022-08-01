#ifndef _MYSHELL_H_
#define _MYSHELL_H_
#include<iostream>
#include<stdio.h>
#include<stdlib.h>
#include<stddef.h>
#include<sys/types.h>
#include<sys/stat.h>
#include<sys/wait.h>
#include<sys/shm.h>
#include<signal.h>
#include<pwd.h>
#include<time.h>
#include<ctype.h>
#include<unistd.h>
#include<dirent.h>
#include<fcntl.h>
#include<string>
#include<cstring>

#define YELLOW "\e[0;33m"
#define BLUE "\e[1;34m"
#define CYAN "\e[0;36m"
#define WHITE "\e[1;37m"
#define RED "\e[0;31m"
#define GREEN "\e[1;32m"
#define CLEAR "\e[1;1H\e[2J"
#define max_str_len 1024

using namespace std;
class process{
    pid_t pid;
    string name;
    int type;
    int status;
};
extern char** environ;

void print_prompt();
void get_command();
void parser();
void exc_command();

void cmd_set();
int cmd_cd();
void cmd_clear();

#endif