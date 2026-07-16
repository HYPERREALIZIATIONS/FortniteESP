#include "EspRenderer.h"
#include "config/Config.h"
#include <cmath>
#include <cstdio>

namespace esp {

uint32_t EspRenderer::TeamColor(const Entity& e) const {
    const auto& cfg = Config::Get().esp;
    if (e.team == cfg.localTeam) return cfg.colorAlly;
    if (e.team == 1) return cfg.colorEnemy;
    return cfg.colorNeutral;
}

// Scale a box by simulated distance so closer targets look bigger, like a
// real ESP that projects world positions to screen. Clamped to [min,max].
float EspRenderer::DistanceScale(float distance) const {
    const auto& cfg = Config::Get().esp;
    float t = 1.0f - (distance / cfg.boxMaxDistance);
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return cfg.boxScaleMin + (cfg.boxScaleMax - cfg.boxScaleMin) * t;
}

void EspRenderer::Draw(Renderer& r, const std::vector<Entity>& entities) const {
    const auto& cfg = Config::Get().esp;

    for (const auto& e : entities) {
        if (!e.visible) continue;

        // A real ESP boxes opponents, not teammates.
        bool isEnemy = (e.team != cfg.localTeam);
        if (cfg.boxEnemiesOnly && !isEnemy) continue;

        float scale = DistanceScale(e.distance);
        float bw = cfg.boxWidth * scale;
        float bh = cfg.boxHeight * scale;

        // Box centered on the player's screen position.
        float x = e.screenPos.x - bw * 0.5f;
        float y = e.screenPos.y - bh * 0.5f;

        uint32_t col = TeamColor(e);
        r.DrawRect(x, y, bw, bh, col, cfg.lineWidth);

        float textX = x;
        float textY = y - cfg.nameHeight;

        if (cfg.showName && e.name) {
            char buf[128];
            _snprintf_s(buf, sizeof(buf), _TRUNCATE, "%s", e.name);
            r.DrawText(buf, textX, textY, cfg.colorText);
        }

        if (cfg.showDistance) {
            char dbuf[64];
            _snprintf_s(dbuf, sizeof(dbuf), _TRUNCATE, "%.0f m", e.distance);
            r.DrawText(dbuf, textX, textY + cfg.nameHeight, cfg.colorText);
        }

        if (cfg.showHealth) {
            float frac = e.HealthFraction();
            float barW = bw;
            float barH = cfg.healthBarHeight;
            float barX = x;
            float barY = y + bh + 2.0f;
            // Background.
            r.FillRect(barX, barY, barW, barH, 0x222222, 180);
            // Foreground (color shifts green->red as health drops).
            uint32_t hc = (frac > 0.5f) ? cfg.colorHealthFull : cfg.colorHealthLow;
            r.FillRect(barX, barY, barW * frac, barH - 1.0f, hc, 220);
        }
    }
}

} // namespace esp
