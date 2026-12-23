#include <Geode/Geode.hpp>
#include <Geode/modify/GJBaseGameLayer.hpp>
#include <chrono>

using namespace geode::prelude;
using Clock = std::chrono::steady_clock;

constexpr int DELAY_MS = 60;

class $modify(HoldFilter, GJBaseGameLayer) {
    struct Fields {
        bool waiting[2] = {false, false};
        bool passing = false;
        Clock::time_point since[2];
    };

    void handleButton(bool down, int button, bool isPlayer1) {
        auto f = m_fields.self();
        if (button != 1 || f->passing) {
            GJBaseGameLayer::handleButton(down, button, isPlayer1);
            return;
        }
        int p = isPlayer1 ? 0 : 1;
        if (!down) {
            f->waiting[p] = true;
            f->since[p] = Clock::now();
        } else if (f->waiting[p]) {
            f->waiting[p] = false;
        } else {
            GJBaseGameLayer::handleButton(down, button, isPlayer1);
        }
    }

    void update(float dt) {
        GJBaseGameLayer::update(dt);
        auto f = m_fields.self();
        for (int p = 0; p < 2; p++) {
            if (!f->waiting[p]) continue;
            if (Clock::now() - f->since[p] < std::chrono::milliseconds(DELAY_MS)) continue;
            f->waiting[p] = false;
            f->passing = true;
            this->handleButton(false, 1, p == 0);
            f->passing = false;
        }
    }
};
