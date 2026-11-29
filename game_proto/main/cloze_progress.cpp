#include "cloze_progress.h"
#include <string.h>
#include <nvs.h>
#include <stdio.h>

namespace cloze_progress {
static ClozeProgressItem p[8][64];
static bool loaded = false;
static int activeUser = 0;

static const char *ns_name_for(int user, char *ns, size_t n) {
    if (user == 0) return "cloze_p";
    snprintf(ns, n, "cloze_p%d", user);
    return ns;
}

static const char *ns_name() {
    static char ns[10];
    return ns_name_for(activeUser, ns, sizeof(ns));
}

static void ensure() {
    if (loaded) return;
    loaded = true;
    nvs_handle_t h;
    if (nvs_open(ns_name(), NVS_READONLY, &h) == ESP_OK) {
        memset(p, 0, sizeof(p));
        size_t n = 0;
        if (nvs_get_blob(h, "progress", nullptr, &n) == ESP_OK && n > 0 && n <= sizeof(p)) {
            nvs_get_blob(h, "progress", p, &n); // old blobs are a prefix; new score becomes 0
        }
        nvs_close(h);
    } else {
        memset(p, 0, sizeof(p));
    }
}

void load() { ensure(); }

void clear_user(int user) {
    if (user < 1) return; // user 0 keeps legacy data
    char ns[12];
    ns_name_for(user, ns, sizeof(ns));
    nvs_handle_t h;
    if (nvs_open(ns, NVS_READWRITE, &h) == ESP_OK) {
        nvs_erase_all(h);
        nvs_commit(h);
        nvs_close(h);
    }
    if (activeUser == user) {
        memset(p, 0, sizeof(p));
        loaded = true;
    }
}

void set_user(int user) {
    if (user < 0) user = 0;
    if (user > 2) user = 2;
    activeUser = user;
    loaded = false;
    memset(p, 0, sizeof(p));
    ensure();
}

void save() {
    ensure();
    nvs_handle_t h;
    if (nvs_open(ns_name(), NVS_READWRITE, &h) == ESP_OK) {
        nvs_set_blob(h, "progress", p, sizeof(p));
        nvs_commit(h);
        nvs_close(h);
    }
}

void open(int group, int idx) {
    ensure();
    if (group < 0 || group >= 8 || idx < 0 || idx >= 64) return;
    if (p[group][idx].opens < 65535) ++p[group][idx].opens;
    save();
}

void state(int group, int idx, int level, int page) {
    ensure();
    if (group < 0 || group >= 8 || idx < 0 || idx >= 64) return;
    if (level > p[group][idx].level) p[group][idx].level = (uint8_t)level;
    p[group][idx].page = (uint8_t)page;
}

void update(int group, int idx, int level, int page, int seen, int reveals, int done) {
    ensure();
    if (group < 0 || group >= 8 || idx < 0 || idx >= 64) return;
    ClozeProgressItem &q = p[group][idx];
    // Levels are monotonic: a stale/older caller must never lower progress.
    if (level > q.level) q.level = (uint8_t)level;
    q.page = (uint8_t)page;
    q.seen = (uint16_t)seen;
    q.reveals = (uint8_t)reveals;
    q.done = (uint8_t)(done ? 1 : q.done);
    save();
}

const ClozeProgressItem *get(int group, int idx) {
    ensure();
    if (group < 0 || group >= 8 || idx < 0 || idx >= 64) return nullptr;
    return &p[group][idx];
}

int opens(int group, int idx) {
    const ClozeProgressItem *q = get(group, idx);
    return q ? q->opens : 0;
}

int completed(int group) {
    ensure();
    if (group < 0 || group >= 8) return 0;
    int n = 0;
    for (int i = 0; i < 64; ++i) if (p[group][i].done) ++n;
    return n;
}

void add_score(int group, int idx, int delta) {
    ensure();
    if (group < 0 || group >= 8 || idx < 0 || idx >= 64 || delta == 0) return;
    p[group][idx].score = (int16_t)(p[group][idx].score + delta);
    save();
}

void add_deduction(int group, int idx, int points) {
    ensure();
    if (group < 0 || group >= 8 || idx < 0 || idx >= 64 || points <= 0) return;
    p[group][idx].score = (int16_t)(p[group][idx].score - points);
    p[group][idx].deducted = (int16_t)(p[group][idx].deducted + points);
    save();
}

int total_score() {
    ensure();
    int n = 0;
    for (int g = 1; g <= 4; ++g)
        for (int i = 0; i < 64; ++i) n += p[g][i].score;
    return n;
}

bool is_completed(int group, int idx) {
    const ClozeProgressItem *q = get(group, idx);
    return q && q->done;
}
}
