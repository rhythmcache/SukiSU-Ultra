#ifndef __KSU_H_MANAGER_IDENTITY
#define __KSU_H_MANAGER_IDENTITY

#include "policy/uid_policy.h"

#define KSU_INVALID_APPID -1
#define KSU_PER_USER_RANGE 100000

bool ksu_manager_enabled(void);
bool ksu_manager_uid_authorized(uid_t uid);
bool ksu_manager_package_authorized(const char *package, uid_t uid);

extern uid_t ksu_manager_appid; // DO NOT DIRECT USE
extern bool ksu_manager_is_official;

static inline bool ksu_is_manager_appid_valid(void)
{
    return ksu_manager_appid != KSU_INVALID_APPID;
}

static inline bool is_manager(void)
{
    return ksu_manager_uid_authorized(current_uid().val);
}

static inline bool is_uid_manager(uid_t uid)
{
    return ksu_manager_uid_authorized(uid);
}

static inline uid_t ksu_get_manager_appid(void)
{
    return ksu_manager_appid;
}

static inline void ksu_set_manager_appid_ex(uid_t appid, bool official)
{
    bool changed;

    mutex_lock(&ksu_uid_policy_mutex);
    changed = (ksu_manager_appid != appid) || (ksu_manager_is_official != official);
    WRITE_ONCE(ksu_manager_is_official, official);
    ksu_manager_appid = appid;
    if (changed)
        ksu_uid_policy_changed();
    mutex_unlock(&ksu_uid_policy_mutex);
    if (changed)
        ksu_uid_policy_notify();
}

static inline void ksu_set_manager_appid(uid_t appid)
{
    ksu_set_manager_appid_ex(appid, false);
}

static inline void ksu_invalidate_manager_uid(void)
{
    ksu_set_manager_appid_ex(KSU_INVALID_APPID, false);
}

#endif // __KSU_H_MANAGER_IDENTITY
