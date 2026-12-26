#pragma once

namespace shogo::enemy {
enum Mode { Classic, Balanced, Custom };
enum Setting { Preset, Earliest, Latest, Spread, Damage, Critical, Count };
struct Control {
    const char *key;
    int low, high, step, initial;
};
inline constexpr Control controls[Count] = {
    {"EnemyMode", Classic, Custom, 1, Balanced},
    {"EnemyReactionMin", 0, 1500, 50, 300},
    {"EnemyReactionMax", 0, 1500, 50, 600},
    {"EnemySpread", 0, 300, 25, 150},
    {"EnemyDamage", 25, 200, 5, 100},
    {"EnemyCrits", 0, 1, 1, 0},
};

inline int value(Setting key, float raw)
{
    const auto &c = controls[key];
    if (!(raw >= c.low && raw <= c.high)) return c.initial;
    return c.low + int((raw - c.low) / c.step + 0.5f) * c.step;
}

struct Settings {
    int mode, earliest, latest, spread, damage;
    bool critical;
};

template<class Read>
Settings settings(Read read)
{
    const int mode = read(Preset);
    if (mode == Classic) return {Classic, 0, 0, 100, 100, true};
    auto get = [&](Setting k) { return mode == Custom ? read(k) : controls[k].initial; };
    int lo = get(Earliest), hi = get(Latest);
    return {mode, lo, hi < lo ? lo : hi, get(Spread), get(Damage), get(Critical) != 0};
}

template<class Server>
Settings current(Server *server)
{
    return settings([&](Setting k) {
        const auto &c = controls[k];
        auto v = server->GetGameConVar(const_cast<char *>(c.key));
        return v ? value(k, server->GetVarValueFloat(v)) : c.initial;
    });
}

// Per NPC, measured in game time. A short occlusion must not restart the
// timer on every frame. No pending delay is persisted in legacy save files.
struct Reaction {
    float ready = -1, lastSeen = -1;
    template<class Roll>
    bool waiting(const Settings &s, float now, bool visible, Roll roll)
    {
        if (!s.latest) return false;
        if (!visible) {
            if (now - lastSeen > 0.5f) ready = -1;
            return ready < 0 || now < ready;
        }
        lastSeen = now;
        if (ready < 0) {
            int ms = s.earliest == s.latest ? s.earliest : roll(s.earliest, s.latest);
            ready = now + ms * 0.001f;
        }
        return now < ready;
    }
};
}
