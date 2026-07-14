#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "global.h"

#define COLUMNLENGTH 50

int loginsys();
int userRegster();
int saveUser(char username[COLUMNLENGTH], char password[COLUMNLENGTH]);
int validateUser(char username[COLUMNLENGTH], char password[COLUMNLENGTH]);
int usermenu();

#endif
