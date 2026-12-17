#include "cow.hpp"

/* === PRIVATE === */
int Cow::rand_int(int min, int max) {
    static std::mt19937 rng{ std::random_device{}() };
    return std::uniform_int_distribution<int>(min, max)(rng);
}

void Cow::tick_walk() {
    if ((int)this->pos_x == this->target_position_x || this->speed == 0) return;

    float step = this->speed * this->TIMER_WALK.duration_ms / 1000.0f;
    float dx = this->target_position_x - this->pos_x;

    if (std::abs(dx) <= step) this->pos_x = (float)this->target_position_x;
    else this->pos_x += dx > 0 ? step : -step;

    this->position.x = (int)this->pos_x;
    this->move_to(this->position);

    if ((int)this->pos_x == this->target_position_x) {
        this->kill_timer(this->TIMER_WALK.id);
        this->on_arrived();
    }
}

void Cow::tick_anim() {
    this->frame = (this->frame + 1) % this->current_anim->frames.size();
    this->redraw();
}

void Cow::on_arrived() {
    this->idle(this->rand_int(5000, 7000), [this]{
        this->grazing(this->rand_int(5000, 7000), [this] {
            this->walk(this->rand_int(this->min_x, this->max_x), 60);
        });
    });
}

void Cow::on_state_end() {
    this->kill_timer(this->TIMER_STATE_ID);
    Callback action = std::move(this->next_action);
    this->next_action = nullptr;
    if (action) action();
}

void Cow::start_state_timer(UINT duration_ms) {
    this->state_end = GetTickCount64() + duration_ms;
    this->set_timer(this->TIMER_STATE_ID, duration_ms);
}

void Cow::end_reaction() {
    this->kill_timer(this->TIMER_REACT_ID);
    this->paused = false;
    this->play(*this->saved_anim);

    if (this->next_action) this->start_state_timer((UINT)this->state_remain);
}

void Cow::play(const Animation& a) {
    if (this->current_anim == &a) return;
    this->current_anim = &a;
    this->frame = 0;
    this->set_timer(TIMER_ANIM_ID, 1000 / a.fps);
    this->redraw();
}

void Cow::walk(int target_position_x, int speed) {
    this->target_position_x = target_position_x;
    this->speed = speed;
    this->facing_left = this->position.x > this->target_position_x;
    this->play(this->ANIM_WALK);
    this->set_timer(this->TIMER_WALK.id, this->TIMER_WALK.duration_ms);
}

void Cow::idle(UINT duration_ms, Callback then) {
    this->play(this->ANIM_IDLE);
    this->next_action = then;
    this->start_state_timer(duration_ms);
}

void Cow::grazing(UINT duration_ms, Callback then) {
    this->play(this->ANIM_GRAZING);
    this->next_action = then;
    this->start_state_timer(duration_ms);
}

/* === PROTECTED === */
void Cow::on_left_click() {
    if (this->paused) return;

    this->paused = true;
    this->saved_anim = this->current_anim;
    ULONGLONG now = GetTickCount64();
    this->state_remain = (this->state_end > now) ? this->state_end - now : 0;
    this->kill_timer(this->TIMER_STATE_ID);

    this->play(this->ANIM_MOO);
    this->set_timer(this->TIMER_REACT_ID, this->ANIM_MOO.duration_ms());
}

void Cow::on_timer(UINT_PTR id) {
    if (this->paused && id == TIMER_WALK.id) return;

    switch (id) {
        case this->TIMER_WALK.id:  this->tick_walk();    break;
        case this->TIMER_ANIM_ID:  this->tick_anim();    break;
        case this->TIMER_STATE_ID: this->on_state_end(); break;
        case this->TIMER_REACT_ID: this->end_reaction(); break;
    }
}

void Cow::draw(HDC hdc) {
    bool flip = this->facing_left && this->current_anim->flippable;
    draw_sprite(hdc, { 0, 0 }, this->current_anim->frames[this->frame], SCALE, flip);
}

/* === PUBLIC === */
Cow::Cow() {
    this->create(L"GrazingCow", this->WINDOW_SIZE);
    this->position = this->get_position();

    this->pos_x             = (float)this->position.x;
    this->target_position_x = this->position.x;

    this->set_timer(TIMER_ANIM_ID, 1000 / this->current_anim->fps);
}

void Cow::roam() {
    this->walk(this->rand_int(this->min_x, this->max_x), 60);
}

void Cow::wait_end() {
    MSG msg = {};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}
