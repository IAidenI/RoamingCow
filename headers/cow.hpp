#pragma once

#include <span>
#include <random>
#include <functional>
#include <type_traits>
#include "desktop_pet.hpp"
#include "sprites.hpp"

struct Timer {
    UINT_PTR id;
    UINT duration_ms;
};

using CowSprite = std::remove_cvref_t<decltype(COW_IDLE[0])>;

struct Animation {
    std::span<const CowSprite> frames;
    int fps;
    bool flippable = false;

    constexpr UINT duration_ms() const {
        return (UINT)frames.size() * (1000 / fps);
    }
};

using Callback = std::function<void()>;

class Cow : public DesktopPet {
    private:
        static constexpr int SCALE = 4;
        static constexpr Size WINDOW_SIZE = { COW_IDLE[0].width  * SCALE, COW_IDLE[0].height * SCALE };

        static constexpr Timer TIMER_WALK       = { 1, 16 };
        static constexpr UINT_PTR TIMER_ANIM_ID  = 2;
        static constexpr UINT_PTR TIMER_STATE_ID = 3;
        static constexpr UINT_PTR TIMER_REACT_ID = 4;

        static constexpr Animation ANIM_IDLE    = { COW_IDLE,    COW_IDLE_FPS,    true };
        static constexpr Animation ANIM_WALK    = { COW_WALK,    COW_WALK_FPS,    true };
        static constexpr Animation ANIM_GRAZING = { COW_GRAZING, COW_GRAZING_FPS, true };
        static constexpr Animation ANIM_MOO     = { COW_MOO,     COW_MOO_FPS,     false };

        Callback next_action;
        bool paused = false;

        const Animation* current_anim = &ANIM_IDLE;
        bool facing_left = false;
        int frame = 0;

        const Animation* saved_anim = nullptr;
        ULONGLONG state_end    = 0;
        ULONGLONG state_remain = 0;

        Position position = {};
        float pos_x           = 0.0f;
        int target_position_x = 0;
        int speed             = 0;

        int rand_int(int min, int max);

        void tick_walk();
        void tick_anim();
        void on_arrived();
        void on_state_end();
        void start_state_timer(UINT duration_ms);
        void end_reaction();
        void play(const Animation& a);

        void walk(int target_position_x, int speed);
        void idle(UINT duration_ms, Callback then);
        void grazing(UINT duration_ms, Callback then);

    protected:
        void on_left_click() override;
        void on_timer(UINT_PTR id) override;
        void draw(HDC hdc) override;

    public:
        Cow();

        void roam();
        void wait_end();
};
