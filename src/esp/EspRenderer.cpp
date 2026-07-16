#include "EspRenderer.h"
#include "config/Config.h"
#include <cstdio>

namespace esp {

uint32_t EspRenderer::TeamColor(const Entity& e) const {
    const auto& cfg = Config::Get().esp;
    if (e.team == 0) return cfg.colorAlly;
    if (e.team == 1) return cfg.colorEnemy;
    return cfg.colorNeutral;
}

void EspRenderer::Draw(Renderer& r, const std::vector<Entity>& entities) const {
    const auto& cfg = Config::Get().esp;

    for (const auto& e : entities) {
        if (!e.visible) continue;

        float bw = cfg.boxWidth;
        float bh = cfg.boxHeight;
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
            r.FillRect(barX, barY, barW * frac, barH, hc, 220);
        }
    }
}

} // namespace esp
