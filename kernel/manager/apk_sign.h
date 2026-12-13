#ifndef __KSU_H_APK_V2_SIGN
#define __KSU_H_APK_V2_SIGN

bool is_manager_apk(char *path);
bool is_manager_apk_ex(char *path, bool *is_official);
int get_pkg_from_apk_dir_path(char *pkg, const char *path);
bool ksu_check_apk_signature(char *path, unsigned int size, const char *hash);

#endif
