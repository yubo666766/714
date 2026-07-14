#include "userManager.h"
#include <time.h>
#include <ctype.h>

#define MAX_LOGIN_ATTEMPTS 3
#define LOCK_DURATION 60

static int login_attempts = 0;
static time_t lock_time = 0;

typedef unsigned char BYTE;
typedef unsigned int WORD;

#define ROTRIGHT(word, bits) (((word) >> (bits)) | ((word) << (32 - (bits))))
#define CH(x, y, z) (((x) & (y)) ^ (~(x) & (z)))
#define MAJ(x, y, z) (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))
#define EP0(x) (ROTRIGHT(x, 2) ^ ROTRIGHT(x, 13) ^ ROTRIGHT(x, 22))
#define EP1(x) (ROTRIGHT(x, 6) ^ ROTRIGHT(x, 11) ^ ROTRIGHT(x, 25))
#define SIG0(x) (ROTRIGHT(x, 7) ^ ROTRIGHT(x, 18) ^ ((x) >> 3))
#define SIG1(x) (ROTRIGHT(x, 17) ^ ROTRIGHT(x, 19) ^ ((x) >> 10))

static const WORD k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
    0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
    0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
    0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
    0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
    0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
    0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
    0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
    0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

static void sha256_transform(WORD state[8], const BYTE block[64]) {
    WORD a, b, c, d, e, f, g, h, i, j, t1, t2, m[64];

    for (i = 0, j = 0; i < 16; ++i, j += 4)
        m[i] = (block[j] << 24) | (block[j + 1] << 16) | (block[j + 2] << 8) | block[j + 3];
    for (; i < 64; ++i)
        m[i] = SIG1(m[i - 2]) + m[i - 7] + SIG0(m[i - 15]) + m[i - 16];

    a = state[0]; b = state[1]; c = state[2]; d = state[3];
    e = state[4]; f = state[5]; g = state[6]; h = state[7];

    for (i = 0; i < 64; ++i) {
        t1 = h + EP1(e) + CH(e, f, g) + k[i] + m[i];
        t2 = EP0(a) + MAJ(a, b, c);
        h = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
    }

    state[0] += a; state[1] += b; state[2] += c; state[3] += d;
    state[4] += e; state[5] += f; state[6] += g; state[7] += h;
}

void sha256(BYTE *message, size_t len, BYTE digest[32]) {
    WORD state[8] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };
    BYTE block[64];
    size_t i, j;

    for (i = 0; i < len; i += 64) {
        for (j = 0; j < 64 && i + j < len; ++j)
            block[j] = message[i + j];
        for (; j < 64; ++j)
            block[j] = 0;
        if (i + 64 > len) {
            block[j++] = 0x80;
            for (; j < 56; ++j)
                block[j] = 0;
            len *= 8;
            for (j = 56; j < 64; ++j)
                block[j] = (BYTE)(len >> ((63 - j) * 8));
            sha256_transform(state, block);
            break;
        }
        sha256_transform(state, block);
    }

    for (i = 0; i < 8; ++i)
        for (j = 0; j < 4; ++j)
            digest[i * 4 + j] = (BYTE)(state[i] >> ((3 - j) * 8));
}

void generateSalt(char salt[16]) {
    srand((unsigned int)time(NULL));
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < 15; ++i) {
        salt[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    salt[15] = '\0';
}

void hashPassword(const char *password, const char *salt, char hash[65]) {
    char combined[128];
    BYTE digest[32];
    snprintf(combined, sizeof(combined), "%s%s", password, salt);
    sha256((BYTE *)combined, strlen(combined), digest);
    for (int i = 0; i < 32; ++i) {
        sprintf(hash + i * 2, "%02x", digest[i]);
    }
    hash[64] = '\0';
}

int isValidInput(const char *input, int maxLength) {
    if (strlen(input) > maxLength)
        return 0;
    for (int i = 0; input[i] != '\0'; ++i) {
        if (!isalnum(input[i]) && input[i] != '_')
            return 0;
    }
    return 1;
}

int isAccountLocked() {
    if (login_attempts >= MAX_LOGIN_ATTEMPTS) {
        time_t now = time(NULL);
        if (now - lock_time < LOCK_DURATION) {
            printf("账户已被锁定，请%d秒后再试！\n", (int)(LOCK_DURATION - (now - lock_time)));
            return 1;
        } else {
            login_attempts = 0;
        }
    }
    return 0;
}

int loginsys() {
    char username[COLUMNLENGTH];
    char password[COLUMNLENGTH];
    int flag = 0;

    printf("欢迎登录旅游路线推荐系统，输入用户名登录，输入0退出系统，注册后返回登录\n");

    while (1) {
        if (isAccountLocked())
            continue;

        printf("请输入用户名：");
        fgets(username, sizeof(username), stdin);
        username[strcspn(username, "\n")] = '\0';

        if (strcmp(username, "0") == 0)
            break;

        if (!isValidInput(username, COLUMNLENGTH - 1)) {
            printf("用户名只能包含字母、数字和下划线，且长度不能超过%d个字符！\n", COLUMNLENGTH - 1);
            continue;
        }

        printf("\n请输入密码：");
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';

        if (!isValidInput(password, COLUMNLENGTH - 1)) {
            printf("密码只能包含字母、数字和下划线，且长度不能超过%d个字符！\n", COLUMNLENGTH - 1);
            continue;
        }

        int rs = validateUser(username, password);
        if (rs == 1) {
            printf("验证通过！\n");
            flag = 1;
            login_attempts = 0;
            break;
        } else if (rs == 2) {
            printf("用户名不存在！\n");
        } else if (rs == 3) {
            printf("密码不正确！\n");
            login_attempts++;
            if (login_attempts >= MAX_LOGIN_ATTEMPTS) {
                lock_time = time(NULL);
                printf("登录失败次数过多，账户已被锁定%d秒！\n", LOCK_DURATION);
            } else {
                printf("剩余登录次数：%d\n", MAX_LOGIN_ATTEMPTS - login_attempts);
            }
        }
    }
    return flag;
}

int userRegster() {
    char username[COLUMNLENGTH];
    char password[COLUMNLENGTH];

    printf("请输入用户名和密码：");
    fgets(username, sizeof(username), stdin);
    username[strcspn(username, "\n")] = '\0';

    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    if (!isValidInput(username, COLUMNLENGTH - 1)) {
        printf("用户名只能包含字母、数字和下划线，且长度不能超过%d个字符！\n", COLUMNLENGTH - 1);
        return 0;
    }

    if (!isValidInput(password, COLUMNLENGTH - 1)) {
        printf("密码只能包含字母、数字和下划线，且长度不能超过%d个字符！\n", COLUMNLENGTH - 1);
        return 0;
    }

    int x = saveUser(username, password);
    if (x == 0) {
        printf("注册失败！\n");
        return 0;
    } else {
        printf("注册成功！\n");
        return 1;
    }
}

int saveUser(char username[COLUMNLENGTH], char password[COLUMNLENGTH]) {
    FILE *fp;
    char fusername[COLUMNLENGTH];
    char salt[16];
    char hash[65];

    fp = fopen("user.txt", "r");
    if (fp != NULL) {
        while (fscanf(fp, "%s %*s %*s", fusername) != EOF) {
            if (strcmp(username, fusername) == 0) {
                printf("用户名已存在！\n");
                fclose(fp);
                return 0;
            }
        }
        fclose(fp);
    }

    generateSalt(salt);
    hashPassword(password, salt, hash);

    fp = fopen("user.txt", "a");
    if (fp == NULL) {
        printf("文件写入失败！\n");
        return 0;
    }
    fprintf(fp, "%s %s %s\n", username, salt, hash);
    fclose(fp);
    printf("保存成功！\n");
    return 1;
}

int validateUser(char username[COLUMNLENGTH], char password[COLUMNLENGTH]) {
    char fusername[COLUMNLENGTH] = "";
    char fsalt[16] = "";
    char fhash[65] = "";
    char hash[65];
    FILE *fp;

    fp = fopen("user.txt", "r");
    if (fp == NULL) {
        printf("文件打开失败！\n");
        return 0;
    }

    while (fscanf(fp, "%s %s %s", fusername, fsalt, fhash) != EOF) {
        if (strcmp(username, fusername) == 0) {
            break;
        }
    }
    fclose(fp);

    if (strcmp(username, fusername) != 0) {
        return 2;
    }

    hashPassword(password, fsalt, hash);
    if (strcmp(hash, fhash) == 0) {
        return 1;
    } else {
        return 3;
    }
}

int usermenu() {
    int opt = 0;
    char buf[100];
    int flag = 0;
    int c;

    while ((c = getchar()) != '\n' && c != EOF);

    while (1) {
        printf("请输入您的选择\n");
        printf("1 登录\n\n");
        printf("2 注册\n\n");
        printf("0 退出系统\n\n");

        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            printf("读取输入失败，程序退出！\n");
            return 0;
        }
        buf[strcspn(buf, "\n")] = '\0';

        if (buf[0] == '\0') {
            printf("请输入有效的选择（0-2）！\n");
            continue;
        }

        if (!isdigit(buf[0])) {
            printf("您输入的不是数字，请重新输入选择：\n");
            continue;
        } else if (atoi(buf) < 0 || atoi(buf) > 2) {
            printf("请输入有效的数字（0-2），请重新输入：\n");
            continue;
        } else {
            opt = atoi(buf);
        }

        switch (opt) {
            case 1:
                if (loginsys() == 1)
                    flag = 1;
                break;
            case 2:
                if (userRegster() == 1)
                    flag = 2;
                break;
            case 0:
                return 0;
        }

        if (flag == 0 || flag == 1) {
            break;
        }
    }
    return flag;
}
