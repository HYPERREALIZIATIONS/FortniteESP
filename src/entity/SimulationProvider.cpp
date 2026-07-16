#include "SimulationProvider.h"
#include "config/Config.h"
#include <cmath>
#include <cstdlib>

namespace esp {

namespace {
// Simple deterministic-ish PRNG so behavior is reproducible across runs when
// seeded. Not cryptographic; just for spawning variety.
float RandRange(float lo, float hi) {
    return lo + (static_cast<float>(std::rand()) / RAND_MAX) * (hi - lo);
}

const char* kSampleNames[] = {
    "Ninja", "Tfue", "Bugha", "Clix", "Mongraal", "Tiko",
    "Sypher", "NickEh30", "LazarBeam", "MrSavage", "Aura", "Vikk"
};
constexpr int kNameCount = sizeof(kSampleNames) / sizeof(kSampleNames[0]);
} // namespace

void SimulationProvider::OnViewport(int width, int height) {
    viewportW_ = width > 0 ? width : 1920;
    viewportH_ = height > 0 ? height : 1080;
    // Simulated "you" sits near screen center.
    localPos_ = Vec2(static_cast<float>(viewportW_) * 0.5f,
                     static_cast<float>(viewportH_) * 0.5f);
}

void SimulationProvider::Update(float dt) {
    const auto& cfg = Config::Get().sim;
    const int localTeam = Config::Get().esp.localTeam;

    // Spawn up to the configured count. Most are enemies so the ESP boxes them.
    while (static_cast<int>(entities_.size()) < cfg.entityCount) {
        SimEntity e;
        e.id = nextId_++;
        e.pos = Vec2(RandRange(0.0f, static_cast<float>(viewportW_)),
                     RandRange(0.0f, static_cast<float>(viewportH_)));
        float ang = RandRange(0.0f, 6.2831853f);
        float spd = RandRange(cfg.minSpeed, cfg.maxSpeed);
        e.vel = Vec2(std::cos(ang) * spd, std::sin(ang) * spd);
        e.health = RandRange(40.0f, 100.0f);
        // ~1 in teamCount is on our team; the rest are opponents.
        e.team = (static_cast<int>(entities_.size()) % cfg.teamCount == 0)
                     ? localTeam
                     : (localTeam == 0 ? 1 : 0);
        e.name = kSampleNames[static_cast<int>(nextId_) % kNameCount];
        entities_.push_back(e);
    }

    // Integrate motion + bounce off viewport edges.
    for (auto& e : entities_) {
        e.pos = e.pos + e.vel * dt;
        if (e.pos.x < 0.0f) { e.pos.x = 0.0f; e.vel.x = -e.vel.x; }
        if (e.pos.y < 0.0f) { e.pos.y = 0.0f; e.vel.y = -e.vel.y; }
        if (e.pos.x > static_cast<float>(viewportW_)) { e.pos.x = static_cast<float>(viewportW_); e.vel.x = -e.vel.x; }
        if (e.pos.y > static_cast<float>(viewportH_)) { e.pos.y = static_cast<float>(viewportH_); e.vel.y = -e.vel.y; }
    }
}

void SimulationProvider::GetEntities(std::vector<Entity>& out) {
    out.clear();
    out.reserve(entities_.size());
    for (const auto& e : entities_) {
        Entity ent;
        ent.id = e.id;
        ent.screenPos = e.pos;
        ent.health = e.health;
        ent.maxHealth = 100.0f;
        ent.team = e.team;
        ent.visible = true;
        ent.name = e.name;
        ent.distance = Distance(e.pos, localPos_);
        out.push_back(ent);
    }
}

} // namespace esp
