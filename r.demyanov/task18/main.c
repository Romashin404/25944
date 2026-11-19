#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

void print_file_info(const char *path) {
    struct stat st;
    if (lstat(path, &st) == -1) {
        perror(path);
        return;
    }

    char type = '?';
    if (S_ISDIR(st.st_mode)) {
        type = 'd';
    } else if (S_ISREG(st.st_mode)) {
        type = '-';
    }

    char perms[10];
    perms[0] = (st.st_mode & S_IRUSR) ? 'r' : '-';
    perms[1] = (st.st_mode & S_IWUSR) ? 'w' : '-';
    perms[2] = (st.st_mode & S_IXUSR) ? 'x' : '-';
    perms[3] = (st.st_mode & S_IRGRP) ? 'r' : '-';
    perms[4] = (st.st_mode & S_IWGRP) ? 'w' : '-';
    perms[5] = (st.st_mode & S_IXGRP) ? 'x' : '-';
    perms[6] = (st.st_mode & S_IROTH) ? 'r' : '-';
    perms[7] = (st.st_mode & S_IWOTH) ? 'w' : '-';
    perms[8] = (st.st_mode & S_IXOTH) ? 'x' : '-';
    perms[9] = '\0';

    struct passwd *pw = getpwuid(st.st_uid);
    struct group *gr = getgrgid(st.st_gid);

    char user_buf[32], group_buf[32];
    if (pw != NULL) {
        snprintf(user_buf, sizeof(user_buf), "%s", pw->pw_name);
    } else {
        snprintf(user_buf, sizeof(user_buf), "%d", st.st_uid);
    }

    if (gr != NULL) {
        snprintf(group_buf, sizeof(group_buf), "%s", gr->gr_name);
    } else {
        snprintf(group_buf, sizeof(group_buf), "%d", st.st_gid);
    }

    char size_buf[32];
    if (S_ISREG(st.st_mode)) {
        snprintf(size_buf, sizeof(size_buf), "%lld", (long long)st.st_size);
    } else {
        size_buf[0] = '\0';
    }

    char time_buf[32];
    strftime(time_buf, sizeof(time_buf), "%b %d %H:%M", localtime(&st.st_mtime));

    const char *name = strrchr(path, '/');
    if (name != NULL && *(name + 1) != '\0') {
        name++;
    } else {
        name = path;
    }

    printf("%c%s %3lu %-10s %-10s %10s %s %s\n",
           type, perms, (unsigned long)st.st_nlink,
           user_buf, group_buf, size_buf, time_buf, name);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        print_file_info(".");
        return 0;
    }

    for (int i = 1; i < argc; i++) {
        print_file_info(argv[i]);
    }

    return 0;
}
